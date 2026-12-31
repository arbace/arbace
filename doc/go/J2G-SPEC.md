# j2g: Java forms compiled to Go forms

> Names: this translator is j2g (`arbace/j2g/`, `bin/j2g`), this file `J2G-SPEC.md`, since
> 2026-10-17 (the user's decision; doc/NAMING-SURVEY.md); from 2026-10-11 they were a2g and
> `A2G-SPEC.md`, and before that c2g and `C2G-SPEC.md`, as the tags, the frozen branch
> `arbace-for-golang` and the records before those dates name them. The overlays' directives
> (`j2g/add`, `j2g/variant`, `j2g/cut`; `a2g/...`, `c2g/...` before), the generated program's
> support names (`j2g_*.go`, `J2g_*`, `j2g_header`) and the environment variables (`J2G_*`,
> `A2G_*` before) were renamed with it, as was the term: class forms are Java forms since
> 2026-10-17 (the front end keeps its namespaces `arbace.classes.*`). Since 2026-10-17 the bridges it works with are repr/go (`arbace.repr.go`, `bin/repr-go`; g2a
> before, `arbace.g2a`, `bin/g2a`), whose build is `arbace.build.go` (`bin/build-go`; was `bin/g2a
> build`), and repr/java (j2a before; doc/NAMING-SURVEY.md). This document uses the current names
> throughout, also where it records earlier work.
>
> Since 2026-10-17 too, c2a is repr/clojure (`arbace.c2a.*` is `arbace.repr.clojure(.*)`,
> `bin/c2a` `bin/repr-clojure read`, `bin/c2a-check` `bin/repr-clojure check`, `test/c2a/`
> `test/repr/clojure/`, `doc/C2A.md` `doc/REPR-CLOJURE.md`) and the back end `arbace.aot` is c2j
> (`arbace/aot/` `arbace/c2j/`, its marks `:aot/*` `:c2j/*`, `test/aot/` `test/c2j/`); "AOT"
> stays the compiled pipeline's name (`ARBACE_AOT`, the packages `aot_arbace_*`, the tree `aot/`;
> doc/NAMING-SURVEY.md, "The second rename as built").

Status: accepted (2026-10-08; the user took the recommendation of each of the 23 questions of
§16), B1a step 2 ([B1-PLAN.md](B1-PLAN.md)), with every amendment set of §16 accepted by the user
and folded in: the 25 found while implementing jrt (J1-J10, R11-R19, T11-T16,
[JRT-NOTES.md](JRT-NOTES.md); 2026-10-08); the 20 found while implementing j2g (C1-C8, P1-P4,
E1-E8, [J2G-NOTES.md](J2G-NOTES.md)) with the evaluator's decisions Q1-Q7
([EVAL-PLAN.md](EVAL-PLAN.md)) that touch §10, and the 9 of j2g's phase 2 parts C and D (K1-K3,
W1-W6), part D's performance work deferred to step 7 (§13.4); the evaluator's, B1a step 5
(M1-M8, X1-X4, S1-S8, Y1-Y4, [EVAL-NOTES.md](EVAL-NOTES.md)), and the executable's, step 6
(U1-U5, [EXEC-NOTES.md](EXEC-NOTES.md)), all of 2026-10-09; and, of 2026-10-10 and 2026-10-11,
Z1, FS1-FS7, NT1-NT5, RD1-RD5, CF1-CF6 ([CLASSFORMS-REPL.md](CLASSFORMS-REPL.md)), SL1-SL3,
SL6-SL7, EC1-EC6 and O1-O7 (step 7; [SPEED-NOTES.md](SPEED-NOTES.md)), JB1-JB5
([JAVA-BASE.md](JAVA-BASE.md)), JC1-JC10, TM1-TM9, SZ1-SZ4, RL1-RL3, PR1-PR7, FX1-FX7, SC1-SC7
and TL1-TL8 (SL4 superseded by FX1; SL5, EC7 and O3 not taken: §16). The decisions it builds on:
D1 (j2g + jrt), D2 (an evaluator first), D4 (Java's UTF-16 strings), D5 (a port of
`java.util.regex`), D6 (the first REPL without Java forms, `gen-class`, `proxy`, interop beyond
jrt's classes; since reversed for `proxy` (X2), the fork-join pool (S5), streams and dates (step
5's phase 2B), `Semaphore` (Y3), files (FS6), sockets (NT), Java forms at the REPL (CF3),
processes (PR1), java.time (TM1), `java.util.concurrent` (JC), java.security's basics (SC4) and
java.text (TL4); XML (SAX), `gen-class`, Java serialization, Swing/AWT and class loading from
jars stay out for good, §12), and the seven decisions of 2026-10-08 in
[JAVA-SURFACE.md](JAVA-SURFACE.md) (reflection hand-written over member tables j2g generates;
the plain Java of the closure translated from jdk26u; a hand-written UTF-16 `String`;
concurrency mixed; thread identity by a goroutine-local slot in the Go runtime; a trimmed REPL
start; `#inst` over a small `Date`).

This spec defines **j2g**, the compiler from **Java forms** ([classes/SPEC.md](../classes/SPEC.md),
the Java constructs as Clojure: the source of `arbace/lang/` and of repr/java's output for the JDK
classes) to **Go forms** ([SPEC.md](SPEC.md), Go programs as Clojure data, printed and built by
`bin/build-go`). It says how Java's types, objects, statics and code become Go, what j2g writes
and what it leaves to **jrt** (the Java runtime in Go forms under the translated classes), and
how the evaluator of B1a step 5 sits on top. It is the counterpart for Go of the Java forms
compiler's JVM back end (`arbace.classes.emit`, on `arbace-for-java-26` since standalone S4), and
follows the two form specs in structure.

Words used throughout:

- **Java forms**, **the analyzer**: the forms of classes/SPEC.md and Arbace's Java forms
  compiler `arbace.classes`, whose front end (entering, member resolution, the analysis of code
  into typed nodes, `arbace.classes.analyze`) j2g reuses unchanged (§4.1).
- **Go forms**, **the printer**, **the build**: SPEC.md's forms, `arbace.repr.go.print` and
  `bin/build-go` ([BUILD.md](BUILD.md)).
- **jrt**: the Go package `arbace/jrt` holding the JDK classes of the closed world, translated by
  j2g from repr/java's conversion of jdk26u or hand-written in Go forms (the VM's edge:
  JAVA-SURFACE.md, "shim"), and the run-time helpers j2g's output calls (§11).
- **the closed world**: every class j2g translates or jrt hand-writes for one build (§4.1). No
  other class exists at run time, except the evaluator's dynamic types (§5.12).
- **leaf class**: a class that no class of the closed world extends (§5.3).
- **Go type of** a Java type: the Go type j2g gives values of that static type (§5.1).
- Java names are binary names (`arbace.lang.PersistentVector$Node`); descriptors are JVM
  descriptors, as the analyzer works with them.

Contents: 1 Principles · 2 A first example · 3 Equivalence · 4 The target: packages, files,
names · 5 Types and objects · 6 Statics and initialization · 7 Code · 8 Concurrency and the
memory model · 9 The boundary to jrt · 10 The boundary to the evaluator · 11 jrt's API as j2g
uses it · 12 Out of scope · 13 Performance · 14 Coverage · 15 Worked examples · 16 Open
questions · 17 Sources.

## 1. Principles

1. **Java's semantics, exactly, where Arbace can observe them.** A translated class behaves as
   the JVM runs it: arithmetic, conversions, `null`, exceptions, string contents, class
   initialization order, identity, overload choice (made by the analyzer, as on the JVM). The
   few places where Go cannot or need not follow are listed (§3.2).
2. **The analyzer decides, j2g translates.** j2g runs the Java forms compiler's front end and
   translates its typed nodes. Name resolution, overloads, conversions, boxing, constant
   folding, bridges, inner class plumbing, enum and record members, switch maps and the other
   derivations of Java forms §6 are the analyzer's; j2g never re-derives them. So the Go build
   and the JVM build (the frozen one since standalone S4) cannot disagree on what a form means.
3. **Go's machinery where it fits.** Objects are Go structs, references Go interface values or
   pointers, dispatch Go interface calls, exceptions Go panics, threads goroutines, the heap
   Go's garbage collector. jrt adds only what Go lacks (class initialization, monitors, UTF-16
   strings, reflection tables). No `unsafe` in j2g's output.
4. **A closed world.** j2g compiles all classes of a build at once and knows every class and
   its subclasses. It uses that knowledge (§5.3), and the result is valid only for that world:
   loading classes at run time is out of scope (D6).
5. **Mechanical and stable names.** Every Go identifier follows from the Java name by a fixed
   rule (§4.4), so hand-written jrt code and translated code meet at known names, and a change
   in one class does not rename members of another.
6. **Output is Go forms.** j2g writes Go forms as the converter writes them for Go source:
   readable, one Go file per Java source file, printed by the printer and built by the build.
   Nothing is generated as Go text.

## 2. A first example

`arbace/lang/Reduced.ae`:

```clojure
(defclass ^:public ^:final Reduced
  :implements [IDeref]
  (field val)
  (constructor ^:public [this val] (set! (.-val this) val))
  (method ^:public deref [this] val))
```

j2g writes, in `go/arbace/lang/Reduced.ae` (package `arbace/lang`, §4.2):

```clojure
(in-ns 'go.arbace.lang)
(go/file "Reduced.go" :imports [[jrt "arbace/jrt"]])

(go/type Reduced (struct jrt/Object ^any F_val))

(go/func Reduced_New_O ^{:tag (* Reduced)} [^any val]
  (let [t (addr (lit Reduced))]
    (.Ctor_O t val)
    t))

(go/method Ctor_O [^{:tag (* Reduced)} t ^any val]
  (set! (.-F_val t) val))

(go/method Deref__O ^any [^{:tag (* Reduced)} t]
  (.-F_val t))

(go/method Is_IDeref [^{:tag (* Reduced)} t])
(go/method Ref ^any [^{:tag (* Reduced)} t] (when (== t nil) (return nil)) t)
(go/method GetClass__Class ^{:tag (* jrt/Class)} [^{:tag (* Reduced)} t] Reduced_class)
(go/method ToString__String ^{:tag (* jrt/String)} [^{:tag (* Reduced)} t]
  (jrt/Object_toString t))
```

and `IDeref` (an interface, in `IDeref.ae`) is

```clojure
(go/type IDeref (interface jrt/Object_I (Is_IDeref []) (Deref__O ^any [])))
```

- The class is a struct embedding `jrt.Object`, the object header (§5.2). The field `val` is
  `F_val`; untyped, it is `Object`, whose Go type is `any` (§5.1).
- `Reduced` is final, so its values are `*Reduced` pointers; a call `(.deref r)` on one is a
  direct Go method call that gc can inline (§5.3).
- `IDeref` is a Go interface. Its marker `Is_IDeref` makes Go's structural typing nominal: only
  classes that implement `IDeref` in Java have it (§5.5).
- Method names carry their descriptor: `deref()Object` is `Deref__O` (§4.4). The constructor is
  an allocation function `Reduced_New_O` and a body `Ctor_O`; `super()` of `Object` is empty.
- `Ref` converts to `any` without turning `null` into a non-nil interface (§5.6); `GetClass` and
  `ToString` are generated for every concrete class, the others of `Object`'s methods come from
  the header (§5.8). The class's member table, which reflection reads, is in the package's
  generated tables file (§5.11).

## 3. Equivalence

### 3.1 What is compared

A translated class is correct when it **behaves** as the same class on the JVM Arbace: the same
results, side effects, printed output and exceptions (class and message) for the same
operations. There is no structural comparison as for class files (classes/SPEC.md §3) or Go
objects (SPEC.md §3): the check is differential testing (B1-PLAN.md, point 3 and step 4):

1. **jrt's own tests**, against the JVM, for what jrt hand-writes (strings, reflection,
   monitors, threads) and for the translated JDK classes where Arbace's tests do not reach
   (regex on a corpus of patterns, `BigDecimal` and number printing, `Formatter`, the
   collections' contracts).
2. **Per class, in plan step 4's order** (`Util`, `Murmur3`, `Numbers`, the collections,
   `Symbol`/`Keyword`/`Var`/`Namespace`, seqs, `LispReader`, printing, `RT`): the same
   operations in a Go test program and in a Clojure script on the JVM, the printed results
   compared.
3. **Clojure's test suite** through the evaluator (plan step 5), recorded per namespace.

### 3.2 Deviations

What a translated class may do differently, by design. Each is either unobservable to
Arbace's tests or listed here with its reason; anything else is a bug.

| | deviation | why |
|---|---|---|
| V1 | `StackOverflowError` is not thrown by translated code: Go's stack grows to 1 GB, then the program dies (`fatal error: stack overflow`, not recoverable) | Go has no recoverable stack overflow; the evaluator counts its own depth and throws (§10.5, §16 Q15) |
| V2 | `OutOfMemoryError` is not thrown: the program dies | Go's allocator |
| V3 | identity hash codes differ (they differ between JVM runs too); so does the iteration order of identity-keyed hash maps | jrt assigns them (§5.8) |
| V4 | a lambda's class is one class per functional interface (`Predicate$$Lambda`), not one per call site | §7.11 |
| V5 | stack traces show translated frames (class, method, `.ae` file and line), and some jrt-internal frames are elided; no frames of hidden classes | §7.9.6 |
| V6 | a thread that uses an instance of a class while another thread runs that class's static initializer does not wait for it | guards are elided in instance code (§6.2) |
| V7 | a data race on a non-`volatile` field of interface type (two words in Go) can tear | §8.3; j2g lists such fields, the race detector finds the races |
| V8 | `finalize` is never called | deprecated in Java; jrt has no finalization (references use `runtime.AddCleanup`) |
| V9 | the classes of the closed world only: `Class.forName` of anything else fails, nothing can be defined at run time but the classes the evaluator defines through `Compiler$Dyn` (`deftype`, `defrecord`, `reify`, interfaces made at run time, and `proxy`'s classes, of `Object` or of a class of §5.12's list: §5.12, §10.4; amendments E4 and X1, accepted 2026-10-09) and, since amendments CF3 and CF4 (accepted 2026-10-10), the interpreted classes of Java forms through `Compiler$CFGo` (§5.12, §10.4); likewise the data of §12's reduced scope only (six charsets since amendment S6; the locale data of V15) | D6 (§12) |
| V10 | Thread priorities, thread groups and daemon status have no effect on scheduling; the program ends when `main` returns or `System.exit` is called | goroutines |
| V11 | an implicit `NullPointerException` (Go's nil dereference, j2g's receiver check `jrt.NN`, §7.9.5) has a null message, as the JVM's with `-XX:-ShowCodeDetailsInExceptionMessages`; the native `getExtendedNPEMessage` returns null, so the JVM's helpful messages are not reproduced (accepted 2026-10-08, amendment J6) | the message describes the failing expression, which only j2g knows: reproducing it would need j2g to pass each check the expression's text. Helpful messages may come later, generated by j2g |
| V12 | a `SoftReference` holds its referent strongly: it is cleared only by `clear()`, never by the collector (accepted 2026-10-08) | Go has no pointers sensitive to memory pressure; Arbace's soft references are `DynamicClassLoader`'s class cache (cut) and `CharacterName`'s cache (§8.4) |
| V13 | an uncontended monitor costs about 14 ns, not the 10 ns first estimated (accepted 2026-10-08, amendment T16) | performance only: two reads of the thread's number and two compare-and-swaps on the header, the exit's needed because another thread may inflate the word or set the identity hash meanwhile (§8.1) |
| V14 | the security providers are SUN and SunJCE alone (the JVM lists twelve); `getInstance` of anything else is the JDK's `NoSuchAlgorithmException` (amendment SC4, accepted 2026-10-10) | what server code commonly uses; the others need code outside the world (§4.1) |
| V15 | the locale data are java.base's root and English data and those of the jdk.localedata locales `bin/jrt-convert` selects (`JRT_LOCALES`; `none` by default, the user's decision of 2026-10-11); a locale outside the selection takes the data of its nearest candidate locale in it, the root locale's at the latest (amendments TM4, TL5, accepted 2026-10-10 and 2026-10-11) | size: `common` adds 7.7 MB to the executable (§4.1; JRT-NOTES.md, "Text and locales") |
| V16 | no module encapsulation of resources: `Class.getResourceAsStream` gives Clojure code `java.base`'s resources, where the JVM gives nil (amendment RD1, accepted 2026-10-10) | there are no modules (§12); jdk26u's own classes read them as on the JVM (§10.3) |

Everything else Java specifies is kept, including the corner cases that are easy to lose in a
translation: integer overflow, division of `MIN_VALUE` by `-1`, shift masking, float-to-int
saturation, `-0.0`, NaN comparisons, no fused multiply-add (§7.4), `null` in string
concatenation and `switch`, the order of evaluation (§7.2), the order of static initializers
(§6.2), `finally` on every exit (§7.9), monitor release on exceptions (§8.1), the `Integer`
cache and `==` on boxes (§7.6), the exception thrown by each implicit check (§7.9.5).

## 4. The target: packages, files, names

### 4.1 Inputs and the closed world

j2g runs on Arbace's Go executable (the tools' host, `bin/lib/host.bash`, as the other tools;
on the JVM Arbace's `target/stage2` until standalone S4, which gave the same output), as
`bin/j2g`, implemented in `arbace/j2g/` (namespaces `arbace.j2g.*`). Its input is a set of
Java forms files and a jrt manifest:

1. **Arbace's runtime**, `arbace/lang/*.ae`, with the Go-build variants of §4.6 (since SA150,
   2026-10-13/14, only the generated `CompilerOps.ae` and `CompilerAOTFn.ae`).
2. **The translated JDK closure**: repr/java's conversion of the jdk26u source files of the closure
   (JAVA-SURFACE.md, "The translation closure": 184 files, 422 classes; with D5's regex), with
   their own variants; since phase 2C, 223 files (below), and since step 5's phase 2B, 340
   (streams, the functional interfaces, `java.time.Instant`, `java.sql`'s `Timestamp` and
   `Date` as other modules' files by amendment S2; [JRT-SOURCES.md](JRT-SOURCES.md), "The
   closure as grown"). It has grown since with the sets below (files, sockets, resource data,
   java.util, java.time, java.util.concurrent, processes, java.security, java.text): 835 files
   on 2026-10-11, with the default locale selection `none` (JRT-SOURCES.md, each set's
   "Result"; JRT-NOTES.md, "Text and locales").
3. **The jrt manifest** `go/arbace/jrt/manifest.edn` (§9.1): for every hand-written jrt class,
   its Java declaration (supertypes, the members jrt implements, with descriptors and
   modifiers). j2g enters these as declarations and checks every use against them.

A Java forms file without an `in-ns` holds classes of Java's unnamed package (repr/java writes a unit without a package
declaration so): its imports are entered in the namespace `arbace.j2g.unnamed-package` and its top-level classes get
`:package ""`, named by their simple names (`arbace.j2g.world/unnamed-package`, 2026-11-30; until then such a file was
dropped without a word: the Ghidra demo's `AntlrGradle` driver, "root class not found"). A file in the forms' marker of
the unnamed package, `(in-ns '_)` (repr/java's since item 324), is a namespace's file like any other: arbace.classes gives
the namespace `_` the package `""` (classes/SPEC.md §4.1, item 335, ruled by the user 2026-12-21), and the world names its
classes and variants by arbace.classes' rule (`arbace.classes.analyze/ns-class-name`), so they too are named by their simple
names.

j2g enters all classes into one class environment (classes/SPEC.md §9.2: the compilation set,
then sources), runs the analyzer over every class body (`resolve-members!`, `analyze-class!`,
`add-bridges!`, as `arbace.classes.compiler` did before emitting, on `arbace-for-java-26` since
S4), and translates the analyzed classes. The closed world is exactly these classes. A reference
to any other class is an error that names the class and the referring member; the cure is a
variant (§4.6) or a jrt stub (JAVA-SURFACE.md, "cut": a class that must exist as a name, whose
members throw `UnsupportedOperationException`).

**The edge** (standalone S2, [STANDALONE-NOTES.md](../STANDALONE-NOTES.md); amendments SA10-SA15).
What j2g knows of the classes outside the forms (jrt's hand-written classes, the JDK's classes
the world names without holding them, the cut classes) it does not ask the running JVM: it
reads it from `jdk/edge.edn`, the JVM's answers recorded by `bin/j2g-edge update` (`bin/j2g
--record-edge`), class infos in `arbace.classes.env`'s shape and the analyzer's and j2g's other
questions as data. With it j2g loads no class, reflects on none and writes no class file
(javac's accessors are the analyzer's data); a class neither in the forms nor in the edge does
not exist. `--jvm-reflection` asks the JVM instead. j2g first advances the runtime's id counter
to a fixed value (`id-floor`), so that its output depends on its inputs alone.

**As built: the own recorder** (2026-11-30, the user's decision of 2026-11-29, "j2g's edge without the JVM"). The edge is
recorded without the JVM. Every j2g run with the edge writes what it asked of it, `OUT/edge-asked.edn` (`edge/asked-text`):
the classes `arbace.classes.env` was asked where a recording run loads a class (`load-class`, `known?`, `reflected`,
`info`; never one compiled from source) with the facets asked (`env/*asked*`), and j2g's own questions (`edge/*asked*`:
`:exists`, `:unexported`, `:cut`, `:member-types`, and for `:method-order` the overloads asked). `test/j2g/edge_own.ae`
(`j2g.edge-own`, on the tools' host) answers them from the platform's class files (jdk/javac/platform.sha256's, `bin/javac-vendor
platform`) as `--record-edge` answers them from the frozen JVM's reflection: a class's `:info`, `:generics` and facets are A8c's
declarations (`arbace.j2g.outside`'s `info-data`, `generics-data`, `facets-data`, read by `arbace.repr.java.classfile`), with what
reflection takes from a class file beside them read by the recorder (the methods' declaration annotations as ASM's visitor gave
them to `arbace.classes.jvm`, visible then invisible, the parameters' likewise; the fields' Deprecated and Synthetic bits ASM adds
to their flags; NestHost) and what HotSpot adds at a class's load (jfrEventClassTransformer.cpp: a concrete subclass of
jdk.internal.event.Event or jdk.jfr.Event declaring none of them gains public synthetic `begin`, `end`, `commit`, `isEnabled`,
`shouldCommit`); `:cut` the class file's public members in the member tables' order (`Class.toString`'s spelling of the
types), a constant only where `Field.get` may read it (a public class of an exported package); `:member-types` `getMethods`',
`getFields`' and `getConstructors`' types over the class files' hierarchy; `:unexported` the modules' `module-info.class`
(Module's unqualified exports, ModulePackages); `:exists` a class file of the platform. Kept recorded, taken from
jdk/edge.edn: HotSpot's order of `getDeclaredMethods`, in no class file (`:method-order`, and the methods of a class whose
recorded order is not the sorted one, a class of the JDK's CDS archive), and the answers about the frozen jar's Arbace classes
(`:exists` of `arbace.*`, `:cut` and `:member-types` of `arbace/lang/XMLHandler`: the jar is pinned, so the JVM's answer cannot
change; the checkout's sources define 71 asked classes the jar lacked, `Compiler$CF$*`, `CInterp`, `GoInterp`, `SchemeInterp`,
which the recorder counts apart and answers as the jar does); the recorder checks they cover what the runs asked (a name the class
declares has its recorded order, whose lists are the class file's declared methods; every member of an ordered class; a recorded
answer for each Arbace class asked of `:cut` and `:member-types`) and reports a problem otherwise. `bin/j2g-edge verify` (the essential step `j2g-edge`, on
`:gate` and `:stage0`) records the questions of the gate build's two runs (`KEY20/amd64/j2g/edge-asked.edn`,
`KEY20/amd64/j2g-tests/edge-asked.edn`, which `bin/arbace-go`'s gate build keeps) and compares the record with jdk/edge.edn byte
for byte, then its negative control (jdk/edge.edn with a class's flags and an `:exists` answer changed must differ); `update`
writes the record. The frozen JVM's record is the oracle tier's (`bin/j2g-edge verify --jvm`, `update --jvm`: the step
`j2g-edge-jvm`, `:phase :oracle`), which re-records the kept orders. A question no recorded order covers (a new CDS-archived
class with overloads j2g has not asked before) is found only by it. Since the same day javac's edge too (`jdk/javac/edge.edn`, doc/classes/JAVA-FRONTEND-SURVEY.md,
"As built: javac's edge on the own recorder"): javac's tool build's run writes its questions of both edges, which
`javac-record` answers, the kept answers taken from both, less `jdk/edge.edn` (`subtract-edge`); `bin/javac-vendor edge`,
`edge-verify`, `convert` and `verify` record it so, `edge --jvm` and the oracle tier's `javac-edge-jvm` on the frozen JVM.

**The run** has four phases, each timed in `report.edn`'s `:times` (with the translation's and
the writing's steps in `:steps`): the load (reading, entering and analyzing every class: the
analysis is complete before any translation, `analyze-class!` of all of them), the reach
(the classes and methods reachable from the roots), the translation, and the writing.

**The run in parallel** (standalone S4, amendments SA50-SA53). The translation of the classes
and the texts of the files are computed on `J2G_JOBS` threads (default: the number of
processors, at most 16; 1: one after another), and the output is byte-identical whatever their number,
the same as the sequential translation's:
- **Each class is translated on its own** (`arbace.j2g.main/translate-one`), the classes the
  costliest first (by the size of their Java forms file), in a package state of its own: its
  string literals are named apart (`Lit?i_k`, i the class's place in the sorted order, k its
  own order of first use), and what it adds to the package's sets (the `Up_` conversions, the
  lambdas' adapters, the cut classes) and to the race candidates is recorded in order instead
  of applied, as is what it prints.
- **The merge**, in class order (`translate-classes`), does what the sequential translation
  did class after class: it appends the class's forms to its file's, replays its additions to
  the sets one by one (so that even the sets' internal order is the same), prints its output,
  records its error, and numbers its literals in the package's pool (`Lit_n`, a literal of an
  earlier class keeping its name) into a table of renames, which `out/clean` applies when the
  files are written (`out/*renames*`). The steps after it (the dynamic classes, the
  adapters, the registrations, the pools) run on the merged state as before.
- **What else is order-dependent, and why it does not matter here**: the ids the analyzer
  names its temporaries by (`arr_100417`, `RT/nextID`) are all taken in the load, before any
  translation; the translation's own ids (`gensym` of the functions `f`, `fn`, `lambda`) only
  tell functions apart, are never printed, and stay unique across threads (`RT/nextID` is
  atomic). The translation does not enter or analyze anything (it only asks `a/decl`,
  `find-sam`, `ctor-real-desc` ...); its caches (`vmethods-cache`, `trivial-cache`, the
  subclass index, built before the translation) memoize pure functions, so a race only
  computes a value twice. Local names (`fresh`, `tmp`) are counted per Go function. The
  dynamic bindings (the world, `*reached*`, `*absent-members*`, the edge) are conveyed to the
  threads by `future`.
- **The registrations** (`j2g_classes.go`, §5.11) are made the same way, each class apart,
  merged in order (`registrations`). The slot methods of `j2g_dyn.go` (§5.12), pure, are
  computed in parallel.
- **The writing**: each file's text is computed on its own (`out/file-text`, the renames
  applied), in parallel, the files written in order. A long file (256 forms or more:
  `j2g_classes.go`, 4 MB) has the texts of its forms without a Java forms line computed in
  parallel first (`out/unlined-texts`): only a list with `:j2g/line` makes a text depend on
  the line it starts on (the layout above), so the others are laid out by their newlines. The
  embedded resources are compressed in parallel and written in order; `report.edn` is printed
  beside the writing, its times put in at the end (on one line: `:times`, with the steps'
  times in `:steps`, is the one part of `report.edn` that differs from run to run).
- **The load**: the Java forms files are read in parallel (they hold no `#()` or
  syntax-quote: reading them takes no ids), as are the embedded sources scanned for the
  classes they name (`embed/cut-candidates`: their reading takes ids, as many whatever the
  order, all before the analysis). Entering and analyzing the classes stay sequential
  (`arbace.classes.analyze` numbers anonymous classes and ids in order), as does the reach.
- **The door** (DH3a; doc/DEFINITION-HASH-SURVEY.md §14.8, `arbace.j2g.door`): while a class is translated the world's tables (`m/*w*`, `env/*compile-set*`,
  `env/*declared*`, `d/*reached*`, `m/*metadata-fields*`) are closed but for the class's own declaration. A function that reads another class's facts, jrt's scan or the
  reached set is a question, written `door/defask` instead of `defn`; its arguments are data (names, descriptors, flags), never a node or a
  declaration. A read beside it fails the class, "read beside the door: TABLE KEY". `J2G_ASKED=FILE` writes each class's count of them.
- **The classes kept** (DH3b; doc/DEFINITION-HASH-SURVEY.md §14.11, `arbace.j2g.store`, `bin/lib/j2g-classes.bash`; off by default).
  `ARBACE_J2G_CLASSES`: 1, the main checkout's `.tmp/j2g-classes`; a path, that directory; 0 or unset, none. A class's translation is kept by a
  **local key**: j2g's sources as this run loaded them (a stamp `bin/j2g` takes before the start, `bin/lib/code-stamp.bash`, `arbace.build.running`; a source edited since: no store, said), the host's runtime, the run's facts (among them the names' tables) and the class's own text, in which the analyzer's ids are their places and lines are relative to
  the first (absolute in a class with Java lines, which are compared with them). Beside it stand the questions the class asked at the door with their answers, a long answer by its digest. It is
  taken again when the present world answers every one the same; what differs, is missing, damaged or unreadable is a miss, never an error. A hit asks the edge's
  questions again, so edge-asked.edn stays whole. **Never kept**, counted by reason: a class whose translation failed, one that asked `vh-runtime-access`, one that holds a value of a kind the
  store does not know. One kept class of sixteen, another sixteenth each day, is translated again and compared, both the entry and what a restore makes of it; a difference removes the entry and stops the run
  (`ARBACE_J2G_CLASSES_CHECK=N`, of 16). `ARBACE_J2G_CLASSES_REPORT=FILE` writes a line a class. At most four entries a key, 3 GiB by last use
  (`ARBACE_J2G_CLASSES_MAX_GIB`). `J2G_ASKED` sets the store aside.

**The run in bounded memory** (2026-11-20, the user: javac's tool's rebuild slim; branch
`j2g-chunks-1120`). What j2g's heap holds, measured on javac's tool's world (the first tool build's
j2g, 41,352 classes analyzed, 41,230 translated, 5,589 files; `J2G_MEM=1` prints the heap after a
collection at each phase): the executable's own 0.7 GiB; the world, the Java forms as read and
their analysis, 17.7 GiB, all of it before any translation (the analysis is complete first) and
kept to the end (the translation asks any class's declarations and some bodies of others); the
classes' Go forms 2.7 GiB, the registrations 0.9 GiB, the files' texts 1.9 GiB, held together
until the writing: 23.9 GiB live. GOGC 400 lets the heap grow to `GOMEMLIMIT` (20 GiB by default:
the collector then runs without pause, 14.7 minutes and 25,757 CPU seconds, 26.7 GiB resident; a
build's `GOMEMLIMIT=40GiB`, inherited, gave 40.8 GB). The parallel jobs' own memory is a class's
translation each, small beside the world. So:
- **Streamed** (`stream-window`; a `--program` run of 10,000 classes or more, `J2G_STREAM` unset;
  `J2G_STREAM=1` any run, `0` the whole run as before): the classes, in their order, are translated
  `J2G_WINDOW` (2,048) at a time, each window in parallel as before and merged in class order before
  the next starts (`translate-classes` `:window`); after each window every file whose classes are
  all merged is written (`streamer`: its text as the whole run computes it, with the renames of the
  literals so far, which name a class's literals once it is merged) and its forms dropped, with the
  Go names it declares kept for the collisions' check (`checks/collisions`' third argument). The
  files the later steps write (`j2g_*.go`, `reflect_tables_j2g.go`) are written at the end as before;
  a class file of such a name would be written twice, which the run refuses. The program root's
  copies are copied from `gen/`. The output is the whole run's byte for byte: the merge's order is
  the same, a file's text depends on its forms and the renames of its own classes' literals alone.
- **GOMEMLIMIT** is `J2G_GOMEMLIMIT`, else 36 GiB (20 GiB until 2026-12-10, the user's ruling on queue 657's runs,
  doc/go/J2G-CACHE-SURVEY.md §8.4: the shipped program's pass 1,353 s at 20 GiB, 570 s at 30, 376 s at 36, the same
  bytes, the peak about 1 GiB over the limit), capped by the gate's admission (`bin/gate-policy mem`), then by the
  job's declaration less 5 GiB, never under the smaller of 20 GiB and the declaration (the gate's `GATE_STEP_MEM_GIB`,
  else `bin/heavy-lock`'s `HEAVY_MEM_GIB`, its default 24, when j2g runs under the lock or takes it itself: the peak
  under the declaration, far under the lock's cgroup at 125% of it), then an inherited `GOMEMLIMIT` only when lower;
  a lock j2g takes itself with no declaration declares the limit plus 5 GiB. The gate's `go-build` and `javac-tool`
  declare 41 and 44 GiB, so their j2g runs at 36; a step declared 24 GiB keeps 20, one of 33 runs at 28.
- Not cut: the world. Measured on javac's world (2026-11-20): 16.73 GiB in use after a forced collection at
  the end of the load under a 16 GiB limit (18.44 GiB under 20 GiB, so about 1.7 GiB of slack), the load 604 s
  against 140 s; so 20 GiB stays the limit for javac's tool too, and the streamed run peaks near 21 GiB resident
  (26.7 GiB for the whole run). That is the floor of one process; batches in separate processes
  would each load and analyze it (the closed world: every translation asks any class), so they
  were not made. What it is made of (a heap profile of the world of `jdk/forms` and the runtime,
  7,946 classes, `ARBACE_MEMPROFILE` with `J2G_MEM_EXIT=load`; 2.2 GB of objects sampled in use):
  - the vectors built through transients (`mapv`, `vec`, `into`), each keeping the transient's copy
    of the empty root, 32 slots (512 bytes in Go's interface words) and its node: 0.44 GB, a fifth.
    The runtime keeps `EMPTY_NODE` since (doc/VENDOR-NOTES.md, hand change 36; 282cdf320, held for a gate, not
    merged with this section in n-merge-1120b): in j2g's runs on an
    executable built from that runtime (the gate's, whose `j2g` javac's tool and the programs' builds
    run on; stage 0 after the next re-seed);
  - the Java forms as read (the reader's lists, symbols, their position maps): about 0.5 GB, a
    fifth, still in use after the analysis. Dropping the members' forms once analyzed (the
    methods' and fields' `:member` bare, the class's `:members` bare after `analyze-class!`) freed
    none of them (the same objects in use, measured): they are held elsewhere, and were left;
  - the analysis's maps and the strings (UTF-16 in jrt) for the rest.
  The heap in use after a collection was 1.6 to 2 times the objects sampled, by when the collector
  last ran (the spans the world's objects share with the garbage of their analysis).

**jrt's own Java and the JDK's variants** (amendment K1, accepted 2026-10-09). The JDK input is
`bin/jrt-convert`'s output (committed as `jdk/forms` since standalone S1, 2026-10-12; `--jdk`'s
default, or `JRT_CONV`): the closure's jdk26u files, the jdk26u files added to it (the
classes jrt had as stand-ins, the standard streams' `PrintStream` and its interfaces,
`SignedMutableBigInteger`), and **jrt's own Java**, `overlay/jdk/java.base/` (under the JDK's
paths), which replaces or adds to jdk26u's files where a JDK class's source needs what is cut
(`java.nio`'s encoders and decoders, the VM's file natives): `java.io.FileDescriptor`,
`FileInputStream`, `FileOutputStream`, `OutputStreamWriter`, `InputStreamReader`, and
`jdk.internal.jrt.HostFiles`, `StandardStreams`, `CaseInsensitiveComparator`. It is Java, not
hand-written Go in jrt, because it extends translated classes (`Writer`, `OutputStream`), which
jrt's own build cannot name; repr/java converts it and it is checked against javac with the closure,
then j2g translates it like any JDK class. What only Go can do is a `native` method of it
(static, with primitive and array parameters, so that jrt builds without the translated types:
§9.1). A class of jrt's Java that stands for a JDK class jrt cannot translate (a nested class
of a hand-written one) is registered under the JDK's name, by j2g's table `java-names`
(`arbace.j2g.out`): `jdk/internal/jrt/CaseInsensitiveComparator` answers `getName` as
`java.lang.String$CaseInsensitiveComparator`. The JDK's Go-build variants are in
`overlay/jdk/variants/` (§4.6), read whenever the JDK closure is an input.

**Files in the closed world** (amendment FS6, accepted 2026-10-10; JRT-NOTES.md, "Files"). D6's
cut of `java.io.File` is reversed: `File`, `FileSystem` and its Unix implementation
(`UnixFileSystem`, `DefaultFileSystem`, files of `src/java.base/unix/classes`, KIND `unix`:
JRT-SOURCES.md, FS1), `FileReader`, `FileWriter`, `java.net.URL` with its handlers (`file:`,
and `http:`, `https:`, `jar:` for their syntax only) and the `file:` connection, and a subset of
`java.nio.file` (jrt's own `Path`, `Files` and `jdk.internal.jrt.HostPath`, with jdk26u's
`Paths`, options and exceptions; decision FS2 in JRT-NOTES.md) are in the world. Their Go-build
variants: `UnixFileSystem` (its natives replaced by static natives on path strings, §9.1, over
§9.4's `HostFS`), `File` (`toPath`; `TempDirectory` without `StaticProperty` and
`SecureRandom`), `DeleteOnExitHook` (a `Runtime` shutdown hook), `URL`, `URL$DefaultFactory`,
`URLStreamHandler` (`hashCode` and `hostsEqual` compared host names while `InetAddress` was
outside the world; with sockets, below, the variant is gone and they are the JDK's),
`URLConnection` (no MIME table), `sun.net.www.ParseUtil` and `URI` (`decode` without
`CharsetDecoder`), the `file:` handler (no `Proxy`), `HexFormat`, `jdk.internal.util.Exceptions`
(the JDK's default `jdk.includeInExceptions`). Connections other than `file:`,
channels and `java.nio`'s coders stay outside the world (`RandomAccessFile` and the `jar:`
connection are in it since JC6b, below).

**Sockets in the closed world** (amendments NT1-NT5, accepted 2026-10-10; JRT-NOTES.md, "Sockets
(go-net)"). D6's cut of sockets is reversed: jdk26u's `ServerSocket`, `Socket`, `SocketImpl`,
`InetAddress`, `Inet4Address`, `Inet6Address`, their `InetAddressImpl`s, `InetSocketAddress`, the
socket options and exceptions, the resolver interface, `InterruptedIOException` and
`sun.net.PlatformSocketImpl` are in the world (JRT-SOURCES.md), over jrt's own Java
`jdk.internal.jrt.HostSocketImpl` (the platform `SocketImpl`, in place of `NioSocketImpl`) and
`jdk.internal.jrt.HostNet` (static natives, §9.1, over §9.4's `NetHost`). Their Go-build
variants: `SocketImpl` (`createPlatformSocketImpl`), `Socket` (its `VarHandle`s as `Unsafe`
compare-and-set, no SOCKS wrapper, no JFR events), `ServerSocket` (no `DelegatingSocketImpl`),
`InetAddress` (no native library or `SharedSecrets`, the built-in resolver only, a cache of
`CachedLookup`s expiring when used: NT4), `Inet4Address`, `Inet6Address` (no `NetworkInterface`),
`Inet4AddressImpl`, `Inet6AddressImpl` (natives over `HostNet`, no `isReachable`),
`IPAddressUtil` (no `CharBuffer`) and `jdk.internal.util.Exceptions`
(`jdk.includeInExceptions` from the system property, JDK 26's default otherwise). Code kept from
jdk26u in `HostSocketImpl` and these variants is recorded in LICENSE.md (NT3).
`NetworkInterface`, `Proxy`, the SOCKS and HTTP-tunnel impls and the resolver providers stay out.

**The JDK's resource data** (amendments RD3, RD4, accepted 2026-10-10; JRT-NOTES.md, "The JDK's
resource data"). For `\N{name}` and `CANON_EQ`, `java.text.Normalizer` and `jdk.internal.icu`'s
normalizer are in the world, with java.nio's heap buffers through which ICU's loader reads its
data: `Buffer`, `ByteOrder`, `StringCharBuffer`, the buffer exceptions, and files the JDK build
generates beyond the measured closure's (`added-gensrc`: `ByteBuffer`, `CharBuffer`, `IntBuffer`,
their heap classes, the char and int views of a byte buffer in either byte order, and
`jdk.internal.misc.ScopedMemoryAccess`), which `bin/jrt-convert` generates as the JDK build does
and compares byte for byte with the build's (RD4; JRT-SOURCES.md). `MemorySegment` and
`MemorySessionImpl` are in the world as the types the buffers name. Variants: `Buffer` without
its static initializer (`SharedSecrets`' `JavaNioAccess`), `ScopedMemoryAccess` without its VM
natives (`closeScope0` throws). jrt's own Java gains `java.util.zip.InflaterInputStream` (RD3),
the `InputStream` constructor only, which inflates its whole input at the first read through a
native over Go's `compress/zlib`, so that `CharacterName` reads `uniName.dat` unchanged; the
VM's `Inflater` stays outside the world. (Since JC6b, below: jdk26u's `InflaterInputStream` over
jrt's own `Inflater`, and RD3's class and native are gone.) `bin/jrt-convert` also makes the data these classes read
(RD4): `uniName.dat` as the JDK build's `Gendata.gmk` makes it, ICU's `nfc.nrm` and `nfkc.nrm`,
into `.tmp/jrt/data`, compared with the build's module image; the program embeds them (§10.3).

**java.time** (amendments TM1, TM3, TM4, TM5, accepted 2026-10-10; JRT-NOTES.md, "Time";
JRT-SOURCES.md, "Time"). `java.time`, `java.time.temporal`, `java.time.format` and
`java.time.zone` are in the world whole but their serialization proxies (`java.time.zone`'s
`Ser` is in: it reads the time-zone database), `java.time.chrono` with the ISO chronology alone
(the Hijrah, Japanese, Minguo and Thai Buddhist chronologies were cut: `Chronology.of` of them was
the JDK's unknown-chronology exception; since JB2, 2026-12-07, JAVA-BASE.md "As built: JB2", all four
are in, with jdk26u's `AbstractChronology`); `DateTimeFormatter.toFormat` throws (`java.text.Format`
is outside) (TM1). Variants: `ZoneRulesProvider` (the TZDB provider alone, no `ServiceLoader`, a
synchronized `ArrayList` of providers), `TzdbZoneRulesProvider` and `ZoneInfoFile` (`tzdb.dat`
from the resource `/lib/tzdb.dat`, §10.3), `AbstractChronology` (ISO alone; gone since JB2), `ZoneOffset` (its
quarter-hour cache a `ConcurrentHashMap`), `OpenListResourceBundle` (no `LazyConstant`), `CRC32`
(no zip library, no direct-buffer natives); `Instant`'s former variant and jrt's `TimeText` are
gone. The generated sources include java.base's CLDR data, made by the JDK build's
`CLDRConverter` with the build's arguments and compared byte for byte: `FormatData`,
`FormatData_en`, `TimeZoneNames`, `TimeZoneNames_en`, `CalendarData`,
`CLDRBaseLocaleDataMetaInfo` (a variant cuts its static initializer: parent locales and
language aliases by `Locale.forLanguageTag`) and `java.time.format.ZoneName` (TM3). The locale
providers are jrt's own Java over those bundles (`LocaleProviderAdapter`, `LocaleResources`,
`CalendarDataUtility`, `TimeZoneNameUtility`, `JavaTimeDateTimePatternImpl`,
`ResourceBundleBasedAdapter`, lookups transcribed from jdk26u: LICENSE.md) with jrt's own
`java.util.ResourceBundle` (no `getBundle`); jrt's hand-written Go `LocaleProviderAdapter`,
`LocaleResources` and `ResourceBundleBasedAdapter` are gone from jrt and the manifest. **The
locale data are the root locale's and English's** (java.base's): another language takes the
root locale's data, another English region `en`'s, where the JVM has `jdk.localedata`'s (a
deviation); week parameters are by region for every locale; jrt's `Locale` answers
`getUnicodeLocaleType` (null), `hasExtensions` (false), `stripExtensions`, and has the JDK's
locale constants (TM4; §12, R17). `java.util.TimeZone` is jdk26u's, with `SimpleTimeZone`, `ZoneInfo`,
`ZoneInfoFile`, the `sun.util.calendar` classes they use and `CRC32` (its natives jrt's over
Go's `hash/crc32`), in place of jrt's own fixed-offset `TimeZone` and `ZoneInfo`; jrt's own
`GregorianCalendar` takes a `ZoneInfo`'s offsets as the JDK's, and jrt's hand-written `Date`
computes its local fields, `toString` and its local constructors in the default zone through
hooks (`DateZoneOffset`, `DateZoneOffsetByWall`, `DateZoneName`) that j2g's support code sets to
jrt's own Java `jdk.internal.jrt.DefaultZone` (TM5).

**java.text and the locales** (amendments TL4, TL5, accepted 2026-10-11; JRT-NOTES.md, "Text and
locales"; JRT-SOURCES.md, "Text and locales"). `java.text` is in the world whole (the formats,
symbols and field positions, `MessageFormat`, `ChoiceFormat`, `ListFormat`, `Collator` with
`RuleBasedCollator`, `BreakIterator`, `Bidi`), with the `java.text.spi` interfaces, jdk26u's
provider implementations and `LocaleServiceProviderPool`, `java.util.Currency`,
**jdk26u's `java.util.Locale`** with `sun.util.locale` and `LocaleEquivalentMaps` (generated),
`StaticProperty`, the referenced-key caches, `LazyConstant`, `jdk.internal.misc.CDS` (its
natives jrt's: no archive) and `MatchResult` (TL4). jrt's hand-written `Locale` and
`Locale.Category` are stand-ins (§4.3), its `DecimalFormatSymbols` is gone. The locale providers
remain jrt's own Java: one adapter hands out jdk26u's provider implementations; jrt's
`sun.util.resources.LocaleData` chains a locale's bundles by its candidate locales
(`sun.util.cldr.CLDRParentLocales`: CLDR's parent locales and aliases), jrt's `ResourceBundle`
has `Control` (no loading), jrt's `Calendar` takes the locale's week data and names;
`CLDRBaseLocaleDataMetaInfo`'s variant is gone (TL5). **The locale data are java.base's root
and English data, and the jdk.localedata locales `bin/jrt-convert` selects** (`JRT_LOCALES`:
`none`, the default of the shipped executables by the user's decision of 2026-10-11; `common`,
27 locales; `all`; or language tags): their CLDR bundles generated by the JDK build's
`CLDRConverter` as `make/modules/jdk.localedata/Gensrc.gmk` runs it (KIND
`gensrc:jdk.localedata`), their JRE collation data (KIND `share:jdk.localedata`) and jrt's
generated index `jdk.internal.jrt.LocaleDataIndex` (KIND `jrtgen`). A locale outside the
selection takes the data of its nearest candidate locale in it, the root locale's at the latest
(a deviation; TM4 revised). The resource data gain `java/util/currency.data`, the break
iterators' rule data and `ubidi.icu` (§10.3).

**Processes in the closed world** (amendments PR1, PR3, PR6, accepted 2026-10-10; JRT-NOTES.md,
"Processes"; JRT-SOURCES.md, "Processes"). D6's cut of processes is reversed: jdk26u's `Process`,
`ProcessBuilder` (with `Redirect`), `ProcessHandle`, `ProcessHandleImpl` and the Unix
`ProcessImpl` and `ProcessEnvironment` are in the world, and `arbace.java.shell` and
`arbace.java.process` are embedded (§10.3). Variants: `ProcessImpl` (no launch mechanism, helper
path or native `init`; `forkAndExec` calls the static native `hostForkAndExec`; descriptors through
`HostFiles.handle` and `setHandle` in place of `SharedSecrets`' `JavaIOFileDescriptorAccess`;
Linux's branches of `initStreams` and `destroy`), `Process` (no `Blocker`; the native charset from
`native.encoding`), `ProcessBuilder` (no JFR event or `System.Logger`; `Redirect`'s null file
`/dev/null`) and `ProcessHandleImpl` (no `initNative`; plain daemon reaper threads;
`Info.info0` over the static native `hostInfo`). The natives are jrt's (§9.1, PR3) over §9.4's
`HostProc`; the children's pipes are entries of jrt's file table, and jrt's `FileDescriptor`
gives `HostFiles` the setting of its number. `Runtime.exec`'s six overloads are in `Runtime`'s
member table through jrt's own Java `jdk.internal.jrt.RuntimeExec` (§11, PR4). Code kept from
jdk26u in the variants, `RuntimeExec` and jrt's process natives is recorded in LICENSE.md (PR6).

**java.io, zip and jar in the closed world** (JC6b: the user's decisions JCS92 (c) and JCS93 (c),
doc/classes/JAVA-CONFORMANCE-SURVEY.md, "Decided (2026-10-26): JCS90-JCS99", "As built: JC6b";
JRT-NOTES.md, "java.io, zip and jar"). jdk26u's `RandomAccessFile` (variant: its natives over
`HostFiles`' modes and position, seek, length and resize, §9.1; no `Blocker`; `getChannel` an
operation-level stub), the data, piped, pushback, sequence and line-number streams,
`StreamTokenizer`, `CharArrayWriter`, `FilterWriter`; java.util.zip's checksums (`Adler32`'s and
`CRC32C`'s bulk updates jrt's natives), streams, `ZipEntry`, `ZipInputStream`, `ZipOutputStream`;
java.util.jar's streams, `Manifest`, `Attributes`; the `jar:` connection; and jrt's own Java:
`Inflater` and `Deflater` (zlib's inflate and deflate ported to Java, byte for byte zlib 1.3.2's),
`ZipFile` and `JarFile` (jdk26u's without the `Cleaner`, the file attributes, the signature
verification and `Runtime.Version`), `JarVerifier` verifying nothing (jars are read as unsigned),
`FileCleanable` registering nothing. jrt's `FileDescriptor` gains jdk26u's `attach` and
`closeAll`. Code kept from jdk26u is recorded in LICENSE.md.

**java.security's basics in the closed world** (amendments SC4, SC5, accepted 2026-10-10;
JRT-NOTES.md, "Security"; JRT-SOURCES.md, "Security"). `MessageDigest` and its streams,
`SecureRandom`, `javax.crypto.Mac` with `SecretKeySpec`, `Provider`, `Security` and
`sun.security.jca` are in the world with the SUN and SunJCE providers and the services they
implement in plain Java: `sun.security.provider`'s digests (MD2, MD5, SHA-1, the SHA-2 and SHA-3
families, SHAKE), generators (NativePRNG and its two kinds, DRBG, SHA1PRNG) and
`com.sun.crypto.provider`'s HMACs. Variants: `Provider` (no class literals of `Policy.Parameters`
and `Configuration.Parameters`), `Provider$Service` (a service's implementation made by jrt's own
`sun.security.provider.JrtServices` and `com.sun.crypto.provider.JceServices` with the JDK's
choice of constructor and its exceptions, other classes by reflection), `Security` (its
properties from the embedded `conf/security/java.security`, §10.3; no `SharedSecrets`, no
`EventHelper` logging), `ProviderConfig` (SUN and SunJCE made directly; any other provider fails
to load), `SunEntries` and `SunJCE` (the implemented services, with the JDK's aliases and
attributes), `NativePRNG` (its streams the host's random source, `jdk.internal.jrt.HostRandom`),
`SecretKeySpec` (no `SharedSecrets`), and `DigestBase`, `MD5`, `SHA`, `SHA2`, `SHA5`, `SHA3`
(amendment SC7: whole blocks compressed by Go's `crypto` on the digest's own chaining state, as
the JVM's intrinsics replace `implCompressMultiBlock0`; jrt's `digests.ae`). jrt's own Java:
`javax.crypto.JceSecurity` (every provider usable, the unlimited policy; the JDK generates it
from a template), `sun.security.provider.SeedGenerator` (seeds from the host). **The providers
are SUN and SunJCE alone** (a deviation: the JVM lists twelve); `getInstance` of anything
else is the JDK's `NoSuchAlgorithmException`. `UUID`'s variant (M7) is gone: `randomUUID` and
`nameUUIDFromBytes` are jdk26u's code over `SecureRandom` and `MessageDigest`.

The analyzer runs as it runs for the JVM, with one difference: classes the closed world takes
from source are never resolved by reflection on the running JDK, even when the JDK has them
(the analyzer's environment prefers the compilation set; j2g makes that a rule and fails on a
reflective entry). The shims' declarations come from the manifest, so that a member jrt does
not implement is an error at translation, not at run time.

The analyzer's own reflection follows the same rule: where `Compiler` decides by asking a
class, the analyzer asks the class's declaration when the class has Java forms in the world.
So `clj-fi-method` (`Compiler.FISupport`'s functional interface test: is the parameter type a
`@FunctionalInterface`, and which is its single abstract method) reads the declaration's
`@FunctionalInterface` annotation and abstract methods for a class from source, instead of
reflecting on the running JDK, which found nothing for j2g's JDK closure and made j2g's world
compile a `checkcast` where the JVM adapts the fn. The JVM build's choice is unchanged
(amendment E8, accepted 2026-10-09).

**Roots, reachability and slices** (amendment C2, accepted 2026-10-09). j2g translates what is
reachable from the program's roots (rapid type analysis: instantiated classes, virtual calls
resolved over their instantiated subtypes, lambdas' functional interfaces, static
initializers). Roots are given as `--root C` (every public member of `C`), `--root C#name` (its
members of that name; `C#<init>`, its constructors), and `--root 'C$*'`, which names `C` and
every named class nested in it with all their public members (`arbace.lang.Compiler$*`;
amendment E7, accepted 2026-10-09). Reachability does not follow reflection: a program that
calls members by name must root the members it may call (§10.6; amendment P2, accepted
2026-10-09).

- `--slice REGEX` restricts **translated code**, not the closed world: the method bodies of classes
  whose internal name matches no slice (`--slice '^arbace/lang/'`) are not translated, but those
  classes still exist in Go with their types, member tables and class objects, and their methods are
  stubs that throw `UnsupportedOperationException("j2g: not translated: ...")`. (Dropping classes
  from the world instead left the analyzer to fill them in by reflection on the running JDK.)
- **Operation-level stubs.** An operation that names something outside the closed world (a class,
  member or descriptor neither translated nor in the manifest) does not fail its method: it becomes
  `((inst jrt/J2g_Missing T) why)`, typed by the Go type the context wants, which throws
  `UnsupportedOperationException("j2g: ...")` when reached; the rest of the method is translated.
  `report.edn` lists every method with missing parts and why, which is the list of what still needs
  a variant or a jrt class (§4.6). This refines the "error" above: a reference outside the world is
  reported, and fails at run time only if reached.

**Classes and fields at the world's edge** (amendments C4 and P3, accepted 2026-10-09):

- **Cut classes.** A class literal of a class outside the world (`Thread.State` in a switch
  map) is a class registered by name in the package's `j2g_cut.go`, with no members and no
  instances; `instance?` of it is false (`(jrt/J2g_Discard x)`, which evaluates `x`). An
  interface outside the world (declared, A8) is the exception (A32-edt, 2026-12-06: Ghidra's
  `GhidraSwingTimer`, an `ActionListener` of a java.desktop subset without it): a class of the
  world may implement it, so `instance?` of it is its cut Class object's `isInstance`, a cast to
  it that object's `cast` (`code/outside-interface?`), and the implementer's `Interfaces` list it
  (below), so that both, and `Class.isInstance`/`isAssignableFrom`, answer as the JVM. So is an
  array of such an interface (review-1206, `code/outside-interface-array?`): `instance?` and a cast
  of `ActionListener[]` are the array tests with the cut Class object as the component class (its
  `ArrayClass`), true for a `Ticks[]` by the JVM's covariance. A cut interface's `Interfaces` name
  its superinterfaces outside the world as cut classes too (`out/cut-closure` puts them among the
  cuts once, before jrt's `j2g_cut.go` is written), so `MouseListener.class.isAssignableFrom(
  MouseInputListener.class)` holds and its `getInterfaces()` is the JDK's. A superinterface whose Go
  name another cut of its package has (since branch `n3-fixes-1206`: `javax.print.attribute.AttributeSet`
  beside `javax.swing.text.AttributeSet`, both `AttributeSet_class` in jrt) is left out, the cuts taken
  in order and the first kept, as a `--program`'s cut candidate is (§10.6): the cut interface stands for
  that one's own superinterfaces, as before review-1206.
- **Reflected marker interfaces.** A JDK interface without Java forms and without methods
  (`RandomAccess` and similar markers) that translated classes implement is declared from
  reflection: its marker and class, no code, so that `instance?` works. Interfaces with methods
  are never declared that way (an attempt let `IntStream` into the world).
- **Dropped fields.** A field whose type is outside the closed world is dropped from its struct
  and from the member tables. A store of the constant `null` into it, on `this` or static, is
  dropped too (it can hold nothing else: `PrintWriter`'s `psOut = null`, a `PrintStream`); any
  other access is an operation-level stub.
- **Constructors, catches and superinterfaces outside the world** (amendment M8, accepted
  2026-10-09). A constructor whose parameters name a class outside the world does not exist in
  Go, and a `this(...)` or `super(...)` call of one is an operation-level stub; a `catch` clause
  whose classes are all outside the world is dropped (nothing can throw them); a superinterface
  outside the world stands for its own superinterfaces in the class's `Interfaces` (JDK 21's
  `SequencedCollection` between `List` and `Collection`, before step 5's phase 2B translated
  it); since A32-edt it is listed there too, as its cut Class object, when the class's package
  can name it (`out/cut-type-expr`); since review-1206 alone, as the JVM's `getInterfaces()`
  lists the direct superinterfaces (acea73807 had listed its outside superinterfaces after it,
  flattened, since the cut class listed only those of the world), its own superinterfaces in its
  cut class's `Interfaces` (above). One the package cannot name still stands for its own.
- **The REPL's cut classes and absent members** (amendment M3, accepted 2026-10-09). With
  `--program` (§10.6), j2g reads the embedded namespaces' sources (§10.3), collects the class
  names their forms mention (qualified symbols and their namespaces, import lists, metadata), and
  registers those the JVM has (from the JDK, `arbace.lang`, or `arbace.asm` until 2026-10-12) and the world lacks,
  with the JDK classes their public members name (one level), as cut classes whose member tables
  come from the JVM's reflection (sorted: methods by name, parameter and return types; fields by
  name; constructors by parameter types) and whose members throw `UnsupportedOperationException("... is
  not in the Go build")`; likewise, the member tables of translated classes list their public
  methods and constructors that do not exist in Go (`RT.toUrl`, `FileInputStream(File)`),
  throwing. Code naming them analyzes, as on the JVM, and fails when it runs (D6's "names exist
  and throw"; `arbace.j2g.embed`, `out/*absent-members*`).
- **A cut class's constants are readable** (amendment CF1, accepted 2026-10-10). In a cut
  class's member table, a static final field of a primitive type or `String` with a constant
  value answers that value (read by reflection when j2g runs) instead of throwing; its other
  members still throw. The Java forms' analysis read ASM's `Opcodes` this way
  (CLASSFORMS-REPL.md; `arbace.j2g.out/cut-constant`) until 2026-10-12, when the flags moved
  to `arbace.classes.opcodes` (vars).
- **Library cuts** (amendment SL7, accepted 2026-10-10). Besides the classes the embedded
  namespaces name, `--program` cuts a fixed list of JDK classes that libraries loaded from
  `ARBACE_PATH` import, when the world lacks them (`arbace.j2g.embed/library-cuts`:
  `java.util.jar.JarFile`, `JarEntry`, `java.io.FileReader`, `java.text.SimpleDateFormat`,
  named by test.generative's runner, tools.namespace, java.classpath and tools.reader), so that
  those libraries load on the Go build (Clojure's suite runs its test.generative phase there).
  `java.net.URLClassLoader`, which java.classpath extends, was on the list until it joined the
  world (amendment FX6, accepted 2026-10-10: jrt's own Java, finding resources as the JDK's and
  loading no classes; JRT-NOTES.md, "Resources by URL"; §10.3).
- **Refusals at the unresolved class** (amendment JCS69 (b), decided 2026-10-25, built 2026-11-08:
  doc/classes/JAVA-CONFORMANCE-SURVEY.md, "Decided (2026-10-25): JCS60-JCS69"). A class of the inputs
  whose header or members name a class neither the forms, jrt nor the edge has fails at that step
  (`header: ...`, `members: Unknown type: X (the import q.X)`, the import named as JCS44 (a) names it)
  and is **not analyzed**: `arbace.j2g.world/load-world` marks it analyzed with that failure
  (`:analysis-failed`, so that reachability makes it unavailable and an outer class analyzing its
  member classes in place skips it). Until then its analysis ran on the members the failed step had
  left without a type and stopped at the first conversion with an empty target (`Cannot convert
  initializer of field  of type "J" to `, `value of method  of type :null`), a symptom that sorted
  before the cause and became the compiled level's refusal (`:j2g-unresolved`, 236 tests). An analysis
  failure of another class naming such a class (`No accessible constructor of p.C$D`, `No static field
  f in p/C`: the missing members) carries its cause, `(because p/C$D: members: ...)`
  (`world/unresolved-cause`). A test refused so falls in the world's classes by the area of the class
  named (test/java/divergences.edn). The runtime's and javac's builds have no header or members
  failure, so their translations do not change. Unit tests: `bin/j2g-unit` (test/j2g/unit.ae, the
  fixture test/j2g/unit/unresolved). Since queue 447 (2026-11-19) a failure naming no such class takes
  the cause of the first class it is built on that has one (`world/related-classes`: its supertypes in the
  compilation, breadth first, then its enclosing classes): a subclass reading a static field it inherits
  (`No static field isWindows in t08314/DefaultLocaleTestRun`, a launcher test extending jtreg's TestHelper,
  whose members name `java.util.spi.ToolProvider`) or a member class setting its holder's
  (`Bad set! target: testExitValue`). Only the messages change: what is analyzed and translated does not
  (the fixture test/j2g/unit/unresolved2).
- **The analysis alone** (JCS265 (b), decided 2026-11-08, built 2026-11-08: doc/classes/JAVA-CONFORMANCE-SURVEY.md,
  "As built: JCS265 (b)"). `bin/j2g --analyze-only` runs the load (`w/load-world`: read, enter, headers,
  members, bridges, analysis, the variants applied) and stops: nothing is reached, translated or written but
  `OUT/report.edn`, `{:analyze-only true :files N :classes N :analysis-failures [[class msg] ...] :variants
  {...} :times {:load s}}`, the failures in a translation's report's format, each also printed (`j2g:
  analysis failure CLASS: MSG`); the status is 0 whatever failed, and `--program` embeds nothing. Its
  default `GOMEMLIMIT` is 1800MiB (a translation's 20GiB) and it takes no heavy lock: jdk/forms with a batch
  of tests stays within 2 GiB (about 2.0 GB peak with 5 or 30 tests, a load of about 1 minute), where a
  translation of one test does not. `J2G_SOURCES` names namespaces loaded from the checkout before j2g's
  (`arbace.classes.analyze` on an executable whose analysis is older than the checkout's). `bin/java-check
  --levels read,compiled --analyze-only --save DIR [--shard-size 30]` runs it a shard at a time over jdk/forms
  and the tests' forms alone (no runtime forms, no compiled namespaces: a jtreg test names none of them),
  attributes the failures as the compiled level's refusals (`java.check/refusals`), and saves each test as
  `refused` (j2g's reason) or `analyzed` (none of its classes refused; what translation, Go or the run
  would meet is not measured): the day's light measurement, never judged or recorded. Unit test: bin/j2g-unit's
  `analyze-only` checks. Since F27, `J2G_MISSING` (a regex of internal names) adds `:missing` to the report, `[class
  reason]` pairs, each printed (`j2g: missing in CLASS: REASON`): what the translation of the classes it names would
  stub at the operation level (`arbace.j2g.code/missing-reason` over every node of their analyzed bodies: a member jrt's
  hand-written classes lack, `jrt lacks java.lang.Thread.getContextClassLoader()...`, a class outside the world), the
  scan of jrt's classes as the translation adjusts it (`world-scan`: the support code's String, Class, Module and
  System members), every class of the world counted as translated.

- **Roots from a program's metadata** (the Ghidra case study's GH4 (ii)-(iv), items A4 and A6 of its G1 plan; GH4 (ii)
  approved by the user, 2026-11-10; built on branch `ghidra-run`, write-ahead: proved by day, built at night).
  `arbace.j2g.meta` reads a `--program`'s resources (the JDK's resource data and each `--resources DIR`, with
  their root copies, §10.3) and gives three kinds of roots, besides `--root`'s:
  - **services**: every `META-INF/services/S` of the resources, in the class path's order (the directories'
    order, a file's lines in order, `#` a comment, a provider once a service), after the world's module
    `provides` (`jdk/provides.txt`, generated by `bin/jrt provides` from jdk26u's `module-info.java` files, the
    providers the closure has), are one generated table embedded as the resource `META-INF/arbace/services`
    (`KIND SERVICE PROVIDER` a line, KIND `module` or `classpath`), which jrt's own `java.util.ServiceLoader`
    iterates (§12). A provider's constructors and its static `provider()` are rooted once its service is
    reached (in the reachability loop beside the stand-ins' roots: the providers of a service the program never
    names are not translated, as native-image registers them); a provider whose class is not in the world stays
    in the table, and ServiceLoader throws `ServiceConfigurationError` there, as the JDK does;
  - **native-image's reachability metadata**: `META-INF/native-image/**/{reflect-config,jni-config,
    resource-config,reachability-metadata}.json` (GraalVM's formats, read by a JSON reader of j2g's own): an entry
    roots its class's initializer (so that `Class.forName` finds it), its constructors when it asks for them
    (`allPublicConstructors`, `allDeclaredConstructors`, a method `<init>`), the members it names, all of them for
    `allPublicMethods`/`allDeclaredMethods`; resource-config's `bundles` their classes' constructors; an entry
    with `condition.typeReachable` (or `typeReached`) once that class is reached, the others at once.
    **The metadata's JSON** (queue 841, after-tag 66; a decision for the user, built as recommended, not ruled):
    `meta/read-json` refuses arrays and objects nested deeper than `meta/json-max-nest`, **1000** (alternatives:
    10,000, or no bound), by an ex-info "JSON: nests D deep at I, past read-json's bound max-nest (1000)" with
    `{:at I :depth D :max-nest 1000}` (a second argument gives another bound), which `data-metadata-roots` reports
    among the metadata's `:errors` as it does a malformed file. GraalVM's schema nests 5 deep, as do the
    repository's two files (test/programs/{prune,reflect-meta}); without a bound the compiled reader died of Go's
    stack overflow between 100,000 and 1,000,000 levels and the evaluated one threw StackOverflowError near
    10,000, so 1000 refuses by name on both. The literals `true`, `false` and `null` are compared in place
    (`String.startsWith` at the offset), not on `(subs s i)`, which made a large array of them quadratic. Held by
    `bin/j2g-unit`'s `read-json-bounds`. Since queue 856 (after-tag 154 and its addendum): a `\` ending the text, a
    `\u` without 4 hex digits (`Character.digit`'s, so Unicode digits and fullwidth letters pass: item 181) and a token
    of number characters that Java's parsers refuse are refused as "JSON: ... at I" at the escape or the token (they
    threw StringIndexOutOfBounds, NumberFormatException or IllegalArgumentException, and `\u+123` read silently as
    U+0123; `+1`, `01`, `1.`, `.5` and `1e400` still read, item 181); an integer beyond
    Long's range is read as a BigInt, exactly (RFC 8259 §6 leaves the range to the reader; Clojure's data.json reads
    it so), every other integer a Long as before. Held by `read-json-escapes-numbers`;
  - **reflective sites of constant names**, in the program's own classes (`nm/own-class?`): `Class.forName("p.C")`
    and `ClassLoader.loadClass` root C's initializer (rooted, not run: the run initializes as the JVM does, A18);
    `C.class.getMethod("m", ...)`, `getDeclaredMethod` C's
    members named m; `getConstructor`, `getDeclaredConstructor` C's constructors; `getField` the class;
    `MethodHandles.Lookup`'s `findVirtual`/`findStatic(C.class, "m", ...)` C#m, `findConstructor` C's
    constructors. The sites whose names are not constants are listed for review (`:reflective-sites :dynamic`).

  The report's `:metadata` holds the registry, the metadata's roots and errors, the sites and `:roots-absent`
  (specs whose class is not in the world: reported, not an error). `--own-roots entry` (program.edn's `:roots
  :entry`, `bin/arbace-go --build-program`) roots the program's own classes from its entry and these roots
  alone, not every member (`--own-roots all`, the default, keeps the REPL's world of §10.6). `--analyze-only` with
  `--resources` reports the same (`:services`, `:metadata-roots`, `:reflective-sites`, `:meta-roots` with the
  root keys), the day's light proof.

  **A root initializer is its class's initialization** (2026-12-06, branch `j2g-clinit-1206`: the Ghidra demo's G4
  judged run, its 6 exports equal to the JDK's but 17 extension points "not of interest": ElfAnalyzer, MapLoader,
  PeLoader and the others, rooted by A28's `--roots-by` rule, threw in their initialization, which Ghidra's
  ClassSearcher drops with every `LinkageError`). Every root spec gives its class's `<clinit>` key (`root-keys`), and
  so do the rule's (A28: `CLASS#<init>()V` and the initializer; the `{:names-in ...}` rule's `CLASS#<clinit>()V`), the
  reflective roots of main's lists and the stand-ins' roots. Reach had reached that key alone; the class's Go
  `C_clinit` (`decls/init-forms`) runs its superclass's `Init` first and its superinterfaces' that declare a default
  method, so the superclass's own `C_clinit`, unreached, was the stub `J2g_NotTranslated "p.Super.<clinit>"`
  (`ghidra.app.analyzers.AbstractBinaryFormatAnalyzer`, `ghidra.app.util.opinion.AbstractProgramWrapperLoader`,
  `AbstractPeDebugLoader`: abstract classes with no static initializer of their own, whose superclass has one). Now
  reach (`reach-st`) reaches any `<clinit>` key as the class's initialization (`init-st`, which `new`, a static call
  and a static field's access already used): JLS 12.4.2, the superclass chain's initializers and those of the
  superinterfaces that declare a default method, then the class's own; an interface implemented without a default
  method is not initialized with its implementor (JLS 12.4.1). A class kept only as a type, which no reached code and
  no root initializes, keeps its stub (nothing can run it but `Class.forName(name, true, ...)` of a name no root
  covers). Unit test: `bin/j2g-unit`'s `test-clinit-chain` (the fixture test/j2g/unit/clinit: a rule's ElfThing below
  the abstract AbstractFormat, no static initializer, below Base; DeepThing below two abstract levels; IfaceThing with
  WithDefault, an interface with a default method, and NoDefault, one without; each superclass's `C_clinit` code, not
  the stub, WithDefault's reached and NoDefault's not; the controls: OnlyType, kept only as a field's type, a stub, and
  without the rule's roots AbstractFormat's unreached; on 5838bac15 three of its checks fail).

  **A class literal** (`T` as a value, `ldc`) reaches its class's initializer (as its class's initialization) and, for a
  concrete class, every constructor, the class instantiated: reflection may initialize and instantiate it
  (`Class.forName`'s initialization, `newInstance`, `getConstructor(...).newInstance`; java-design-1122, queue 517's
  finding 1); an interface's literal uses the class alone. The rule was written in `scan-node!` (452714830), but `run`
  scans every node through its plans (`plan-node`), whose `:class-lit` plan only used the classes, so it never ran
  (found 2026-12-06 by G4's stubs: Ghidra's `GoRttiMapper` names the Go RTTI types it instantiates by reflection,
  GoArrayType, GoStructType and the rest, kept with stubbed constructors and initializers). Since branch
  `j2g-classlit-1206` both paths call `class-lit-st`, the plan each time (its effects are idempotent; a note of an
  unavailable class is the current method's). It over-approximates by design: a literal used only for `isAssignableFrom`
  or a map key reaches its constructors too. Unit test: `bin/j2g-unit`'s `test-class-literal` (the fixture
  test/j2g/unit/classlit: a concrete class's initializer and both constructors, an abstract class's initializer alone,
  an interface nothing; the controls: the literals are `:class-lit` nodes of the entry's code, and a class kept only as a
  field's type reaches nothing; on 040903ebe two of its checks fail).
- **Refusals, stubbed or dropped** (GH6 (iv), item A7 of the G1 plan). A program class j2g refuses (its header,
  members or analysis fail: a type outside the world and the edge, such as java.desktop's) never fails j2g, nor the build unless it is
  a class of ours (one c2j wrote, or arbace/lang's: doc/go/BUILD.md, `program_refused`, since c2j-recur-1231):
  as before (JCS69 (b)) it is not translated and its uses are operation-level stubs, and since A7 the stub's
  message names the refusal, `class p.C was refused by j2g: CAUSE` (`code/class-missing`), and the report's
  `:refused` sorts the refused and unavailable classes: `:stubbed [[class cause [method ...]]]`, a translated
  method of another class needs it (its operations there throw), `:dropped [[class cause]]`, nothing translated
  needs it (`meta/refusals` over reach's `:unavailable`). Under `--own-roots entry` an unreached refused class is
  dropped; under the REPL's world every class is rooted, and a class only the roots name is dropped too.
- **A method refused alone** (j2g-method-refuse-1201, 2026-12-01: the Ghidra demo's ANTLR job, StringTemplate 4's
  `org.stringtemplate.v4.ST` refused whole for its `inspect()`'s `new STViz(...)`, a Swing class whose members did not
  resolve, so that every use of ST threw). A method (not a constructor, initializer or field initializer) whose body's
  analysis fails with a message naming a class whose header or members failed to resolve in its round (JCS69 (b)'s
  causes, by `world/named-cause`, the whole name, internal or binary; not `world/related-classes`' fallback) is refused
  alone: `arbace.classes.analyze/*method-refusal*`, which j2g binds to `world/method-refusal` (the interpreter leaves it
  nil: unchanged), records it in its class's state, `:refused-methods {[name desc] why}`, and the rest of the class is
  analyzed; the local and anonymous classes its body declared and left unfinished fail with it (`:analysis-failed`;
  only the refused body creates them). Its Go body is `panic(jrt.J2g_Missing[any]("method p.C.m(desc) was refused by
  j2g: WHY"))`, the same UnsupportedOperationException `j2g: ...` a refused class's uses throw (`decls/refused-method-why`);
  reach notes it unavailable (`method refused: WHY`); the world, `report.edn` and `--analyze-only`'s report list them,
  `:refused-methods [[class name desc why] ...]` sorted (printed `j2g: method refused C.m(desc): WHY` by
  `--analyze-only`). Every other failure (a header, a field, a supertype, a constructor, a message naming no unresolved
  class, a class absent from the world entirely, `Unable to resolve class`) refuses the class as before. Each round's
  unresolved classes are taken once its classes resolved, so the outcome does not depend on the first round's analysis
  running beside the second round's resolution, and J2G_JOBS's byte-identity holds. The runtime's and javac's builds
  have no header or members failure, so their translations do not change. Unit tests: `bin/j2g-unit`'s
  `test-refuse-method` (the fixture test/j2g/unit/refusemethod: Tpl's inspect and viewer refused alone, the controls
  Holds, a constructor, and Typo, a failure naming no class, refused whole).
- **Declarations outside the world** (A8 and A8b of the G1 plan, the user's decision of round 48, 2026-11-16; built on
  branch `ghidra-a8`: `arbace.j2g.outside`). `--outside-platform DIR` (the platform's exploded modules, `bin/repr-java
  platform-dir`) and `--outside-classes DIR=ORIGIN` (a directory of class files: a binary jar on javac's class path
  alone, unpacked; repeatable) declare, beside the edge, the classes a program's sources were compiled against that
  neither the forms, jrt nor the edge has: `env/*declared*` is then a lookup over the edge's classes and these
  sources, in javac's order (the platform, then the directories in order), each class made on first use from its
  class file (`arbace.repr.java.classfile`) in the shape the JVM's reflection gave the edge (`env/reflect-info`'s: the
  modifiers, an inner class's from InnerClasses, ACC_SUPER off; no super for an interface; the fields with their
  constants; the methods and constructors, an inner member class's without the outer instance; the generic
  signatures; an annotation type's retention and targets; `@FunctionalInterface` and its method; an enum's constants;
  a record's components), read back as the edge's are (`edge/facets-value`). java.base was no source in A8 (its
  classes outside the world jrt's, the cut ones or refused on purpose); since A8c (below) its API is. An edge class
  keeps every facet the edge gives; one
  it lacks (java.desktop's `JPanel` recorded without its generics) is the class file's when the class is a platform
  class. A class so declared is outside the world: a class naming it analyzes and is translated, and each operation on
  it is a `J2g_Missing` stub that throws `UnsupportedOperationException` when reached, `class C is outside the closed
  world: declarations only, from SOURCE` (`java.desktop (the platform)`, `org.example:toyext:1.0`): the program's
  semantics where its code runs, a loud failure where it would need the class. A member of a translated class whose
  descriptor names such a class exists in Go, the type Go's `any` (`m/member-desc?`, `m/member-mdesc?`: a world method
  taking the outside interface, called with a world object implementing it, is no stub); a translated interface's Go
  type lists such methods too (`m/member-in-world?`, as `m/vmethods` gives them to its implementing classes, adapters
  and dynamic classes and `code/missing-reason` to its callers; until 2026-12-01 it took `m/mdesc-in-world?` and left
  them out: the Ghidra demo's sleighcompile, `DockingActionIf.createButton()` and its callers' Go "has no field or
  method"), and `Object`'s methods on a value of such a class, Go's `any`, are jrt's helpers (§5.8; `c.getClass()` on
  a `java.awt.Component` was a method call on `any`), and so are a world class's methods on such a value through the
  source's upcast, its receiver converted to the owner's Go type, unchecked (`jrt.As`; `code/invoke-val`; since 2026-12-05,
  A32's beans sample: java.awt.Component's `((AWTEvent) e).copyPrivateDataInto(...)` on a `MouseWheelEvent` was a method
  call on `any`; test/j2g/unit.ae's `test-outside-receiver`), and an anonymous or local class's captured local of such a class
  is a field of its struct, `any` (`decls/extra-fields` by `m/member-desc?`, as its constructor sets it); an inner
  class of a class not in the world (refused, as a `JPanel`'s) has neither `this$0` nor a constructor (its real
  descriptor names the outer class), so reading that enclosing instance and creating such a class are `J2g_Missing`
  (`code/missing-reason`'s `:this-path`, `:outer-param-path` and `:new` by the real descriptor), and a `super(...)` of
  jrt's hand-written class whose struct has no such `Ctor` method (`ReentrantReadWriteLock`) is one too, as `dyn`'s
  constructors ask (2026-12-01); a value of the class, a cast
  to it and an array of it stay stubs, and a catch of it catches nothing (no instance of it exists). The reflection
  tables (dyncf's, dyn's) still list only members whose descriptors are in the world. A constant of such a class is folded
  as javac folds it; an annotation of such a type is left out at run time, as AnnotationParser skips a type it cannot
  load; a world class implementing such an interface has the interface's world supertypes. A class no source declares
  is refused still. Left out of the declarations: the methods' annotations (javac copies them to bridges) and the
  NestHost attribute (the outermost class of InnerClasses). `report.edn`'s `:outside` lists the sources and every
  class declared, with its source. `program.edn`'s `:java :outside [:platform :class-path]` asks for it
  (doc/go/BUILD.md, "Declarations outside the world"); without the options j2g is unchanged. Unit tests:
  `bin/j2g-unit`'s `test-outside` (the fixture test/j2g/unit/outside, with the control that without the declarations
  the classes are refused); the program `test/programs/outside`, its runs `reach` and `reach-jar` the negative
  controls.
- **A8c** (2026-11-17, branch `h-ghidra-20`: the Ghidra demo's analysis after A8 left 20 failing classes, none
  run by the JDK's runs). Four generic completions of the declarations, all under `--outside-platform` alone:
  (1) **java.base's API** (`java.*`, `javax.*`) that neither the world, jrt nor the edge has is declared from the
  platform's java.base class files, its source `java.base (the platform)` (`outside/base-origin`;
  `java.lang.SecurityManager`, `java.lang.foreign.FunctionDescriptor` and `StructLayout`); java.base's internal
  packages stay refused. Such a class is a member's type (Go's `any`) only in a program's own class
  (`nm/own-class?`; `m/member-desc? owner d`, `member-mdesc?`, the call sites' `mdesc-missing owner`): the world's
  classes keep the members they have without the declarations, jrt's hand-written Go being written against them.
  (2) **An edge class's missing facets** are read from java.base's class file too (A8 did so for the other modules):
  `Thread.UncaughtExceptionHandler`'s and `ReentrantReadWriteLock`'s generics, which the edge recorded only for the
  world's questions; such a class keeps the edge's answers, is not outside and is not reported. (3) **The world's
  variants completed** (`outside/completion`, `analyze/*completion*`): a world class that is a platform class outside
  java.base (a jrt variant: `java.awt.Color`, which jrt cut of `Paint` and of its `ColorSpace` members) takes from
  the platform's class the interfaces it lacks, declared outside (Color implements `java.awt.Paint`, so
  `Graphics2D.setPaint(Color)` resolves) or, since 2026-12-06 (branch `j2g-paint-1206`), the world's own (a program
  that puts `java.awt.Paint` in the world, the Ghidra demo's G4 by A32's java.desktop subset, keeps jrt's Color:
  `test-outside-completion-world`); since branch `j2g-paint2-1206` each interface keeps the type arguments of the
  platform's Signature attribute (a variant that cut `PwOrdered<PwLevel>` but kept `order(PwLevel)` takes
  `PwOrdered<PwLevel>`, so the analysis makes the `order(Object)` bridge, the platform's own bridge being left out with
  the synthetic methods), a type argument naming a type variable the variant lacks or a class that does not exist
  refusing the class ("A8c: the platform's C implements I with type arguments naming ..."), and the class's interfaces
  take the platform's declared order, then the variant's own the platform has not, but those the platform's interfaces
  extend, transitively (since branch `n3-fixes-1206`: the variant's stand-in for an interface it cut, Color's
  `Transparency` for `Paint`, is dropped once that interface is back), so that they are the direct interfaces alone, as
  `getInterfaces()` lists them (Color: `Paint`, `Serializable`, the JDK's; `Transparency` reached through `Paint`). It
  takes too its public and protected methods, neither
  abstract, synthetic nor bridges, that it neither has nor inherits concretely through the supertypes it declares (a
  default of an interface the completion added is not inherited so: the platform's override of it is an outside member,
  never the default run in its place; since `n3-fixes-1206` neither is one the completion added to a supertype, a
  completed superclass's: `analyze/completion-supertypes` walks the supertypes leaving each class's completed
  interfaces out) and whose descriptors' classes exist
  (`getComponents(ColorSpace, float[])`, `getColorSpace()`, `createContext(...)`): derived `:outside-member` methods,
  whose Go bodies return `J2g_Missing`'s value, `method C.m(D) is outside the closed world: the world's C lacks it;
  declarations only, from java.desktop (the platform)` (`decls/outside-member-reason`). Constructors and fields are
  left out, and an interface is never completed, of methods or interfaces (a method there, or a superinterface's
  abstract one, would be every world implementor's). (4) **A file's
  own imports** (`analyze/file-import`, the unit's `:file-imports`, j2g's world): the files of a package share
  one namespace, whose imports were the union of theirs, the last file's winning a simple name two files import
  (Ghidra's `ghidra.util`: DateUtils' `java.util.function.Predicate` over AddressRangeIterators' commons-collections4
  `Predicate`); the file's own single-type import now resolves first, as JLS 7.5.1 means (not an outside matter:
  any program's two files can meet it). `bin/j2g-unit`'s `test-outside-completion` (the fixtures `q/Paints`,
  `q/Guarded`, `q/Imports` and `q/Watched` of test/j2g/unit/outside, each fix with its negative control: without
  the completion Paints is refused, with the edge alone Guarded, Watcher and Handler, a world class's member never
  names a java.base outside class, jdk.internal is not declared, without the file's imports Supplier is the
  namespace's).
- **Pruning before the analysis** (A30 of the Ghidra demo's G4 plan, GH6 (i); 2026-12-05, branch `g4-a30-1205`;
  `arbace.j2g.prune`). `--prune` (program.edn's `:prune true`, with `:roots :entry`; it implies `--own-roots entry` and
  is an error with `--own-roots all`, where every own class is a root) prunes the program's own classes (`nm/own-class?`)
  that no root reaches before the analysis: after the first round's headers and members resolved, before any
  `analyze-class!` (the load's first round, the runtime's, the JDK's and the program's classes, is analyzed one class
  after another, so a big program's analysis is its time and its memory: the analyzed bodies live until the
  translation).
  - **What is pruned.** The unit is a nest (a top-level class with every class declared in it). A nest reaches the own
    classes its Java forms name: every symbol of the forms and of their metadata (type hints, generic signatures,
    annotations) and a qualified symbol's namespace part (`C/m`, `C/1`), resolved as the analysis resolves a class name
    from the top-level class's scope (`a/resolve-class-sym`: member classes, the file's own imports, the namespace's,
    the package, java.lang), a dotted name also as a package with nested classes (`p.q.C.D`: `p/q/C$D`) and as a class
    with nested ones (`C.D`); and every string constant's qualified tokens that are an own class's binary or internal
    name (`Class.forName("p.C")`, `"Lp/C;"`). A nest no root reaches is pruned. Over-approximate by design: the reach
    after the analysis (RTA over the analyzed code) uses only classes the code names, and an inherited member class is in
    the nest of a supertype the class names, so what is translated is what it was without `--prune` (the unit test
    compares the reach's classes and methods over both worlds); only the temporaries' numbers (`RT/nextID`, taken one
    class after another in the first round) of the classes after a pruned one differ, which is why it is a plan key
    and not the default.
  - **The roots.** The `--root` and `--entry` specs' classes; native-image's metadata entries (unconditional, or once
    their condition's class is kept); a service's providers once the service's nest is kept, or always when the service
    is not the program's (the JDK's world is never pruned); the `--roots-by` rules' classes (A28, over the resolved
    supertypes; their initializers reached as their classes' initialization, their superclasses' with them: "A root
    initializer is its class's initialization" above); and every own class a `--resources` file names by its binary or internal name (a plugin list,
    log4j's `Log4j2Plugins.dat`, a properties file; files up to 16 MiB read as Latin-1), and in a Clojure source (`.ae`,
    `.clj`, `.cljc`: a `:main NS` program's namespaces, compiled in the second round after the prune) also by its
    simple name (a namespace's `(import '(p C))`); the services' files and the metadata are left to their own,
    conditional rules. The resources keep a class from the pruning without rooting it for the reach.
  - **Names in files outside the resources** (2026-12-06, branch `j2g-namesin-1206`: G4's every run stopped at
    `IllegalArgumentException: Invalid remote interface 'ghidra.framework.remote.RemoteRepositoryHandle'`, Ghidra's
    `Ghidra/Framework/FileSystem/data/client.rmi.serial.filter` naming five remote interfaces, `remoteIf=p.C;`, that
    Ghidra loads by `Class.forName` and tests with `isAssignableFrom`, read from its release tree and named by no form).
    A second kind of `--roots-by` rule (`:java :roots-by`), `{:names-in GLOB-or-[GLOB ...]}`: the files of the file
    system the globs match (`meta/glob-files`: `*` and `?` within a path's part, `**` across them; walked from the
    longest leading directory without a wildcard; bin/java-project resolves `$NAME/...`, an absolute path, else the
    model's base, as the model's paths, and lists the files in its plan's `roots-by-files` line, whose digests,
    `WORK/roots-by-files.sha256`, are in the program's key) are read as Latin-1 (16 MiB at most a file), tokenized as the
    resources' names are (`meta/text-names`, shared with the resources' scan: qualified tokens, dots as slashes, a
    descriptor's leading `L` also dropped: `[Lp.C;`), and every own class a token names by its binary or internal name
    is kept from the pruning and **rooted** by its initializer, the spec `p.C#<clinit>()V`: `Class.forName(name)`
    initializes the class (JLS 12.4.1), so its static initializer is reached as the JDK runs it, and the class with its
    supertypes is in the program, which `isAssignableFrom` needs; its constructors are not roots (a class named so is
    no instance factory; A28's rule is for that). A token that is no own class (a JDK class, a package's `p.*`, a name
    the program lacks) is ignored. `report.edn`'s `:roots-by` row of such a rule lists `:rule`, `:files` and `:classes`
    (A28's rows `:suffixes` in place of `:files`); the prune's `:roots-by-kind` counts its roots under `:roots-by`. Unit
    test: `bin/j2g-unit`'s `test-names-in` (the fixture test/j2g/unit/namesin: `ni.RemoteIf`, named only by
    `data/client.rmi.serial.filter`, kept with its superinterface and translated by the reach, `ni.Main` holding no
    constant naming it; the names of no own class ignored; the controls: without the rule both are pruned and not
    reached, a rule of neither kind refused).
    An A28 rule's `:name-suffixes` glob that is absolute (bin/java-project resolves a `$NAME/...` one into one) is read
    from the file system the same way (`meta/glob-files`), a relative one still matched against the resources' paths:
    G4's `$ghidra/Ghidra/*/*/data/ExtensionPoint.manifest` had matched no resource, its rule rooting nothing (n2's G4
    report: `:suffixes []`). Its files are listed and keyed with the `:names-in` rules' (`roots-by-files`). Unit test:
    `test-roots-by-world`'s manifest outside the resources (test/j2g/unit/rootsby/tree), with HEAD's behaviour, an
    unresolved `$NAME/...` glob reading nothing, as the control.
    Since review-1206 (2026-12-06): bin/java-project's plan makes each `--root NAME=DIR` canonical (a relative one had
    resolved `$NAME/...` globs into relative ones, which j2g read as resources' globs, matching nothing), and fails on a
    `$NAME/...` path that still does not resolve into an absolute one; j2g refuses a glob that reaches it as `$NAME/...`
    (`meta/unresolved-glob!`); `meta/glob-files` follows a symbolic link to a directory but not into a cycle (a
    directory whose canonical path is an ancestor's, `meta/walk-files`); a `:names-in` file over the 16 MiB is skipped
    with a warning naming it. A `:names-in` file's pattern lines (`a.b.*`, a serial filter's package pattern) root
    no class of the package: their token is the package's name (`a/b`), which roots a class only when one is so named. Unit test: `test-roots-by-paths`.
  - **A pruned class reached at run time.** It stays declared, marked analyzed with the failure "pruned before the
    analysis (j2g --prune, A30): ..." (its own header and member failures dropped from the load's), and is not analyzed
    or translated. A kept class's code that used one (an edge the scan missed) gets the refusal's stubs (A7): reach
    notes it unavailable, `report.edn`'s `:refused :stubbed` lists it, and each use throws
    `UnsupportedOperationException("j2g: class p.C was refused by j2g: pruned before the analysis ...")` at run time.
    A name no constant holds (`Class.forName(name)`, a scanner's) finds no pruned class: `ClassNotFoundException`, as
    for any class the closed world lacks; a reflective framework's classes need a rule (A28), metadata or a resource
    naming them. `report.edn`'s (and `--analyze-only`'s) `:prune` counts the own classes and nests, the kept and pruned,
    the roots by kind, the resource roots with the file naming each, the conditions held, the seconds, and lists the
    pruned top-level classes; A14's ranking (`bin/j2g-rank`) counts a run that loads a pruned class (or a class nested
    in one) under the cause `[:pruned ...]`, so a JDK run's class logs show before a build whether a run would meet one.
  - Unit tests: `bin/j2g-unit`'s `test-prune` (the fixture test/j2g/unit/prune: kept by code, a type hint, a constant
    string, an import, a nested class, a resource, a service's provider and A28's rule; pruned: a subtype nothing names,
    an unreached class, a rule's class of no listed suffix, a service nothing names with its provider, a class of
    another package; the reach over the pruned and the whole worlds equal; the controls: a needed class forced pruned
    is a stub naming the pruning, the resources' class pruned without them, `--own-roots all` refused) and `test-rank`'s
    pruned cause; the program `test/programs/prune` (its run `needed` the negative control: a pruned class asked by a
    name no constant holds fails loudly).
- **The run-path ranking** (A14, 2026-11-17, branch `h-g2-arbace`: the Ghidra case study's G2 plan, GH1 (b) made a
  tool; it replaces the demo's `bin/analyze-g1-reach.py`): `bin/j2g-rank OUT REPORT RUNS...` (`test/j2g/rank.ae`, on
  the tools' host) reads an `--analyze-only` report made with `J2G_MISSING` (`:missing`, an operation the translation
  stubs; `:analysis-failures`, a class refused) and lists of the classes runs loaded (the JDK's `-Xlog:class+load` lines,
  plain names, or EDN of one run or of `:runs`), and writes each run's stubs on its path, by cause, and the causes
  ranked by the runs they alone block (`:sole`: fixing that cause unblocks them), then by the runs they block. A
  cause: `[:outside SOURCE]` (the declarations' source: a platform module, a jar's coordinate), `[:jrt-lacks CLASS]`,
  `[:world ...]`, `[:refused NAME]` (the unresolved name's first two parts), `[:other ...]`. A run's path is the
  classes it loaded, so a stub is counted though the run may not execute it. Unit test: `bin/j2g-unit`'s `rank:`
  over `test/j2g/unit/rank` (test/programs/outside's reasons), with its controls (an empty list ranks nothing; a list
  naming no stubbed class blocks no run).

### 4.2 Go packages

Go packages cannot import each other in a cycle; Java packages do (`java.lang` and `java.util`
use each other, and the hand-written `String` uses translated classes that use `String`). So:

- j2g computes the **strongly connected components** of the Java package dependency graph of
  the closed world (a package depends on another when one of its classes names a class of the
  other in a declaration or in code).
- **A Go package holds one or more whole components**, by a fixed table, and the table must
  induce no Go import cycle (checked). The table for B1a:

| Java packages | Go package | forms namespace |
|---|---|---|
| `java.*`, `javax.*`, `jdk.internal.*`, `sun.*`, `com.sun.*` (the translated closure, the shims, the stubs; `com.sun.*` since amendment SC3, accepted 2026-10-10: the SunJCE provider) | `arbace/jrt` | `go.arbace.jrt` |
| `arbace.lang` (the runtime, the evaluator's classes) | `arbace/lang` | `go.arbace.lang` |
| the program's `main` (§10.6) | `arbace/cmd/arbace` | `go.arbace.cmd.arbace` |

`arbace/lang` imports `arbace/jrt`; jrt imports only Go's standard library and the patched
runtime's two functions (§9.3). The module is `arbace` (`program.edn`: `{:module "arbace" :go
"1.27"}`, BUILD.md); the build is `bin/build-go` over the forms tree. The synthetic check of
§13.6 shows that gc handles a package of jrt's size.

**As built: a program's own classes under the JDK's prefixes** (2026-12-04, the Ghidra demo's job 4, round 3; doc/JOURNAL.md,
"A program's own class under the JDK's prefixes stays the program's"). The table's rows are prefixes (`names/jdk-prefix?`:
`java`, `javax`, `jdk`, `sun`, `com.sun`, `org.xml`, `org.w3c`, `org.ietf`, `org.jcp` and the JDK build's tools), and a
program's library may use one: msv's `com.sun.msv.*` and xsdlib's `com.sun.xml.util`, read as sources, went into `jrt` named by
their simple names (two `XmlChars`, four `AttributeState`, `com.sun.msv.datatype.xsd.Comparator` beside `java.util.Comparator`:
686 Go names declared twice) and made `jrt` import the program's `jp_4` (an import cycle). The rule as built: a class under a
JDK prefix is the JDK's (`:jrt`, named as before) unless it is one of the program's own (`names/program-classes`): a top-level
class of j2g's `--entry-classes` trees (the program's class path entries, which `bin/arbace-go --build-program` passes for a
program with `:java` modules) whose package the JDK does not hold, neither the converted JDK (`--jdk`'s forms, a package file
`p.ae`) nor the platform (`--outside-platform`'s exploded modules, a class file in directory `p`). Those classes, with their
nested ones, are placed and named as any program class (`lang`, or `jp_K` when split; `J_..._J`), and are not `qualified?`
under a tool-module prefix (a program's `javax.xml.bind`, gone from the JDK since 11, is `J_javax_xml_bind_..._J`, not
`Jv_`). A class of a JDK package stays the JDK's, as a class path's class in a named module's package is the module's on the
JVM: a `:jdk-extra` module's forms, an `--entry-classes` tree of their own (`bin/java-project`'s `NNN-java.xml`), stay in
`jrt`, which for java.xml's packages outside `jdk/forms` (Xerces', `com.sun.org.apache.*`) needs the platform (`:outside
[:platform]`, which a `:jdk-extra` program has for the rest of the module). The set is read once at the run's start
(`main/program-classes!`, before any name is asked) and is empty without `--entry-classes`: the shipped and gate builds,
javac's tool world, Java's compiled level, the Clojure suite's `:jdk-extra` program and every `test/programs` sample (none
holds a class under a JDK prefix) are named and placed as before, by construction. The light proof: `bin/j2g-unit`'s
`test-program-classes` (fixtures `test/j2g/unit/jdklike` and `jdklike-jdk`, the old rule's collision as the control) and
`test/j2g/gonames.ae --program ARGS` over a program's j2g arguments, round 3's: the old rule 30 Go class names declared twice
and 521 of the program's classes in `jrt`, the rule as built 0 and 0 (434 classes of msv and xsdlib the program's).

gonames' other two kinds (2026-12-05, after A32's beans sample stopped on both in its second build, which the classes' names
alone do not show): (a) a translated class of `jrt` whose type, interface or Class variable (`NAME`, `NAME_I`, `NAME_class`) a
package-level name of jrt's hand-written Go declares (its funcs, vars, consts and types as §4.4's collision check counts them,
`arbace.j2g.jrt/scan` less the stand-ins' files: `java.awt.Image` beside `jrt/image.ae`'s var `Image`), and (b) two cut
classes (§4.1) of one Go package with the same name, both declaring `NAME_class` in `j2g_cut.go` (`java.awt.im.InputContext`
beside `sun.awt.im.InputContext`). The cut classes are taken as the classes the world's forms and the embedded namespaces
(`arbace/`) name, by imports, qualified symbols and, with the outside's classes (`--outside-platform`, `--outside-classes`), a
file's own package's simple names, that the world does not hold: a superset of what a run cuts (no reach). A pair whose name a
class of the world takes is counted apart, as possible: `m/go-name` names each by its binary name (`Cut_...`) when that class
is translated. The public members' types the embedded names' cut classes add (one level) are left out: j2g leaves out such a
type itself when its name meets another's. Each kind has its negative control, the pair under its name before its rename
(`Awt_Image`, `Awt_Im_InputContext`), which must be reported; and the pair as `arbace.j2g.names` names it must not meet. With
the two renames taken out, `--program` over the beans sample's arguments reports exactly the two names its build stopped on.

**As built: the program's packages** (2026-12-02, stages (a) and (b) of the user's decisions of that day on the Ghidra
program's `arbace/lang` object; doc/JOURNAL.md, "the Ghidra demo's jobs 3 and 4", "what fills arbace/lang's 6.67 GB
object", "The user's decisions on the Ghidra program's 6.7 GB arbace/lang object"). Go's object format keeps its block
offsets as uint32, so no package's object may reach 4 GiB; SleighCompile's `lang` was 6.67 GB, 54% of it gc's wrappers of
the 183 proxy types' promoted `dynCore` methods (§5.12). A big `--program`'s own classes therefore get a package of their own:

- **When.** `arbace.j2g.main/split-program!`, after the reach: the classes `nm/own-class?` puts in `lang`, when their
  Java forms files exceed `split-threshold` (8 MiB; `J2G_SPLIT_BYTES`), or always with `--split on` (`J2G_SPLIT=on`;
  `off` never; `auto` the default; `bin/arbace-go --build-program` passes `J2G_SPLIT` when set, else `--split on` for
  `program.edn`'s `:split true`). Below the threshold, which every sample of `test/programs`, the test build's fixtures,
  Java's compiled level's shards and diffcheck's corpora are, and without `--program` (the shipped and gate builds),
  nothing is written differently: j2g's output is byte for byte the unsplit one. report.edn's `:split` records a split.
- **The table.** `nm/program-packages` maps a top-level class to its package (`"jp"`), and `nm/pkg-of` reads it after
  the compiled namespaces'; `nm/program-pkgs` holds every package of the split (`:jp`, `:jpdyn`, `:jpdyn_1` ...),
  `nm/program-pkg?` asks it, `nm/compiled-pkg?` no longer counts them, `nm/user-class?` does (the `J_..._J` names and
  `J_` files stay). A split by the class graph's components (stage (c)) fills the same table with several packages.
- **The packages.** `arbace/jp` (the program's classes, with their own literal pool, conversions, frames, cut classes and
  registrations, and the FromFn of its functional interfaces, `arbace.j2g.fromfn/*pkg*`), `arbace/jpdyn` (§5.12's
  program half) and its shards `arbace/jpdyn_N`. Imports: `lang` ← `jp` ← `jpdyn` ← `jpdyn_N` (and the compiled
  namespaces' packages may import `jp`); `cmd/arbace/main.go` imports them all, the entry's by name (`jp.J_..._main`),
  the others blank (registration), and `image_types.go` their struct types (stage (c): `jp_1` ... `jp_N` in place of
  `jp`, below). `checks/import-cycles` checks the emitted
  files' imports (`out/file-imports`, the streamed ones' recorded as they are written): a cycle is an error naming
  the edge and the file. jrt's `throwable.ae` is written with `isEvalInternal` also hiding `arbace/jpdyn...` frames
  (`main/split-frames`).
- **DWARF.** `bin/arbace-go --build-program` builds `arbace/jrt`, `arbace/lang` and `arbace/jp...` with
  `-gcflags=...=-dwarf=false` (`bin/lib/program.bash`'s `program_dwarf_flags`): the link drops DWARF anyway (`-s -w`);
  those packages are compiled for the program whatever the flags, while the rest (std, goi's, ci's, pyi's, the
  compiled namespaces') stay the gate build's in Go's cache (gcflags are in the action ID). Java's compiled level's and
  the suite's program builds keep their flags. Javac's tool (`--build-java`) is built so too since 2026-12-26: with DWARF its
  largest object was 4,375,102,613 bytes, over the 4 GiB of the format, and the linker stopped with a slice out of range.
- **Sizes.** Measured (M) on `test/programs/split-proxy` built split, without DWARF (Go's cache, `go list -export`):
  `lang` 187 MB (the shipped runtime-only `lang`, with DWARF and its 183 DynSub types: 2.37 GB), `jp` 4 MB, `jpdyn`
  39 MB, `jpdyn_1` 917 MB and `jpdyn_2` 915 MB (92 and 91 DynSub types of 4,329 slots and 1,303 markers: about 1.77 KB
  of object a promoted method, all in), `jrt` 1.34 GB. Estimated (E) for SleighCompile from those and the survey's
  measured object: `lang` about 0.2 GB, `jp` about 1.5 GB (its program's functions, 1.03 GB without their DWARF, and
  their types and tables), `jpdyn` about 0.08 GB, four shards of about 0.91 GB (183 types x 11,232 methods, 2.06M
  wrappers, 3.6 GB in all), `jrt` about 1.25 GB; the compiled namespaces' packages unchanged (the biggest,
  `aot_arbace_cpp_sema`, 166 MB). Junitg1 and bigger: stage (c) for `jp`; the shards follow `J2G_SPLIT_SHARD_METHODS`.

**As built: stage (c)** (2026-12-02, the third stage of the user's decisions of that day; the design doc/go/J2G-SPLIT-SCC.md
with its recommended answers to Q1-Q9; doc/JOURNAL.md, "Ghidra's stage (c) built"). A split program's own classes over
several Go packages along the class graph's strongly connected components, so that no package's object nears Go's 4 GiB:

- **When.** `split-program!` with the split on (stage (b)'s rule) and the program's forms over one package's budget,
  `split-pkg-bytes`: `--split-pkg-bytes N`, else `J2G_SPLIT_PKG_BYTES`, else 4 MiB of Java forms (`arbace.j2g.split/
  default-pkg-bytes`); `program.edn`'s `:split-pkg-bytes` passes `--split-pkg-bytes` unless the variable is set. Within the
  budget the graph is not computed and every class is in `jp`: stage (b)'s output byte for byte. A packing into one
  package (one component over the budget holding everything) is named `jp` too.
- **The graph** (`arbace.j2g.split/class-graph`, pure, parallel by node over `m/jobs`). A node is a Java forms file's
  classes (its top-level classes and their nested ones), named by its least top-level class: j2g writes a file's classes
  into one Go file (`source-top`), so the file, not the class, is the unit. Its weight is the file's bytes. An edge goes
  from a node to every other node a string of its classes names, by kind (`split/kinds`): `:supers` (`:super`,
  `:interfaces`, `:outer`), `:fields` (fields' and record components' descriptors), `:methods` (every declared method's
  descriptor, a constructor's real one, its throws), `:annotations` (the class's, fields', methods' and parameters', forced
  and scanned), `:code` (a deep scan of the analyzed nodes of the reached methods, `reach/method-code`, `<clinit>`'s
  among them: every string of every map, vector, list and set, map keys too, each collection once, but the keys `:scope
  :member :meta :frame :restart :boundary :sig :signature :type-annotations` and a `:const` node's `:val`; `walk-nodes`'
  skipped `:b :temp :field :method :ctor :sam :var` are entered, the locals' and members' types), and `:cuts` (a name
  outside T whose top-level class is a node's: that node to the nodes of its supertypes, `env/info` transitively,
  `j2g_cut.go`'s `Define`). A string is the classes of a descriptor or signature when it starts with `(` or `[` or is
  `L...;`, else itself; `top-of` maps a class to its node; other names are dropped, a compiled namespace's class recorded
  (`:compiled`).
- **Components and packing.** `split/components`: an iterative Tarjan over the nodes in sorted order, each node's
  successors sorted; its emission order puts each component after those it reaches. `split/pack`: each component, in
  that order, into the lowest package at or above its dependencies' highest with room under the budget, else a new one
  after the last; a component over the budget alone in a new one. `split/package-names`: `jp_1` (the lowest, importing
  only `lang` and `jrt`) ... `jp_N`. `split/plan` gives `nm/program-packages`, each node's reach (the packages its Go may
  import: its own and its dependencies'), the packages' nodes and the report.
- **The rest of the output** was already written over a package list by stage (b) (literal pools, conversions, frames,
  cut classes, registrations, FromFn by `m/pkg`, `main.go`'s imports, `image_types.go`, jpdyn's imports through
  `pkg-of`: `jpdyn` and its shards `jpdyn_N` import each `jp_K` they name, every package of a program interface among
  them, and `main.go` imports every `jp_K`; no `jp_K` names `jpdyn`, so the order is `lang` <- `jp_1` ... `jp_N` <-
  `jpdyn` <- `jpdyn_N`), so stage (c) changes three places: `names/class-pkg-rank` orders the packages (`jrt` and `lang` 0, `jp` 1,
  `jp_K` K, a compiled namespace's above them all) and `names/adapter-pkg` puts a lambda adapter of `[fi & markers]` in
  the highest package of its classes, `fi`'s on a tie (`code/adapter-sym` and the adapters' loop; Q9: below the
  threshold, and whenever no marker is a program class above `fi`, `fi`'s package as before); `out/cut-type-expr` names a
  class of a lower program package (a cut class's world supertypes, which the `:cuts` edges put at or below it).
- **The checks.** `checks/import-cycles` as in stage (b). With several packages, `checks/unexplained-imports`: every
  import `jp_i -> jp_j` of a file must be in the file's reach, a `J_` file's its node's, a package's generated file's its
  nodes' and its lambda adapters' classes' nodes'; one that is not names the file, the import and the first name of it the
  file writes (an edge kind the scan missed) as an error with `J2G_SPLIT_CHECK=1`, else as a warning, and report.edn's
  `:split :unexplained` lists them. `checks/compiled-imports` (a compiled namespace's package importing a `jp_K`) and a
  node naming a compiled namespace's class are errors with several packages (Q8: not designed until a program needs it;
  one package, `jp`, keeps stage (b)'s rule). A component whose forms times `split/object-per-forms-byte` (71, E) exceed
  2 GiB is warned about (Q4). report.edn's `:split` gains `:pkg-bytes` and, when the graph ran, `:graph` (`:nodes :edges
  :components :largest :oversized :warned :by-package`, each package's name, bytes, nodes and classes); j2g prints the
  graph's line. `bin/arbace-go`'s program key holds `J2G_SPLIT_PKG_BYTES` and `J2G_SPLIT_CHECK`.
- **Tests.** `bin/j2g-unit`'s `test-split-scc` over `test/j2g/unit/split-scc` (each edge kind's edge, Tarjan, a package a
  component at a budget of 1 byte, the adapter of `(& I M)` in the higher package, the classes translated with no cycle
  and no unexplained import, one package `jp` above the fixture's size, and the negative control: without the `:fields`
  kind P's import of Q's package is unexplained); `test/programs/split-scc` (`:split-pkg-bytes 1`, a part of
  programs-full: 9 classes in 9 packages, `jp_1` ... `jp_9`, the marker adapter in `jp_4`, Marker's, `jpdyn` importing
  `jp_2` and `jp_4`, the program interfaces' packages; its run against `main.out`) and `test/programs/split-proxy` built
  with `J2G_SPLIT_PKG_BYTES=1` (4 packages), each built and run by `bin/arbace-go --build-program --check` with `J2G_SPLIT_CHECK=1` (no
  unexplained import, no cycle); split-proxy at the default budget, one package `jp`: j2g's output byte for byte stage
  (b)'s (its kept build's `prog`), but the program's embedded copy of `arbace/j2g`'s sources.
- **SleighCompile (E).** `split/plan` over the design's measured graph (4,878 files, 33,744 edges, the night's printed
  `lang`, a lower bound of the scan's) gives what `pack.py` gave: 2,871 components; at 4 MiB 6 packages of 4.19, 4.19,
  4.19, 4.19, 6.96 (the 966-class component, oversized) and 3.18 MB of forms, the largest about 0.49 GB of object without
  DWARF; at 8 MiB 4 packages. The scan's graph is an over-approximation of it, so its components can only be as large or
  larger: tonight's run measures them.

### 4.3 Files and layout

- **One Go file per Java source file** (per Java forms file), holding the Go forms of its
  top-level class and every class nested in it, in the order of the Java forms. Its name is
  the Java forms file's name for `arbace/lang` (`PersistentVector.go`) and, in jrt, the Java
  source path with `/` replaced by `_` (`java_util_HashMap.go`,
  `jdk_internal_math_FloatingDecimal.go`; jrt's own Java likewise, by its JDK path:
  `java_io_FileDescriptor.go`, `jdk_internal_jrt_StandardStreams.go`, amendment K1). A
  Java forms file holding several top-level classes gives one Go file for all of them,
  named after it (`FxClasses.go`; amendment W1, accepted 2026-10-09). A name whose last `_`-separated element before `.go`
  is a GOOS, a GOARCH or `test` gets `_j2g` appended, since gc reads those suffixes as build
  constraints.
- **Generated files per package**: `j2g_classes.go` (the member tables and class registrations,
  §5.11), `j2g_strings.go` (the string literal pool, §7.5), `j2g_frames.go` (the frame table,
  §7.9.6), `j2g_cut.go` (cut classes, §4.1), `j2g_up.go` (the `Up_` conversions, §5.6),
  `j2g_lambdas.go` (the adapters `F_Fn` of the package's functional interfaces, §7.11); in
  `arbace/lang` also `j2g_dyn.go` (the dynamic object type and `Compiler$Dyn`'s natives, §5.12)
  and `j2g_fromfn.go` (the functional interfaces' `FromFn`, §7.11); in `arbace/jrt` also
  `j2g_support.go` (j2g's helpers `J2g_*` and what j2g generates into jrt's package, §11) and
  `j2g_init.go` (the eager initialization of replaced stand-ins, below) (amendments C2-C5, E4,
  E5, accepted 2026-10-09).
- The forms tree follows Go forms SPEC §4.1: j2g writes, under its `--out` directory OUT
  (`target/arbace-go/j2g/` for `bin/arbace-go`), `OUT/gen/go/arbace/jrt/java_util_HashMap.ae` and
  so on, and the program root `OUT/prog/` merging them with jrt's hand-written forms, with its
  `OUT/prog/go/arbace/jrt.ae` (`ns`, `go/package`, `load`s). It is
  regenerated, not tracked, as converted Go is (repr/go decision 9).
- **jrt's hand-written forms** are source, tracked, in a forms root of their own (§16 Q19),
  `go/arbace/jrt/*.ae`; the build merges the two trees into one program root before
  `bin/build-go`. j2g's files and jrt's are told apart by name: hand-written files never begin
  with `java_`, `jdk_`, `sun_` or `j2g_`.
- **Stand-ins** (amendment J9, accepted 2026-10-08). Until j2g's output joins the build, jrt's
  hand-written classes throw, catch and implement JDK classes j2g will translate (the
  exceptions, `Serializable`, `Comparable`, `CharSequence`, `Runnable` ...). The files
  `go/arbace/jrt/standin_*.ae` hold stand-ins for them, tracked, in exactly the shapes this
  spec gives translated classes (§4.4's names, `C_I` and `Self_C` for non-leaf classes,
  `C_New_...` and `Ctor_...`, forwarders, `Ref`, `GetClass__Class`, `Clone__O`, `C_InstanceOf`,
  `C_Cast`, `C_class`), so that jrt and translated code meet at the final names now. They are
  generated (`test/jrt/standins.ae`), except `standin_timeunit.ae`, hand-written because the
  generator writes only exceptions and interfaces. `standin_reflect.ae` (generated by
  `test/jrt/standins_reflect.ae`: the wrappers `Number`, `Boolean`, `Character` ... `Void`,
  `java.lang.reflect.Type`, `InvocationTargetException`) is one of them (amendment R19, accepted
  2026-10-08). When j2g's output joins, the translated classes define the same names; jrt's
  core uses only their constructors and interfaces, so a change of leafness in the larger
  closed world does not affect it. **All 64 stand-ins are translated classes in an j2g program**
  (amendment K3, accepted 2026-10-09; the 26 without sources before phase 2C were added to the
  JDK input from jdk26u, K1): no `standin_*` class remains hand-written there, each replaced as
  below. The stand-in files are not deleted: they remain **only for jrt's own build**
  (`bin/jrt build`, `bin/jrt test` without j2g, which has no translated classes); nothing in
  them is meant to stay otherwise. `bin/jrt build|test --prog DIR` builds or tests jrt within an
  j2g program root, the stand-ins replaced.
- **Replaced stand-ins** (amendment C3, accepted 2026-10-09). A stand-in whose class has class
  forms in the world is replaced by the translation: j2g filters jrt's hand-written forms for
  the program (a stand-in file whose classes are all replaced is dropped, otherwise the
  stand-in's forms are removed, its groups and helpers included), and the replacing class's
  static initializer and members are reachability roots. A replacing class whose static
  initialization is not trivial (§6.2) is **initialized eagerly**, by `init()` of package jrt
  (`j2g_init.go`), because jrt's hand-written code reads its statics directly as the stand-in's
  package variables, without `C_Init()`. This is the one exception to §6.3. Replaced stand-ins whose statics jrt's
  hand-written code does not read (but its tests, on the stand-in) initialize on first use as
  any translated class: j2g's `lazy-standins`, `java.util.Locale` and `Locale.Category`, whose
  initialization needs much of the program (amendment TL2, accepted 2026-10-11).
- **Positions.** j2g writes no Go positions (Go forms SPEC §10, forms built by a program): the
  printer lays them out as gofmt would. For stack traces (§7.9.6) every function form carries
  the `:line` of its Java forms member, and the build uses the printer's `--line-file` option,
  so that gc's line tables name the Java forms file (`arbace/lang/PersistentVector.ae:137`).
  **As built** (amendment W1, accepted 2026-10-09): the analyzer keeps each form's line on its
  node and each member's line on the member (`arbace.classes.analyze/analyze`,
  `arbace.classes.parse/parse-member`; no emitted byte changes). j2g binds the line of the node
  it translates and puts it, as `:j2g/line`, on every statement it writes and on each method's
  declaration, and lays the forms text out on those lines: a form whose line the text has not
  yet passed is written on that line, so that the reader's `:line` is the Java forms line;
  otherwise it gets an explicit `^{:line n}`, and so does every list inside it without a line of
  its own (the reader keeps an explicit `:line`, Go forms SPEC §10.1). Package-level
  declarations are written sorted by line (Go does not care about their order), so explicit
  lines are rare. Every build of j2g's output (`bin/j2g-check` included) uses `--line-file`,
  so gc's line tables, Go's tracebacks, pprof and jrt's `StackTraceElement`s name the class
  forms file and line (`at j2g.fixtures.FxOuter.classify(FxClasses.ae:144)`). Costs measured:
  the forms grow 11%, a warm build about 10%, the executables shrink 4%.

### 4.4 Names

Every generated Go identifier is exported, so that `arbace/lang` can use what jrt declares and
the reflection tables can refer to everything. Java names are kept verbatim where Go allows;
`$` (not allowed in Go identifiers) becomes `_`.

**Types.**

| Java | Go |
|---|---|
| class, interface, enum, record `p.Outer$Inner` | `Outer_Inner`: the binary name after the package, `$` → `_`; `X` prepended when the first character is not an upper-case letter |
| anonymous and local classes `Outer$1`, `Outer$1Local` | `Outer_1`, `Outer_1Local` (the analyzer's javac names) |
| a class outside Arbace's runtime and the JDK in `arbace/lang` (a user's Java forms, the conformance check's tests, diffcheck's corpora, the fixtures: `arbace.j2g.names/user-class?`; JCS15 (a), doc/classes/JAVA-CONFORMANCE-SURVEY.md, "As built: JC2") `p.q.Outer$Inner` | `J_p_q_Outer_Inner_J`: its whole binary name between `J_` and `_J` (as a compiled namespace's class is between `A_` and `_A`), so that two packages' `Basic`s never meet in `lang` and a suffix (`_New`, a static member's `_Name`) cannot make another class's name; its Go file `J_p_q_Outer.go`, the forms file's path, so that `pack/SuperClass` and `mypackage/Superclass` are not one file on a case-insensitive file system |
| the interface type of a non-leaf class `C` (§5.3) | `C_I` |
| the adapter of a functional interface `F` (§7.11) | `F_Fn` |

**Classes jrt provides** (amendment Y1, accepted 2026-10-09). A class that jrt provides and j2g
does not translate is named by the Go name jrt registers for it (its class variable's name less
`_class`), which may differ from the name the table derives from the Java name: jrt's
`ReentrantLock_ConditionObject` is `AbstractQueuedSynchronizer$ConditionObject`.

**Members of classes** (methods with a receiver on the class's struct; fields of the struct):

| Java | Go | example |
|---|---|---|
| instance field `f` | `F_f` | `cnt` → `F_cnt`, `_meta` → `F__meta` |
| instance method `m` with descriptor `(P1...Pn)R` | `M_P1_..._Pn__R`, with `M` the name with its first letter upper-cased; `M__R` without parameters | `equiv(Object)boolean` → `Equiv_O__Z`; `count()int` → `Count__I`; `invoke(Object,Object)Object` → `Invoke_O_O__O` |
| its implementation, in a non-leaf class (§5.4) | `Impl_` + the method's name | `Impl_Equiv_O__Z` |
| constructor body `<init>(P1...Pn)V` | `Ctor_P1_..._Pn`, or `Ctor` | `Ctor_I_I_PersistentVector_Node_O1` |

**Package members** (one Go package holds many classes, so class members are prefixed by the
class's Go name):

| Java | Go | example |
|---|---|---|
| static field `f` of `C` | `C_f` (a `var`, or a `const` for a constant, §6.1) | `PersistentVector_EMPTY`, `Var_dvals` |
| static method of `C` | `C_` + the mangled method name | `Util_Equiv_O_O__Z`, `Murmur3_HashInt_I__I` |
| allocation and construction (`new C(...)`) | `C_New_P1_..._Pn`, or `C_New` | `Reduced_New_O` |
| interface `J`'s default, private and static methods | `J_` + the mangled name, taking the receiver first for the first two | `Iterator_ForEachRemaining_Consumer__V` |
| the `Class` object of `C` | `C_class` (`class` cannot be a Java field) | `Reduced_class` |
| class initialization (§6.2) | `C_Init()`, with its state `C_init` | |
| `instanceof C`, checked cast to `C` (§5.7) | `C_InstanceOf(x any) bool`, `C_Cast(x any) T` | |

**Codes of the descriptor.** The parameter and return codes are: `Z B C S I J F D` for the
primitive types and `V` for `void`, as in descriptors; `O` for `java.lang.Object`; the Go type
name for any other class (`String`, `ISeq`, `PersistentVector_Node`); an array is its element's
code followed by its dimension count (`O1` for `Object[]`, `I1` for `int[]`, `String2` for
`String[][]`). The descriptor is the **erased** one the analyzer records, return type included:
two methods of one class differ in it exactly when the JVM tells them apart, so bridge methods,
covariant returns and overloads all get distinct names, and an override always has its
overridden method's name. That is what lets Go's method sets do Java's dispatch (§5.4).

**Generated members that are not Java's** have names no Java member produces: Java's fields
start with `F_`, Java's methods contain `__`, constructors start with `Ctor`; so `Ref` (§5.6),
the markers `Is_J` and the accessors `Self_C` (§5.3, §5.5) are free. Per class, the package
members `C_class`, `C_Init`, `C_init`, `C_clinit` (the static initializer, §6.2),
`C_InstanceOf`, `C_Cast`, `C_New...` and `Up_C_I` (§5.6) are generated. **Reserved suffixes**
(JCS43 (a), doc/classes/JAVA-CONFORMANCE-SURVEY.md, "As built: JC2b"): a static field (or enum
constant) whose munged name is one of the suffixes j2g derives package members from (`class`,
`Init`, `init`, `clinit`, `clinit_pK`, `I`, `InstanceOf`, `Cast`, `members`, `New...`, `Fn...`, and since 2026-11-30 the member
table's dispatch functions `invoke`, `new`, `get`, `set` (§5.11), `SerialNew`, `AnnNew` and `ann`: the Ghidra demo's
`ghidra.framework.data.TransientDataManager.set` was `C_set` beside its table's `C_set`;
after any `_f` of its own; an enum's `C__VALUES` is its own field `$VALUES`) gets `_f` appended, as locals get `_`: `static int init` of
`C` is `C_init_f`, beside `C`'s initialization state `C_init` (`arbace.j2g.names/reserved-member`).
Static methods need no mark: their names hold the descriptor's `__` and return code, which no
derived suffix does.

**Cut classes named as the world's** (2026-11-30): a class outside the world that code names (a cut class, §4.1)
whose Go name a class of the world has in its Go package, or one of jrt's hand-written types or Class variables, is named
by its binary name after `Cut_` (`javax.swing.Timer` beside `java.util.Timer` is `Cut_javax_swing_Timer`;
`arbace.j2g.names/cut-class-name`, applied by `arbace.j2g.model/go-name` once reachability has fixed the world, from the
index `model/taken-go-names`): its `C_class` and member table never meet the world class's, and a class literal of it
never names the other class. A cut class whose name no class of the world has keeps its simple name.

**A cut class's supertypes as its package sees them** (2026-12-01): a cut class's `C_class` names its superclass and
superinterfaces in the world as code of its Go package does (`jrt.EventListener_class` from `arbace/lang`, where a
`--program`'s own cut classes are: the Ghidra demo's `docking.DockableComponent`), and one with no Class object there (jrt's
hand-written class without one, a class of `arbace/lang` named from jrt) stands for its own supertypes, as one outside the
world does (`arbace.j2g.out/cut-forms`, through `cut-type-expr`). A dynamic class's slot result of a type outside the world
(`java.awt.Component`, Go's `any`) is the slot's value itself, of an array of one `jrt.As[*jrt.RefArray]`, and of jrt's
hand-written class without a `C_Cast` `jrt.As[T]` (`arbace.j2g.dyn/convert-result`).

**Package-private methods across packages.** A package-private method is not overridden by a
method of a subclass in another package (JVMS 5.4.5); with the same Go name it would be. When
the closed world has such a pair, j2g appends `_pp_` and the Go package's name to the
package-private method's names (`Tailoff__I_pp_lang`) and reports it. None was expected in B1a's
world (checked at translation); the first came with java.time (TM7, below). **As built**
(amendment W4, accepted 2026-10-09): the check
compares **Java packages**, not Go packages (`java.util` and `java.util.concurrent` share jrt,
and a pair across them would collide just the same), and a pair found is an **error** (j2g
exits 1, `report.edn` `:package-private-overrides`), not renamed: the cure, a member entry in
the rename table below, is added when one is found. The first pair found
(`TimeZone.getOffsets(long, int[])`, package-private in java.util, and `ZoneInfo`'s public one in
sun.util.calendar, with java.time; amendment TM7, accepted 2026-10-10) is resolved by a variant
that cuts `TimeZone`'s method, which nothing in the world calls on a `TimeZone`: j2g has no
member renaming (a renamed method's callers and overrides would have to follow). **As built
(JCS122 (a), 2026-11-20; doc/classes/JAVA-CONFORMANCE-SURVEY.md, "As built: JCS122 (a)")**: j2g
renames such a family where the world has a pair, and only there (`arbace.j2g.model/pp-families`):
among the declarations of one name and descriptor, the translated classes' and their supertypes',
a family is a component of JVMS 5.4.5's overriding (an interface's method, a public or protected
one, or one of the same Java package is overridden); the family holding the overridden side of a
pair (a package-private method in a superclass that the subclass's does not override) is renamed
`NAME-pp-PKG` (the Java package's slashes as dashes; Go's `Name_pp_pkg__R...`, as
`GetSetStateFields_pp_java_util__I`) in its definitions, the class interfaces, the dispatch keys
(`vmethods`, `impl-of`: the forwarders of every concrete subclass, the DynSub types), the calls
resolved to it (`vbase`: the declaration in the receiver class's superclass chain) and the member
tables and frame table; the other side keeps its name, so a subclass in another package has both
methods and each call dispatches by Java's rule. RTA reaches, for an instantiated class, the
package-private implementations above its own that it does not override (`reach/pp-hidden`). A
family j2g cannot rename stays the error: one holding an interface's method or a jrt class's
(their Go names are fixed), or a declaration that overrides both sides (`p.T extends q.S extends
p.A`, T's method overriding A's package-private one and S's public one). A class between them that makes the method public
in its own package opens it: a subclass's in any package overrides both, one family, no pair and no error
(java-interp-private-1225; refused before). A world without a pair,
the shipped program's, names everything as before. **As built (2026-12-06, the Ghidra demo's G4: gson's
`JsonTreeReader.locationString`, private, over `JsonReader`'s package-private one)**: a private instance
method of a subclass in another package is a pair's other side too: it overrides nothing, and Java allows it
only over package-private methods it cannot see, whose dispatch name its own Go method (a leaf's method, a
non-leaf's `Impl_`) would take; so the package-private family is renamed, the private method keeps its name
(`vbase` finds it first in the receiver's chain, as method resolution does). The check's error names why a
pair stays one (`m/pp-families`' `:refused`: an interface's method, a jrt class's, or a declaration
overriding both sides). A family's first refusal is its reason, kept when a later pair of the same family renames
it (review-1206: the refused pair's sides then share the new name, and the check named no reason, "no family renamed
apart").

**Locals, parameters, labels.** Local and parameter names are kept, munged as Clojure's
`munge` does for the characters Go does not allow (hand-written Java forms use Clojure names:
`i-1` becomes `i_1`; `$` becomes `_` everywhere), and with `_` appended when they equal a Go
keyword, a predeclared identifier j2g's output uses (`len`, `cap`, `append`, `copy`, `make`,
`new`, `panic`, `recover`, `any`, the Go type names) or an import name (`jrt`): `len_`. The
same munging applies to field and method names, which the Java forms take verbatim from the
JVM's rules (a JVM name may contain `-`). Labels are keywords (`:L1`, `:L2`, numbered per
function) and exist only where a jump targets them (gc rejects unused labels).

**Collisions.** These rules are injective except in three cases: a Java name containing `_`
followed by what reads as codes (`get_O()` against `get(Object)`), two parameter classes of one
overload with the same Go name from different packages, and a class whose name contains `_`
colliding with a nested class (`A_B` against `A$B`). j2g checks every Go package and every
struct and interface for duplicate names and fails with both sources named. A **rename table**
in j2g (data, `arbace.j2g.names/renames`) resolves a reported collision by giving one class or
member another name. It holds these entries: `jdk/internal/util/ByteArray` → `Jdk_ByteArray`,
since jrt's `ByteArray` is `byte[]` (§5.9) (amendment C6, accepted 2026-10-09);
`java/sql/Date` → `Sql_Date`, since jrt's `java.util.Date` is `Date`, and
`java/util/stream/Tripwire` → `Stream_Tripwire`, since `java.util.Tripwire` is `Tripwire`
(amendment S1, accepted 2026-10-09); `sun/net/www/URLConnection` → `Www_URLConnection`
(`java.net.URLConnection`'s subclass), the URL handlers, all named `Handler`, →
`File_Handler`, `Http_Handler`, `Https_Handler`, `Jar_Handler`, and `java/net/Proxy` →
`Net_Proxy`, since jrt's `Proxy` is `java.lang.reflect`'s (amendment FS4, accepted
2026-10-10; `Socket(Proxy)` names it too, JRT-NOTES.md "Sockets (go-net)"); `sun/text/Normalizer` → `Sun_Normalizer`, since `java.text.Normalizer` is
`Normalizer` (amendment RD5, accepted 2026-10-10); `sun/util/calendar/Era` → `Calendar_Era`,
since `java.time.chrono.Era` is `Era` (amendment TM7, accepted 2026-10-10);
`sun/security/provider/SecureRandom` → `Sun_SecureRandom`, since `java.security.SecureRandom` is
`SecureRandom` (amendment SC2, accepted 2026-10-10); `sun/net/www/protocol/jar/JarURLConnection` →
`Jar_JarURLConnection`, since `java.net.JarURLConnection` is `JarURLConnection` (JC6b,
doc/classes/JAVA-CONFORMANCE-SURVEY.md, "As built: JC6b": the `jar:` URL's connection in the world). Since F12 (doc/classes/JAVA-DEFERRED-TRIAGE.md, "As built: F12 (write-ahead)"): `java/net/Authenticator` →
`Net_Authenticator` (SunJSSE's `Authenticator`, F3's, is `Authenticator`), `sun/net/www/protocol/ftp/Handler` →
`Ftp_Handler`, `sun/net/www/protocol/mailto/Handler` → `Mailto_Handler` (java.util.logging's `Handler`, F5's,
is `Handler`), `sun/net/ftp/impl/FtpClient` → `FtpImpl_FtpClient` (its abstract class `sun.net.ftp.FtpClient`
is `FtpClient`), `sun/net/www/protocol/http/HttpURLConnection` → `Http_HttpURLConnection`
(`java.net.HttpURLConnection` is `HttpURLConnection`). Since F19: `javax/naming/directory/Attributes` → `Naming_Attributes` (java.util.jar's), `javax/naming/Reference`
→ `Naming_Reference` (jrt's `java.lang.ref.Reference`). Since F13: `com/sun/management/ThreadMXBean` → `Sun_ThreadMXBean`,
`com/sun/management/OperatingSystemMXBean` → `Sun_OperatingSystemMXBean` (java.lang.management's are
`ThreadMXBean`, `OperatingSystemMXBean`).
Since the JCA (F1, doc/classes/JAVA-DEFERRED-TRIAGE.md, "As built: F1 (write-ahead)") the
providers' key classes named as the API's interfaces: `com/sun/crypto/provider/DHPrivateKey`,
`DHPublicKey`, `PBEKey`, `EncryptedPrivateKeyInfo` → `Jce_DHPrivateKey`, `Jce_DHPublicKey`,
`Jce_PBEKey`, `Jce_EncryptedPrivateKeyInfo` (javax.crypto's and javax.crypto.interfaces' are
`DHPrivateKey` ...), and `sun/security/provider/DSAKeyPairGenerator`, `DSAPrivateKey`,
`DSAPublicKey` → `Sun_DSAKeyPairGenerator`, `Sun_DSAPrivateKey`, `Sun_DSAPublicKey`
(java.security.interfaces' are `DSAKeyPairGenerator` ...).
Since F23 (doc/classes/JAVA-DEFERRED-TRIAGE.md, "As built: F23 (write-ahead)") SASL's: `com/sun/security/sasl/Provider` →
`Sasl_Provider` (`java.security.Provider` is `Provider`), `com/sun/security/sasl/digest/FactoryImpl` and
`com/sun/security/sasl/ntlm/FactoryImpl` → `Digest_FactoryImpl`, `Ntlm_FactoryImpl`.
The check runs after translation (`arbace.j2g.checks`) over every Go package's package-level
names and every type's method names, across j2g's generated files **and jrt's hand-written
ones** (the stand-in files excepted, since replaced stand-ins are removed, §4.3); a collision is
an error (j2g exits 1) listed in `report.edn` `:errors` (amendment W4, accepted 2026-10-09).

### 4.5 What a class becomes

| Java declaration | Go forms |
|---|---|
| class `C` | `go/type C (struct Super F_x ...)`, the methods of §5.4, its `C_I` interface if non-leaf, `C_New_*`, `C_class`, statics (§6) |
| interface `J` | `go/type J (interface ...)`, `J_` functions for default, private and static methods, statics |
| enum, record | a class, with the members the analyzer derives (§7.13) |
| annotation type | an interface with its marker only, and its `Class` (annotations are not kept, §12) |
| nested, inner, local, anonymous class | a class of its own, with the analyzer's outer and capture fields (§7.12) |
| `defmodule`, `defpackage` | nothing |

### 4.6 Go-build variants

JAVA-SURFACE.md's "rework" (about 300 lines of `RT`, `Compiler` and `Reflector`) and the cuts
need the Go build's `arbace.lang` to differ in places from the JVM's. The source stays one: the
differences are **variant files**, `arbace/lang/go/<Class>.ae` (and, for the translated JDK,
whose Java forms repr/java regenerates, `overlay/jdk/variants/<Class>.ae`, in the class's package:
amendment K1, accepted 2026-10-09), read by j2g only. (Since SA150, 2026-10-13/14, the
hand-written variants of `arbace/lang` are merged into their bases by
`test/c2j/merge_variants.ae`, and `arbace/lang/go/` holds only the generated `CompilerOps.ae` and
`CompilerAOTFn.ae`; the mechanism and the JDK's variants stay: STANDALONE-NOTES.md, "The
variants merged into their bases (SA150)".)

```clojure
(in-ns 'arbace.lang)
(j2g/variant RT
  (method ^:public ^:static classForName ^Class [^String name]     ; replaces RT.classForName(String)
    (Class/forName name))
  (j2g/cut ^:public ^:static loadClassForName ^Class [^String name]) ; removes a member: its head only
  (j2g/add (field ^:public ^:static ^:final ^String PLATFORM "go")))  ; adds a member
```

- The variants of the translated JDK include `BreakIteratorResourceBundle`'s `handleGetObject`,
  which reads the break iterators' rule data through `Class.getResourceAsStream` where the JDK
  reads them from its module (amendment TL6, accepted 2026-10-11).
- A member form in `j2g/variant` replaces the class's member of the same name and erased
  signature (a static initializer replaces the static initializer); `j2g/cut` removes one;
  `j2g/add` adds one. A variant naming no existing member is an error.
- **Indexed static initializers** (amendment C1, accepted 2026-10-09). A class with several
  `static-initializer` forms (`Compiler`) has them addressed by index, 0-based in source order:
  `(j2g/cut (static-initializer n))` removes the n-th, and a replacement is a
  `static-initializer` tagged `^{:j2g/nth n}`. Without the tag a static initializer replaces the
  only one (index 0). Fields are cut by their declaration, `(j2g/cut (field ...))`.
- **Nested classes** (amendment E1, accepted 2026-10-09). A variant names a nested class by its
  binary name, `(j2g/variant Compiler$ObjExpr ...)`, and replaces, cuts or adds its members as
  for a top-level class (`Compiler`'s back end lives in its nested classes).
- **Added classes and natives** (amendment P1, accepted 2026-10-09). `j2g/add` of a `defclass`
  adds a member class (`Compiler$EvalFn`; `RT$HostWriter` until amendment K2), translated
  like the rest. A variant
  may declare `^:native` methods: they are calls of the Go function `C_M..._native` (§9.1),
  which is how the Go build's `arbace.lang` reaches Go-only code (the host streams,
  `jrt.AdaptFn`, `Dyn`) without a jrt class with a Java API for it.
- **Erased packages** (amendment E2, accepted 2026-10-09; unused since 2026-10-12, when ASM and
  the back end left main: the mechanism stays). A variant file's top-level
  `(j2g/erase "p/")` erases the classes of a package outside the closed world (by internal-name
  prefix): an expression whose type is an erased class is `nil`, its operands not evaluated (the
  erased code must be pure where it is skipped: ASM's factories are); a store into a field or an
  array element of an erased type is dropped; members whose descriptors name an erased class
  do not exist in Go, as for any class outside the world (§4.1). An operation of a non-erased
  type on an erased value still throws (an operation-level stub). The Go build erases ASM so,
  instead of cutting `Compiler`'s about 150 `emit` methods and 120 ASM fields one by one, and
  the variant copies no line of `Compiler` (§10.1, EVAL-PLAN Q7). Since 2026-10-12 the base
  `Compiler.ae` has no back end (the emit methods, ASM's fields, `ARG_TYPES`' static
  initializer, `JVM_BYTECODE_VERSION` removed; `compile`, `writeClassFile`, `primInterface`,
  `buildArrayClassDescriptor`, `StaticInvokeExpr`'s direct linking taken from the variant into
  the base), and the variant no longer erases anything; the example below is the variant as it
  was.

```clojure
(in-ns 'arbace.lang)
(j2g/erase "arbace/asm/")                            ; every ASM value is nil in Go
(j2g/variant Compiler
  (j2g/cut (static-initializer 0))                   ; the first static initializer: ARG_TYPES
  ^{:j2g/nth 1}
  (static-initializer                                ; replaces the second
    (set! COMPILER_OPTIONS
          (.setDynamic (Var/intern (Namespace/findOrCreate (Symbol/intern "arbace.core"))
                                   (Symbol/intern "*compiler-options*") nil)))))
(j2g/variant Compiler$ObjExpr                         ; a nested class, by its binary name
  (method ^:synchronized getCompiledClass ^Class [this] nil))
(j2g/variant RT
  (j2g/add                                           ; a member class with natives (abridged;
                                                     ; P1's interim class, gone with K2)
    (defclass ^:static ^:final HostWriter
      :extends Writer
      (method ^:private ^:static ^:native hostFlush ^void [^int fd]))))
```
- **The JDK's variants** (amendment K1, accepted 2026-10-09) are the same forms, `in-ns` the
  class's package: `overlay/jdk/variants/CaseFolding.ae` replaces
  `jdk.internal.lang.CaseFolding`'s field `expanded_case_cps`, whose initializer collected a
  map's keys through a stream (`java.util.stream` was cut then; it is in the world since step
5's phase 2B, §4.1), with a loop in an added method.
  `ByteArray` and `ByteArrayLittleEndian` read and write byte by byte instead of through
  `VarHandle`s (`java.lang.invoke` is not in the Go build), and `UUID.randomUUID` drew its
  bytes from the host while `SecureRandom` was not in the world (amendment M7, accepted
  2026-10-09; the variant is gone since SC4, accepted 2026-10-10).
  Step 5's phase 2B added `Random` (its seed's offset by `Unsafe.objectFieldOffset(Class,
  String)`), `URI` and `ReferencePipeline`, `Collectors` (no `SharedSecrets`), `GathererOp` and
  `Gatherers` (`Stream.gather`'s evaluation and `mapConcurrent` throw), `Instant` (`toString`,
  `now`) and `UUID.nameUUIDFromBytes` (MD5 from the host, a native; gone with SC4): JRT-NOTES.md, "Phase 2B
  (step 5)". java.security's basics added `Provider`, `Provider$Service`, `Security`,
  `ProviderConfig`, `SunEntries`, `SunJCE`, `NativePRNG`, `SecretKeySpec` and the digests'
  `DigestBase`, `MD5`, `SHA`, `SHA2`, `SHA5`, `SHA3` (§4.1; amendments SC4, SC7). java.util's completion added `TreeMap` (its sorted build without the
  `ObjectInputStream` parameter, for the copy constructor, `clone`, `putAll` and
  `addAllForTreeSet`), `BitSet` (`valueOf(byte[])` and `toByteArray` by shifts, no
  `ByteBuffer`) and `RandomGenerator` (`isDeprecated` false: no annotations, §12) (amendment
  JB2, accepted 2026-10-10). A replacing member's parameter tags are written as repr/java writes the
  original's, generics included (`^{:tag (SortedMap K (? extends V))}`): the variant finds the
  member by them.
- Variants are Java forms like any other and are analyzed with the class. j2g reports the
  number of replaced, cut and added members per class, and the differential tests (§3.1) cover
  them as the rest.
- j2g also reports every remaining reference to a cut or unknown class (§4.1), so the list of
  what still needs a variant is always known.

## 5. Types and objects

### 5.1 The Go type of a Java type

| Java static type | Go type | zero value |
|---|---|---|
| `boolean`, `byte`, `short`, `char` | `bool`, `int8`, `int16`, `uint16` | `false`, `0` |
| `int`, `long`, `float`, `double` | `int32`, `int64`, `float32`, `float64` | `0` |
| `java.lang.Object`, and a type variable erasing to it | `any` | `nil` |
| `java.lang.String` | `*jrt.String` | `nil` |
| a leaf class `C` (§5.3), final ones included | `*C` | `nil` |
| any other class `C` | `C_I` (a Go interface) | `nil` |
| an interface `J` | `J` (a Go interface) | `nil` |
| `boolean[]` ... `double[]` | `*jrt.BooleanArray` ... `*jrt.DoubleArray` | `nil` |
| any array of references | `*jrt.RefArray` | `nil` |
| a type variable with a bound | the Go type of its erasure | |
| `void` | no result | |

A Java value has one Go representation whatever path it took, so that identity, `==` and
reflection see the same thing: an object is always a pointer to its class's struct, held in a
variable of the Go type of the static type. Generics are erased as the analyzer erases them:
j2g's output has no Go type parameters (jrt's helpers may).

### 5.2 Objects

- **A class is a struct.** Its first field embeds the superclass's struct (`jrt.Object` at the
  root), followed by its own instance fields in declaration order: `(struct APersistentVector
  ^int32 F_cnt ...)`. Superclass fields are reached through Go's promotion (`t.F_hash` for a
  field of `ASeq` in a subclass) or, when a subclass hides them, its `this$0` or `val$x` too, through the embedded struct
  (`(.-F_x (.-B t))`).
- **The header** is `jrt.Object`, one 64-bit word holding the identity hash and the lock state
  (§5.8, §8.1). It also makes every object non-empty: Go may give distinct zero-size variables
  the same address, Java's `new Object()` must be distinct.
- **Allocation** is `C_New_...`: it runs `C_Init()` (§6.2), allocates the struct (`(addr (lit
  C))`, all fields at Java's default values, which are Go's zero values) and calls the constructor
  body `Ctor_...` with the new object. A constructor body begins with the superclass constructor
  call the analyzer gives (`(super. ...)` or `(this. ...)`, with the outer instance and the
  captures of §7.12), then the field initializers and instance initializers the analyzer folded
  in, then the body; `Object`'s constructor is empty and not called.
- **The constructor body of a non-leaf class** (§5.3) takes the whole object after the struct,
  as `Impl_` methods do (§5.4): `Ctor...(t *C, this C_I, args...)`, so that `this` passed on
  or called virtually in a constructor is the object being constructed; a subclass's `super`
  call is `(.Ctor (.-B t) this ...)` (§15.3: `(.Ctor (.-APersistentVector t) t)`, where the leaf
  `PersistentVector`'s `t` is the whole object). A leaf class's constructor bodies take no
  `this` (amendment J2, accepted 2026-10-08).
- An abstract class has no `C_New_*`. An interface has no struct.

### 5.3 Leaf classes and class interfaces

A class value must be usable as any of its superclasses, and Go has no subtyping of structs. So
a class `C` with subclasses in the closed world gets a Go interface `C_I`, and values whose
static type is `C` have that Go type. It lists:

- `Self_C() *C`, the accessor of the `C` part of the object (promoted from `C`'s struct into
  every subclass, it returns the embedded `C`), which is also `C`'s marker;
- every virtual method of `C` (its own and inherited, abstract or not: the instance methods
  that are not private, static or constructors), by their mangled names;
- the superclass's interface, embedded (`jrt.Object_I` at the root), and the interfaces `C`
  implements. A superclass of jrt's hand-written with no `S_I` (a leaf of jrt's, its values `*S`:
  `java.util.concurrent.locks.ReentrantLock`, which Guava's `MapMakerInternalMap.Segment` extends and
  subclasses, 2026-12-01) gives its virtual methods instead, those its Go struct has (promoted from the
  embedded `S`) and no interface of `C` declares, then its own superclass's interface
  (`arbace.j2g.decls/super-iface-elems`). A value of `C` converted to `S` itself is not `*S` (jrt.As
  fails at run time): such a conversion stays unsupported, as for a leaf subclass of `S`.

A **leaf class** (no subclass in the closed world) needs no such interface: its values are
`*C`, its virtual methods are Go methods on `*C`, and calls on them are direct and inlinable.
Every final class is a leaf, and no abstract class is (it gets its interface even without
subclasses, so that code using its type compiles). Most of `arbace.lang` is: 326 of its 352
classes (the other 422 of the 774 class files of stage 2's `arbace/lang` are interfaces;
measured by reflection over `target/stage2`), among them `PersistentVector` and its `Node`,
`Keyword`, `Symbol`, `Cons`, `PersistentHashMap`'s nodes. The 26 others are `AFn`,
`AFunction`, `RestFn`, `Obj`, `ASeq`, the abstract collections and references
(`APersistentVector`, `ARef` ...), `PersistentTreeMap`'s nodes and the bases of `Compiler`'s
expressions. This is class hierarchy analysis over the closed world (principle 4): it is sound
because nothing can subclass a class at run time in B1a (deftype and reify implement
interfaces only, §5.12; `gen-class` is cut, D6) but a proxy of a class of a fixed list, or an
interpreted class of Java forms extending one of `class-supers` (amendment CF4, §5.12), which
j2g provides for ahead of time with a Go type per class (§5.12, amendment X1, accepted
2026-10-09): a translated, non-final class the list names is not a leaf, since its `DynSub_C`
is a subclass in the program (amendment Z1, accepted 2026-10-10: leafness counts the proxy types
j2g adds to the closed world; hand-written classes keep jrt's leafness), and a proxy of a leaf
class throws. A class made non-leaf by a later change changes the Go type of its uses, which
j2g recomputes as a whole.

A hand-written class whose Java superclass is translated embeds that superclass's struct once
it exists. Until then it embeds `jrt.Object` and has the superclass's methods itself:
`AtomicInteger` and `AtomicLong` extend `Number`, so they embed `Object` with `Number`'s methods
until the translated `Number` joins the build, and then embed `Number` (non-leaf, so they
become `Number_I` values where the static type is `Number`) (amendment T12, accepted
2026-10-08). **Done** (amendment S3, accepted 2026-10-09): they embed `Number` and define its
methods themselves (`atomic.ae`; `(pos? (AtomicInteger. 1))` casts to `Number`).

**Leaves j2g's support code needs** (JCS42 (b), doc/classes/JAVA-CONFORMANCE-SURVEY.md, "As
built: JC2b"): j2g's own support functions took a few translated JDK classes' values as `*C`
(`Throwable.printStackTrace(PrintStream|PrintWriter)`'s, which called `NN` on the stream), and a
class of the world extending one of them was refused. **Since JC6** (JCS73 (a), JCS74 (a), "As
built: JC6") none: the support functions are typed by the class's Go type (`m/go-type`: its
interface when the world extends it) with a nil check in place of `NN`, as `System.out`'s
variables are, and the reflection entry of `Runtime.exec(String[], String[], File)` converts its
`File` by `File_Cast`; a subclass of `PrintStream`, `PrintWriter` or `File` is translated.

A hand-written class is non-leaf where the world extends it, as the manifest's generator
declares (`test/jrt/manifest.ae`). Since amendment S3 (accepted 2026-10-09) these include
`java.util.Date` (the translated `java.sql.Timestamp` extends it) and `ForkJoinTask` (the
translated `RecursiveTask` and `CountedCompleter` extend it).

### 5.4 Virtual dispatch

Java dispatches a call `x.m(...)` on the dynamic class of `x`; inside the selected method `this`
is the whole object, so a self-call is virtual too and `this` keeps its identity. Go embedding
promotes the embedded struct's methods with the *embedded struct* as receiver, which loses
both. So j2g writes, for a non-leaf class `C` and its subclasses:

- **The implementation** of each method `m` that `C` declares with a body is a Go method on
  `*C` named `Impl_m...`, taking the receiver twice: `t *C` (the struct, for field access) and
  `this C_I` (the whole object, for self-calls, identity and passing `this` on). It is promoted
  into subclasses, which is what makes `super` calls simple.
- **The dispatch method** `m...` is a Go method on `*D` for every concrete (not abstract) class
  `D` and every virtual method of `D`: on the declaring class it calls `t.Impl_m...(t, ...)`; on
  a subclass that does not override `m` it is a **forwarder** to the inherited implementation,
  the same call, which Go's promotion resolves to the nearest declaring ancestor's `Impl_m...`.
  Go's interface call on `C_I` (or on any interface listing `m`) then reaches the most derived
  implementation with the whole object as `this`: Java's dispatch. Only methods whose
  implementation is promotable (jrt's `Object.hashCode` and `equals`, and `Enum`'s `name`,
  `ordinal`, `hashCode` and `equals`: §5.8, §7.13, §9.1) get no forwarder.
- **Hand-written non-leaf classes** (`Throwable`, `Enum`, `Record`, `Thread`, `ThreadLocal`;
  `Date` and `ForkJoinTask` since amendment S3, §5.3)
  follow the same rules: their `Impl_` methods and constructor bodies take `this C_I` after the
  receiver (§5.2), their dispatch methods exist on the concrete class, and stand-ins (§4.3) and
  j2g's subclasses write forwarders to them.
- **Hand-written leaf classes and translated default methods** (amendment S4, accepted
  2026-10-09). A hand-written leaf class implementing a translated interface lacks the
  interface's default methods it does not define, which jrt's own build cannot name; j2g writes
  them into jrt's package as forwarders to the default method (`arbace.j2g.out/
  jrt-default-forwarders`: `CharSequence`'s `chars` and `codePoints` on `String`,
  `StringBuilder` and `StringBuffer`).
- A **leaf** class's own methods need no split: the dispatch method holds the body, `this` is
  `t`. It still has forwarders for inherited methods.
- **Abstract** classes have implementations but no dispatch methods (their struct does not
  implement their own interface, and no instance exists); abstract methods have no Go method
  at all until a concrete subclass's (the analyzer guarantees one, as javac does).
- **Final** methods dispatch like the others (forwarders included); being final changes only
  what the analyzer allows.
- **Private** instance methods are not virtual: `Impl_m...` (or, in a leaf, the method on `*C`)
  called through the declaring struct, `(.Impl_m t this args)`, never through an interface.
- **Static** methods are package functions `C_m...` (§4.4).
- **`super` calls** `(.m super args)` call the superclass's implementation on the embedded
  struct: `(.Impl_m (.-B t) this args)`, where `B` is the direct superclass (promotion finds the
  nearest declaring ancestor). `Outer/super` calls (§7.12) go through the outer instance the
  same way.
- **Bridge methods** (derived by the analyzer: covariant returns, generic overrides) are
  dispatch methods that call the bridged method and convert its result (§5.6). javac's bridge of a
  class nested in its own superclass calls the superclass's method by `invokespecial` (the enclosing
  class's bridge is not there yet when the nested class is translated), even when that method is
  abstract (Guava's `ImmutableSet.CachingAsList`'s `Iterator iterator()` over `ImmutableSet`'s abstract
  `UnmodifiableIterator iterator()`): a translated class's abstract method has no `Impl_`, so the
  bridge throws HotSpot's `AbstractMethodError` of such an `invokespecial`
  (`'R C.m(P, ...)'`, `LinkResolver::runtime_resolve_special_method`), as the JVM would if it were
  reached (2026-12-01).

Forwarders are the price of keeping Java's dispatch on Go's interfaces; they are small and gc
inlines most of them. §13.6 measures the code size.

**A default method declared again** (clj-jvm-match-1224; JVMS 5.4.6). What an object answers to an interface's method that no class of its chain declares (a class's own
declaration counts first, abstract or not) is chosen among its maximally specific superinterfaces that declare it, with a body or without: the one with a body;
AbstractMethodError when none has one (`interface B extends A { void m(); }` over A's default; HotSpot's text `Method C.m()V is abstract`); IncompatibleClassChangeError when
several have (`Conflicting default methods: A.m A2.m`, every declarer in HotSpot's order). `m/impl-of` answers `:abstract` or `:conflict` and the class gets a method that
throws. An object of a class made at run time asks jrt's `SelectDefault` (go/arbace/jrt/dyn.ae) where the interfaces of the world contest the method, and only there (`dyn/selection`):
the text of every other method is as it was. The records are the JVM's own (test/j2g/fixtures/FxSelect.ae; jrt's TestSelectDefault). A run-time subclass of a class of the world that only inherits the
default asks the same way (world-default-1224: `AbstractMap` inherits `Map`'s `computeIfAbsent`, and a class that extends it and implements `ConcurrentMap` runs
`ConcurrentMap`'s): `DynSub_C`'s method asks the object's interfaces where no class of C's chain declares the method and an interface that C lacks does
(`dyn/subclass-says?`), every other method is C's as it was; `super.m()` from such a class names the interface (`arbace.classes.interp/super-owner`,
`BytecodeCode/superOwner`). Of defaults that lie on one line, only the interfaces that declare one are asked: `SequencedMap`, which inherits `Map`'s, had stood
before `ConcurrentMap`'s. Not covered: an interface made at run time that declares a default of the world's again.
A super call has no such method to meet, and a lambda of an intersection chose among the interfaces itself: until java-throwable-1225 both ran the
first default without a word. `code/super-fault` gives `super.m()`, `I.super.m()` and `Outer.super.m()` the same errors with HotSpot's texts, thrown
by `J2g_Throw` once the arguments are evaluated; `out/adapter-forms` weighs all the declarers of the interfaces. `Outer.super.m()` of a default the
outer class's superclass only inherits is that interface's function (`access/super-default`; it was refused, "an outer class's super call of
Object.m"). A jrt class's method that is j2g's support function (Throwable's `printStackTrace(PrintStream)`) comes before an interface's default
too: `m/impl-of`'s `:support`, and before a declaration without a body, which answered AbstractMethodError. The fixture test/j2g/unit/apart, java 26's answers.

### 5.5 Interfaces

- A Java interface `J` is a Go interface listing `Is_J()` (its **marker**), its abstract and
  default methods by mangled names, and, embedded, its superinterfaces and `jrt.Object_I`
  (Java lets any interface-typed value call `Object`'s methods).
- A class implementing `J` (directly or through a superinterface) has `Is_J` on its struct (an
  empty method, promoted to subclasses). Without markers Go would let any struct with the same
  method names satisfy `J`; with them, `x.(J)` succeeds exactly for Java's implementors.
- **Default methods** are package functions `J_m...(this J, ...)`; a class that inherits a
  default without overriding it has a forwarder to it (the maximally specific default, as the
  analyzer selects it, JVMS 5.4.3.3). `(.m J/super args)` in a class calls `J_m...` directly.
- **Static and private** interface methods are package functions, the private ones with the
  receiver first.
- **Constants** of interfaces are static fields of the interface (§6.1).

### 5.6 `null`

- `null` is Go's `nil` in every Go type of §5.1.
- **The typed-nil rule.** A Go interface holding a nil pointer is not `nil`. So whenever a value
  of a pointer Go type (a leaf class, `String`, an array) is converted to an interface Go type
  (`any`, `C_I`, `J`) and may be `nil`, j2g converts it **nil-preservingly**: to `any` with the
  generated method `Ref` (`(.Ref p)`, which every concrete struct has, §2), to another interface
  with a function `Up_T_I(p) I` that j2g generates in the using package for each pair it needs.
  The conversion is plain (implicit in Go) when the value cannot be `nil`: `this`, a `new`, a
  string literal, a value just dereferenced or checked. This happens in every assignment
  context: arguments, returns, field and array stores, bindings, operands of `identical?`.
- **NullPointerException** comes from Go's own checks where Go makes them at Java's point
  (§7.9.5): a method call on a nil interface, a field access or array access through a nil
  pointer. A method call on a nil *pointer* is not checked by Go (the method runs with a nil
  receiver), so j2g checks the receiver of a call with a pointer receiver with `(jrt/NN p)`
  (an inlinable generic function that throws `NullPointerException` on `nil` and returns `p`),
  after the arguments are evaluated (JLS 15.12.4.4: arguments with side effects go to
  temporaries first), unless it is known not to be `nil`; gc removes the checks it can prove
  redundant.

### 5.7 `instanceof`, casts, conversions between reference types

- **Up-casts** (to a supertype) are Go conversions, nil-preserving where §5.6 says.
- **`instance?`** of a class or interface `T`: `(T_InstanceOf x)`, a generated function that is
  a Go type assertion `x.(G)` to `T`'s Go type `G` (a pointer for a leaf class, else the
  interface), with the dynamic-object check of §5.12 for interfaces dynamic objects can
  implement. `nil` gives `false`.
- **`cast`** (checkcast): `(T_Cast x)` returns `nil` for `nil`, the value converted to `G` if
  it is an instance, and otherwise throws `ClassCastException` with the JVM's message
  (`class X cannot be cast to class Y`). When the static type already guarantees the result
  (the analyzer marks casts of `null` and up-casts, classes/SPEC.md §5.5), the cast is a plain
  conversion.
- Assertions are always comma-ok forms inside these functions: a failing `x.(T)` panics in Go
  with a `*runtime.TypeAssertionError`, and on a nil interface, where Java's checkcast succeeds.
- `instance?` and `cast` of array types are jrt's type switch on the array's Go type (§5.9),
  comparing a reference array's component class.
- **The dynamic flag** (amendment O4, accepted 2026-10-10): bit 31 of the header's low word
  marks the objects of classes made at run time (set by `MarkDynamic` when j2g's `Dyn` and
  `DynSub_C` objects are made, before they are published; the identity hash keeps 31 bits,
  §5.8); the nominal check of an interface's `instance?` and `cast` asserts `jrt.Dynamic` only
  for flagged objects (`jrt.IsDynamic`, inlined: a load of the header through the interface's
  data word, every Java object being a pointer to a struct whose first field is the header).
- `instance?` of a cut class (§4.1, a class outside the world registered by name) is `false`,
  its operand still evaluated (`jrt.J2g_Discard`); `instance?` of a reflected marker interface
  is the ordinary assertion to its marker (amendment C4, accepted 2026-10-09).
- gc's per-site caches make an assertion to an interface about 1-2 ns when the receiver's type
  is predictable (§13.1).

### 5.8 The `java.lang.Object` protocol

`jrt.Object_I` is the interface every Java object implements: `Self_Object`, `GetClass__Class`,
`HashCode__I`, `Equals_O__Z`, `ToString__String`, `Clone__O`. jrt's `Object` struct implements
the ones that need no dynamic `this`, promoted into every class: `Self_Object`, `HashCode__I`
(the identity hash) and `Equals_O__Z` (identity, comparing headers). Each concrete class
gets, unless it overrides them: `GetClass__Class` (returns `C_class`), `ToString__String`
(`getClass().getName() + "@" + Integer.toHexString(hashCode())`, through `jrt.Object_toString`,
which calls the dynamic `hashCode`), `Clone__O` (a shallow copy of the struct with a fresh
header if `C` implements `Cloneable`, else `CloneNotSupportedException`), and `Ref`.

- On a value whose Go type is `any`, `Object`'s methods are calls of jrt helpers that assert
  `jrt.Object_I` (`(jrt/Equals x y)`, `(jrt/HashCode x)`, `(jrt/ToString x)`,
  `(jrt/GetClass x)`), throwing `NullPointerException` on `nil`. On any other Go type they are
  direct calls.
- **Identity** (`identical?`, `==` on references) is Go's `==` on the two values converted to a
  common Go type (`any` when they differ), nil-preservingly (§5.6). Every Java object is a
  pointer, so the comparison never panics.
- **The identity hash** is assigned on first use and stored in the header; it is never the
  address (gc may keep an object that does not escape on the stack, and stacks move).
  (Correction, 2026-10-08, to follow jrt: the hash comes from one global atomic sequence
  mixed by a 32-bit finalizer, 31 bits and never 0, not from a per-thread xorshift sequence
  as HotSpot's; V3 permits it, the values differing from the JVM's anyway.)
  The header's low word holds the hash in bits 0-30 and the dynamic flag in bit 31 (§5.7,
  amendment O4, accepted 2026-10-10); its high word is the lock word (§8.1).
  **A class's identity hash** (amendment U2, accepted 2026-10-09) is its name's
  `String.hashCode`, 31 bits and never 0, set when the `Class` is made (`jrt.presetClassHash`:
  `Define`, `DefineDynamic`, the primitive and array classes), so that classes hash alike in
  every run of the program: the image of prepared namespaces (§10.3) keeps the layout of its
  hashed collections keyed by classes, and orders over such collections are the same in every
  run.
- `wait`, `notify`, `notifyAll` are jrt functions on the header (§8.1); `finalize` is not used
  (V8).
- **`new Object()`** (lock objects, sentinels) is `(jrt/Object_New)`, of Go type `any`: a
  pointer to an unexported struct of jrt's whose class is `jrt.Object_class`. **A clone's
  header** is reset with the header's method `ClearHeader`: `Clone__O` copies the struct, then
  calls `(.ClearHeader c)` on the copy (promoted from the header), so that it has neither the
  identity hash nor the lock of the original. The header is a plain `uint64` read and written
  with `sync/atomic`'s functions, not an `atomic.Uint64`, so that copying a struct passes
  `go vet`'s copylocks check (amendment J8, accepted 2026-10-08).

### 5.9 Arrays

- **Primitive arrays** are `*jrt.IntArray` and its kin: a struct with the header and `A []int32`
  (`[]bool`, `[]int8`, `[]int16`, `[]uint16`, `[]int64`, `[]float32`, `[]float64`).
- **Reference arrays** of every element type are one Go type, `*jrt.RefArray` (header, `Comp
  *jrt.Class` the component class, `A []any`), because Java's arrays are covariant (`String[]`
  is an `Object[]`) and Go's slices are not. Multi-dimensional arrays are reference arrays of
  arrays.
- **One allocation** (amendment O2, accepted 2026-10-10): a reference array of up to 32 slots is
  one Go object, the `RefArray` followed by its slots (`unsafe.Slice` over a trailing `[N]any`,
  N rounded up to Go's size classes); longer arrays are a header and a slice. The Go type and
  the slice `A` stay, so j2g's output does not change.
- `(new T/n d)` is `jrt.NewIntArray(d)` or `jrt.NewRefArray(T_class, d)` (`NegativeArraySize
  Exception` for `d < 0`); several dimensions `jrt.NewMultiArray(cls, dims...)`, whose `cls` is
  the array class itself (`int[][]`'s, `(.ArrayClass (.ArrayClass jrt/Prim_int))`) and which
  checks every size before allocating and returns a `*jrt.RefArray` (amendment J3, accepted
  2026-10-08); an initializer
  `(new T/1 [a b])` a composite literal of the slice wrapped by `jrt.IntArrayOf` or
  `jrt.RefArrayOf`. **Constant initializers as data** (amendment TL1, accepted 2026-10-11): a
  reference array initializer whose elements are, to any depth, string literals, `null`, nested
  such initializers and immutable locals, with at least 4 strings, is one call
  `jrt.ConstRefArray(enc, classes, holes...)`: the tree encoded in a Go string (an array
  `[`class-index`,`count`,`, a string `s`byte-length`:`UTF-8 bytes, `n` for null, `h`index`,`
  for a local), its component classes and the locals in order; decoded when evaluated, its
  strings interned as literals are (the literals' objects). The JDK's generated locale bundles
  are such initializers (JRT-NOTES.md, "Text and locales").
- `(aget a i)` is `(aget (.-A a) i)`, `(alength a)` is `(len (.-A a))`; Go's bounds check panics
  at Java's point and becomes `ArrayIndexOutOfBoundsException` (§7.9.5). A read from a
  reference array whose static element type is not `Object` converts the element to the
  element's Go type with an unchecked comma-ok assertion (the array store check guarantees it).
- **`aset`** into a reference array is `(.Store a i v)`, which checks the store against `Comp`
  (`ArrayStoreException`) unless the static element type is final or a leaf class, or `Object`
  with a statically `Object[]`-created array, where it cannot fail; then it is a plain slice
  store.
- `clone` of an array copies the slice: `(.Copy a)`, a clone at the array's own Go type;
  `System.arraycopy` is jrt's `Arraycopy` (which `System_Arraycopy_O_I_O_I_I__V` calls), with
  HotSpot's order of checks and messages and overlapping copies; `jrt.IndexOutOfBounds(i, n)`
  throws the bounds exception with Java's message; `java.lang.reflect.Array.newInstance(Class,
  int)` is `jrt.Array_NewInstance_Class_I__O` (amendment J3, accepted 2026-10-08).
- `getClass` of an array is the array class for its component (jrt creates array classes on
  demand, with Java's names `[I`, `[Ljava.lang.String;`).
- **Checked casts and `instance?` of array types** (JFS65 (b), 2026-10-24;
  doc/classes/JAVA-FRONTEND-SURVEY.md, "As built: JFS65 (b)"): checkcast `int[]` is
  `(jrt/IntArray_Cast x)`, Go's comma-ok assertion to `*jrt.IntArray` (`nil` for `nil`), and its
  kin for the eight primitive arrays; checkcast `Object[]` is `(jrt/ObjectArray_Cast x)`, the
  assertion to `*jrt.RefArray` alone (every reference array is an `Object[]`, an `int[][]` too);
  checkcast `T[]` of another reference type `T` is `(jrt/RefArray_Cast x T_class)` (`int[][]`:
  `(.ArrayClass jrt/Prim_int)`), the assertion and then `Comp == T_class`, else, out of line,
  `Class.isInstance` of `T[]`'s class, which decides covariance (a `String[]` cast to
  `CharSequence[]`, a `FxSub[]` to `FxBase[]`). A failure throws `jrt.ClassCast`'s
  `ClassCastException` with HotSpot's message; `instance?` is `IntArray_InstanceOf`,
  `ObjectArray_InstanceOf` and `RefArray_InstanceOf` alike. The fast paths are within gc's
  inlining budget (cost 80 at most of 80; the failures and `Class.isInstance` out of line). Before, every
  such cast was the generic `J2g_CastArray[T](x, cls)`: the array class made at the call site,
  then `Class.isInstance` (`GetClass` through `Object_I`, `isAssignableFrom`) and the assertion,
  17% of the native Java parser's time compiled (JN8.5).

### 5.10 Generics

Erased, as the analyzer erases them: a type variable is its bound's Go type, a parameterized
type its class's. The analyzer has already written the erasure casts javac's `TransTypes`
inserts (classes/SPEC.md §5.5), which are `C_Cast` calls here. `Signature` attributes have no
counterpart; generic reflection is cut (JAVA-SURFACE.md): its methods that jrt keeps return
plain `Class` objects (§12, amendment R16; R16's reversal for declaration annotations, F14's
first slice, leaves this as it is: the `Signature` strings, which the analysis has as `:sig`,
are F14's generic-signatures slice).

### 5.11 Class objects and member tables

Reflection is hand-written in jrt over tables j2g generates (decision 1 of JAVA-SURFACE.md):
`Compiler` and `Reflector` are translated unchanged and call `Class.getMethods` and the rest,
which read these tables.

**Per class**, the generated file `j2g_classes.go` of its package declares `C_class`, a
`*jrt.Class`, and registers it at Go package initialization (data only, no Java code runs)
with a `jrt.ClassInfo`, in two steps (amendment J1, accepted 2026-10-08):

- `C_class`'s variable initializer, a `jrt.Define` call, gives the hierarchy only: `Name`,
  `Modifiers`, `Kind`, `Super`, `Interfaces`, `Declaring`, `Simple`, `Go`.
- An `init` function sets the function and table fields (`IsInstance`, `Init`, `Enum`,
  `FromFn`, `Fields`, `Methods`, `Ctors`, and `Sealed`, `Permits` for a sealed class) through `(.Info C_class)`, which returns the class's
  `*jrt.ClassInfo`.

Go rejects the initialization cycles that Java's mutually referring classes make (class A's
member table names class B, B's names A), and a function literal's body counts as a reference;
an `init` function's references do not. So nothing given to `Define` may refer to a `C_class`
of the program: `C_InstanceOf`, if it were given there, must not refer to `C_class`. jrt does
the same for its own classes and its stand-ins (§4.3).

**A compiled package's code and literals** (quick-start-0101, 2026-12-31). What a compiled namespace's package (`aot_...`) has
most of is not defined at Go's initialization but at the package's first use: the program has 258 of these packages, with 45,060 code
classes and 71,619 literals, and a start that loads eleven namespaces defined them all (77 of 256 ms). `j2g_code.go` holds them as
static data, `J2gPackage`, a `jrt.CodePackage`: `Code`, the table of SA159's code classes; `Lits`, each literal's variable and text (the
variables in `j2g_strings.go` have no value; a literal with a lone surrogate keeps its own); `Deps`, the `J2gPackage` of each
compiled package its Go files import; `Tops`, the names of its classes up to the first `$`. Its `init` announces it
(`jrt.RegisterCode`). The other classes of the package are defined at Go's initialization as before.

- **When**: a lookup by name (`ForName`, `DefineDynamic`, a class's member classes and nest members) of a class whose top-level
  name is among a package's `Tops` defines that package first, once, its `Deps` before it.
- **Why no code runs before that**: code of a package is reached through one of its classes, which the lookup by name gives
  (`Compiler$AOT` finds a namespace's `__init` class so), or by a Go call from a package that imports it, whose `Deps` name it. `jrt`,
  `arbace/lang`, a program's own packages and `main` call none (Go has no such import; `main`'s are blank, and an `--entry` in a compiled
  package is refused).
- **What a program sees** is the same: the names, the class count, the packages (`Package.getPackages`), a class made at run time
  over a compiled one's name.
- **The exception**: a package whose other class names a code class (the declaring class of a `reify` in a fn: 8 packages) keeps
  `DefineCode` and `LinkCode` at Go's initialization, since `Define` takes the class's value; its literals wait all the same.
- **What Go's initialization itself reads** can't be one of these literals: a constant `static final String` of such a package interns
  its own text (`var C_NAME = jrt.Intern("text")`), and `file-text` refuses a package-level variable or an `init` that names a `Lit_`.
- **A definition that panics** (two classes of a name) does so again, with the same value, for each later lookup (`sync.OnceFunc`).

| field | content | used by |
|---|---|---|
| `Name` | the binary name, `"arbace.lang.PersistentVector$Node"` | `getName`, `forName`, printing |
| `Modifiers` | `java.lang.reflect.Modifier` bits (from `InnerClasses` flags for nested classes, as `Class.getModifiers`) | `Modifier.isPublic` etc. |
| `Kind` | class, interface, enum, record, annotation | `isInterface`, `isEnum` ... |
| `Super`, `Interfaces` | the direct supertypes | `getSuperclass`, `getInterfaces`, `supers`, `isAssignableFrom` |
| `Declaring`, `Simple` | the enclosing class for member classes; the simple name | `getDeclaringClass`, `getSimpleName` |
| `Go` | the qualified name of the class's Go type (amendment J1) | stack traces (§7.9.6), class initialization's messages |
| `Fields` | per field (`jrt.FieldInfo`): name, type class, modifiers, `Get func(obj any) any`, `Set func(obj, v any)` | `getFields`, `getField`, `Field.get/set` |
| `Methods` | per method (`jrt.MethodInfo`): name, parameter classes, return class, modifiers (varargs, bridge, synthetic among them), `Invoke func(this any, args []any) any` | `getMethods`, `Method.invoke` |
| `Ctors` | per constructor (`jrt.CtorInfo`): parameter classes, modifiers, `New func(args []any) any` | `getConstructors`, `newInstance` |
| `IsInstance` | `C_InstanceOf` | `isInstance`, `cast`, `instance?` |
| `Init` | `C_Init` | `Class.forName(name, true, ...)`, static field access and `newInstance` through reflection; `Class.forName(name, false, loader)` and `ClassLoader.loadClass` find the class without it, its initializer then running at the first active use (A18 of the Ghidra case study's G2 plan, checked: `bin/j2g-unit`'s `forname:`, the run `test/programs/reflect-meta`'s `rm.Lazy`); a program's class is never one initialized at start (§6.2, `arbace.j2g.start`: the runtime's alone) |
| `Enum` | the constants in order | `getEnumConstants`, `Enum.valueOf` |
| `FromFn` | for a functional interface: wraps an `IFn` into its adapter (§7.11); set on every interface `Compiler.FISupport` may adapt, the `@FunctionalInterface` ones (amendment R13), by `arbace/lang`'s `j2g_fromfn.go` (§7.11, amendment E5) | `jrt.AdaptFn`, `Reflector`'s functional interface adaptation, `isAnnotationPresent(FunctionalInterface)` |
| `Sealed`, `Permits` | a sealed class (its forms' `^:sealed`, or an enum with a constant's class body, JLS 8.9) and its permitted subclasses of the world: a permits clause's in order, else its direct subtypes in definition order (`arbace.j2g.out/permits`; JBS54 (a), doc/go/JAVA-BASE-SURVEY.md, "As built: JB5"); the interpreter's classes give `PermitNames`, by binary name | `isSealed`, `getPermittedSubclasses` |

The tables' entry types (jrt's `class.ae`):

```clojure
(go/type MethodInfo (struct ^string Name ^{:tag (slice (* Class))} Params ^{:tag (* Class)} Return
                            ^int32 Modifiers ^{:tag (func [any (slice any)] [any])} Invoke))
(go/type CtorInfo (struct ^{:tag (slice (* Class))} Params ^int32 Modifiers
                          ^{:tag (func [(slice any)] [any])} New))
(go/type FieldInfo (struct ^string Name ^{:tag (* Class)} Type ^int32 Modifiers
                           ^{:tag (func [any] [any])} Get ^{:tag (func [any any])} Set))
```

**The entries** (amendment R12, accepted 2026-10-08):

- `Name`: the Java name (`"charAt"`; constructors have none).
- `Params`, `Return`, `Type`: `Class` objects, as expressions valid in the `init` function:
  `jrt/Prim_int` ... `jrt/Prim_void`, `C_class`, `(.ArrayClass X)` for arrays. `Params` is nil
  for no parameters.
- `Modifiers`: the JVM's access flags as `getModifiers` reports them: for methods `ACC_BRIDGE`
  (0x40), `ACC_VARARGS` (0x80) and `ACC_SYNTHETIC` (0x1000) included, which `isBridge`,
  `isVarArgs` and `isSynthetic` read, and `native` as the class file has it; for fields
  `ACC_ENUM` and `ACC_SYNTHETIC` too. `toString` masks them as the JDK does.
- `Invoke` is never nil (jrt throws `AbstractMethodError` for a nil one); `Set` is nil for a
  final field (`Field.set` throws `IllegalAccessException`); `New` is nil for an abstract class
  (`newInstance` throws `InstantiationException`).
- A member appears once, in the table of the class that declares it; jrt computes inheritance
  (`getMethods` merges as `java.lang.PublicMethods` does). The order is the table's (the JVM's is
  unspecified), and a name's overloads are listed in the order the JVM's reflection gives them
  (j2g's tables by `getDeclaredMethods` of the class on the JVM running j2g, jrt's by
  `getMethods`, `test/jrt/tables.ae`, which follows RP1 too since 2026-10-11), since `Reflector`'s choice among applicable overloads
  follows the order (amendment M4, accepted 2026-10-09: `(Math/floorDiv c 1461)` with `c` an
  `Object` chose `(int, int)` before). The JVM's order is stable only for a class of the JDK's
  CDS archive (its `lib/classlist`, when the JVM maps the archive): HotSpot sorts a class's
  methods by the address of their name's `Symbol`, which for a class it parses (Arbace's own,
  the JDK's outside the archive: `NormalizerImpl`, `CompactByteArray`) changes from one JVM
  process to the next, so j2g's output did (as the JVM's own choice among such overloads does).
  j2g follows the JVM's order for the archive's classes, and orders every other class's
  overloads, and those the JVM does not list, by descriptor (amendment RP1, accepted
  2026-10-11). Interfaces list their abstract, default and static methods
  and their constants; an enum's `values`, `valueOf` and constants are ordinary members.
- A `volatile` field that is not final has a `Set`, a volatile write (§8.2), as its `Get` is a
  volatile read (amendment M8, accepted 2026-10-09; the tables had no `Set` for them).
- **Which members** (amendment JC4c, doc/classes/JAVA-CONFORMANCE-SURVEY.md, "As built: JC4c"):
  the public ones, and the protected static methods (JCS112 (a): a subclass's static call of
  the world through the analysis, which keeps it to subclasses; jrt's tables likewise,
  `test/jrt/tables.ae`); in a `--program`, every member of the program's own classes
  (`arbace.j2g.names/own-class?`: a user's, the conformance check's tests, diffcheck's Java forms; JCS117 (a)), with its
  modifiers, as the interpreter's view has them, a private method invoked as its `Impl_` (a
  non-leaf class) or its function (an interface), and every such member a root of the
  reachability; the shipped program has no such classes and its tables keep the public members.
  A lambda adapter `F_Fn` (§7.11) has a table of its SAM and the SAM's bridges, its other erased
  descriptors (`arbace.classes.analyze/find-sam`), which are Go methods of the adapter calling
  `Fn`, the values converted through Object (JCS63 (a), JCS116 (a)); an adapter of an
  intersection implements its markers' default methods too (JCS118 (a)).

**The value convention** (amendment R11, accepted 2026-10-08). Invokers take and return values
in their Go representation (§5.1), not boxed: a primitive as the Go value of its type (`bool`,
`int8`, `uint16`, `int16`, `int32`, `int64`, `float32`, `float64`; `void` as nil), a reference as
itself (`any`, nil for null). jrt's `Method.invoke`, `Constructor.newInstance` and
`Field.get`/`set` convert around them:

- they check the receiver of an instance member (`NullPointerException` for null,
  `IllegalArgumentException("object of type X is not an instance of C")`), the argument count
  (`"wrong number of arguments: n expected: m"`) and each argument: a primitive parameter gets
  `jrt.Unbox` (unboxing, then widening, JLS 5.1.2; null or anything else is
  `IllegalArgumentException`), a reference parameter an instance check (`"argument type
  mismatch"`);
- they box a primitive result with `jrt.Box` (the wrappers' `valueOf`, with their caches);
- an exception the member throws (Go run-time errors mapped as `jrt.Catch` maps them) becomes an
  `InvocationTargetException`, as the JVM's does.

So an invoker is one call (in package `jrt`; elsewhere the jrt names are qualified):

```clojure
;; String.charAt(int), an instance method of a leaf class
(lit MethodInfo :Name "charAt" :Params (lit (slice (* Class)) Prim_int) :Return Prim_char :Modifiers 0x1
     :Invoke (fn ^any [^any this ^{:tag (slice any)} args] (.CharAt_I__C (assert (* String) this) (assert int32 (aget args 0)))))
;; a static method: the receiver is ignored
(lit MethodInfo :Name "valueOf" :Params (lit (slice (* Class)) Object_class) :Return String_class :Modifiers 0x9
     :Invoke (fn ^any [^any this ^{:tag (slice any)} args] (String_ValueOf_O__String (aget args 0))))
;; void: the call, then nil
(lit MethodInfo :Name "printStackTrace" :Return Prim_void :Modifiers 0x1
     :Invoke (fn ^any [^any this ^{:tag (slice any)} args] (.PrintStackTrace__V (assert Throwable_I this)) nil))
(lit CtorInfo :Params (lit (slice (* Class)) String_class) :Modifiers 0x1
     :New (fn ^any [^{:tag (slice any)} args] (String_New_String ((inst As (* String)) (aget args 0)))))
(lit FieldInfo :Name "PI" :Type Prim_double :Modifiers 0x19 :Get (fn ^any [^any o] Math_PI))
(lit FieldInfo :Name "id" :Type Prim_int :Modifiers 0x1
     :Get (fn ^any [^any o] (.-F_id (.Self_Base (assert Base_I o))))
     :Set (fn [^any o ^any v] (set! (.-F_id (.Self_Base (assert Base_I o))) (assert int32 v))))
```

- The receiver is asserted to the class's Go type: `(* C)` for a leaf, `C_I` for a non-leaf
  class, `J` for an interface. The call is the method's ordinary call, so it dispatches
  virtually: a superclass's `Method` invoked on a subclass's instance runs the override.
- A primitive argument is `(assert T (aget args i))`; a reference argument
  `((inst jrt/As T) (aget args i))`, which maps nil to T's zero value; an `Object` argument is
  `(aget args i)` itself.
- A default method's invoker is the interface call; a static method of an interface `J` calls
  `J_M...`; a bridge's invoker calls the bridge's own Go method.
- A static field's `Get`/`Set` read and write the package variable `C_f` (or the constant); jrt
  runs `ClassInfo.Init` before a static field access and before `newInstance`.

**The tables as data** (amendment SZ3, accepted 2026-10-10; JRT-NOTES.md, "Size"). The literals
above are the tables' meaning; j2g writes them as data: each class has a `MemberTable` (jrt's
`members.ae`), its members as lines of text (kind, name, descriptor with binary names), and per
kind one dispatch function, a switch over the member's index (`C_invoke`, `C_new`, `C_get`,
`C_set`), whose arms are the invokers' bodies above. jrt decodes the table into the
`ClassInfo`'s `Methods`, `Ctors` and `Fields` the first time reflection reads them
(`EnsureMembers`, once), each member's function a closure over the dispatch function and its
index. Members that do not exist in Go and a cut class's members throw as before, made by jrt.
The order, names, modifiers and behaviour are the literals'; only the construction moved from
the program's start to the first use.

**Which members.** Every public member a class declares (methods, constructors, fields, static
or not), bridges and synthetic methods included; and every declared member of the classes on
j2g's list for `getDeclared*` use, so far `java.util.Random` (`getDeclaredField("seed")`, with
`Unsafe`, §9.2) (amendment R15, accepted 2026-10-08). `Object`'s table, jrt's, lists its public
methods and its protected `clone`, which `NewInstanceExpr.gatherMethods` offers `deftype` and
`reify`. This is what `Compiler` and `Reflector` see on the JVM, where Clojure reaches only
public members (§16 Q13). A `--program`'s native-image metadata adds fields: a reflect-config.json entry's
`"fields"` (or `"allDeclaredFields": true`; reachability-metadata.json's `reflection` likewise) lists those fields of the named
class in its member table whatever their access, as `m/reflection-roots`' (`arbace.j2g.meta/metadata-fields`,
`m/*metadata-fields*`; the Ghidra demo's G2 job 7, 2026-12-05: a test's `getDeclaredField` of a JDK class's private field, which
the JVM allows by `--add-opens`). jni-config's fields are not reflection's and add none.

**Tables list, reachability translates** (amendment P2, accepted 2026-10-09). A table lists
every public member whether or not reachability (§4.1) reached it; a member not reached is a
stub, and its invoker throws `UnsupportedOperationException("j2g: not translated: ...")`.
Reachability does not see the target of a reflective call, so a program that calls members by
name (`Reflector`, the evaluator's interop) must root the public members of every class it may
call so: `bin/j2g-check` roots the classes its fixtures reflect on, and the REPL's program roots
every public member of every built-in class (§10.6).

**Go types for `Unsafe`.** For every class whose fields reach `Unsafe.objectFieldOffset` (or
every class, if simpler), the same `init` function calls `(jrt/RegisterGoType C_class
((inst reflect/TypeFor C)))`, giving jrt the class's Go struct type (§9.2) (amendment T11,
accepted 2026-10-08).

- `Class` objects for primitive types, `void` and arrays are jrt's. The registry maps names to
  classes for `Class.forName` and `RT.classForName` (§10.3).
- **`getClass` by a field** (amendment M2, accepted 2026-10-09). A class with an instance field
  named `j2g$class` (a `Class`) answers `getClass` with that field's value when it is set, else
  with its own class (`arbace.j2g.decls`). The evaluator's `EvalFn` has one, so that each
  evaluated fn shows its run-time class (§10.2).

### 5.12 Dynamic objects

The evaluator (plan step 5) must create, at run time, objects that implement interfaces of the
closed world: `deftype`, `defrecord` and `reify` instances. Go cannot create types at run time,
so j2g generates one Go type for all of them, **`Dyn`** in `arbace/lang`'s `j2g_dyn.go`:

- `Dyn` is a struct with the header, a pointer to its run-time class (a `*jrt.Class` the
  evaluator creates, with its name, supertypes and dynamic member tables) and its field values
  (`[]any`).
- It has a Go method for **every method of every interface of the closed world** a dynamic type
  may implement (all public interfaces, with `Object`'s methods), and every interface marker
  (no class accessor: a dynamic type extends only `Object`). Each method
  looks its implementation up by a slot number j2g assigns to the mangled name
  (`j2g_dyn.go` lists them) in the class's slot table (filled by the evaluator with closures)
  and calls it with the object and the arguments; a missing one throws `AbstractMethodError`.
  `Object`'s methods default to the header's.
- So `x.(J)` succeeds for every `Dyn`. `J_InstanceOf` and `J_Cast` therefore add one check when
  the assertion succeeded on a `Dyn`: whether the object's run-time class implements `J`.
  Interfaces no dynamic type may implement (none in B1a's world besides those of jrt's
  internals) skip it.
- Since `Dyn` satisfies all interfaces structurally, a translated method that receives a `Dyn`
  through an interface it implements dispatches to the evaluator's closure, exactly as a JVM
  class generated by `deftype` would be called.

**As built** (amendment E4, accepted 2026-10-09; it makes the description above precise and
replaces the type-word compare):

```clojure
(go/type Dyn (struct jrt/Object ^{:tag (* DynClass)} D ^{:tag (slice any)} F))
```

(Since amendment SZ4, below, `D` and `F` are fields of an embedded `dynCore`, with `Self`:
`(go/type Dyn (struct jrt/Object dynCore))`.)

- **The slot table is per class**: `DynClass` holds `Cls` (the `*jrt.Class`), `Slots []IFn`
  (one fn per slot, nil when unset), the implemented interfaces with all their
  superinterfaces, and the methods by name and descriptor (for the member table). Slots 0-2 are
  `toString`, `hashCode` and `equals`; unset, they are the header's.
- **The interfaces covered** are every public interface translated, with its superinterfaces,
  and jrt's public hand-written interfaces that have a cast function (`Future`,
  `ExecutorService`, `Executor`, `Lock`, `Condition`; amendment Y2, accepted 2026-10-09): their
  hand-written `InstanceOf` and `Cast` make the nominal check too (`jrt.dynNominal`), so
  `(instance? java.util.concurrent.Future (future 1))` holds as on the JVM.
- **A method** calls its slot's fn with the object and the boxed arguments, and converts the
  result as compiled `deftype` methods convert it (`RT`'s casts, `intCast`, `longCast` ...;
  `Boolean` and `Character` unboxed). An unset method calls the most specific default method of
  an implemented interface, else throws `AbstractMethodError`.
- **The nominal check** is an interface assertion, not a compare of Go's type word (jrt's
  functions cannot name a type of `arbace/lang`): after a successful assertion to `J`, every
  interface's `InstanceOf` and `Cast` assert the value to the jrt interface `jrt.Dynamic` and,
  when it is one, require `(.DynImplements x J_class)`.
- **jrt's part** (`dyn.ae`): the interface `Dynamic` (`DynImplements`), `DefineDynamic` (the
  registration of a run-time class under its binary name, which a later `deftype` of the same
  name may replace; a class of the closed world cannot be replaced) and `Class.Descriptor` (the
  class's JVM descriptor, the evaluator's method keys).
- **The Java API** is `Compiler$Dyn`'s natives (§9.1), which j2g writes in `j2g_dyn.go`:
  `defineClass(name, interfaces, fields)`, `setMethod(class, name, params, ret, fn)`,
  `newInstance(class, fieldValues)`, `getField(o, i)`, `setField(o, i, v)`. Step 5 adds
  `defineClass` of an interface kind, for `definterface` and `defprotocol` (§10.4).

**Proxies of a class: `DynSub_C`** (amendment X1, accepted 2026-10-09). A proxy of `Object` is
a `Dyn`. A proxy of a class `C` must be a Go value of `C_I`, since translated code uses it as a
`C` (`(PrintWriter. w)` over a proxy of `Writer`), so for each class of a fixed list,
`arbace.j2g.model/proxy-supers` (`java.io.Writer`, `Reader`, `PushbackReader`, `InputStream`,
`OutputStream`, `BufferedWriter` (pprint's tests), `arbace.lang.APersistentMap`, jrt's
hand-written `ThreadLocal`, and `java.util.BitSet` (Clojure's suite, `java-interop`'s
`test-proxy-super`; REAP4, doc/FULL-SUPPORT-SURVEY.md, "As built: REAP4"); each must be translated or hand-written, in the world and not
final; a translated one is non-leaf by being listed, amendment Z1), j2g writes a Go type
**`DynSub_C`** in `j2g_dyn.go`:

- a struct embedding `C`'s struct (so `Self_C`, `C`'s fields and its `Impl_` methods are
  promoted), with `Dyn`'s `D` and `F`, and a slot table of its own (`SlotMap`), which the
  proxy's `DynClass` holds;
- a method for every method of every interface of the world (as `Dyn`) and every virtual method
  of `C`, each calling its slot's fn; when the slot is unset or the fn answers the marker
  `Compiler$Dyn.superMarker()`, it runs `C`'s implementation (`(.Impl_m t t ...)`, the super
  call), else the interface's default method, else throws `AbstractMethodError` with HotSpot's
  text; `toString`, `hashCode` and `equals` fall back to `C`'s or the header's. `Dyn`'s own three
  methods honour the marker too;
- constructors for `C`'s non-private ones, which allocate the `DynSub_C` and run `C`'s
  initialization and constructor body, as a translated subclass's constructor does. j2g roots
  `C`'s constructors and instance methods up its superclass chain (`dyn/proxy-roots`), so that
  the implementations are translated.

`Compiler$Dyn` gains the natives `defineProxyClass(name, super, interfaces)` (over `Dyn` for
`Object`, with one private field, the fn map, and a no-argument constructor; else over
`DynSub_C`, with `C`'s constructors), `superMarker()` and `fillProxySlots(class, factory)`
(gives the superclass's methods reflection does not list, the protected ones of jrt's classes
such as `ThreadLocal.initialValue`, no final or package-private one, the fn `(factory name)`). `setMethod` on a proxy's method
that has a slot sets only the slot, so reflection through `C`'s member reaches the Go method
and `proxy-super`'s reflective call runs `C`'s implementation. The natives work on both kinds of
object through the Go interface `dynObject`. A proxy of a class outside the list, or of a leaf
class (a listed class is not one), throws
`UnsupportedOperationException` "proxy of C is not in the Go build" when evaluated, so code
naming it loads. jrt's stack traces leave out their dispatch frames as they do `Dyn`'s.

**One `dynCore`** (amendment SZ4, accepted 2026-10-10; JRT-NOTES.md, "Size"). The methods for
every interface method of the world are not repeated on `Dyn` and on each `DynSub_C`: they are
methods of one struct, `dynCore` (`D`, `F`, and `Self`, the object around it), which `Dyn` and
every `DynSub_C` embed, and Go's promotion gives them the methods. A core method passes `Self`
to the slot's fn, to an interface's default method and to `AbstractMethodError`'s text. A
`DynSub_C` defines itself only `Object`'s methods, its class's virtual methods and the core's
methods whose names its class's struct has too (its interfaces' markers, its ancestors'
methods, which Go would find ambiguous); its slots are `Dyn`'s, then its class's own methods, so
that the core's slot indexes hold for it.

**A duplicate method is `ClassFormatError`** (amendment X3, accepted 2026-10-09): a class made
at run time that defines a method twice with one descriptor (`(reify java.util.List (size [_]
10) java.util.Collection (size [_] 20))`) throws the JVM's `ClassFormatError` ("Duplicate method
name "size" with signature "()I" in class file ...") from `Evaluator.defineType` when it is
made, which the analyzer wraps in `CompilerException` as on the JVM. `ClassFormatError` is a jrt
stand-in (§4.3).

**Interpreted classes and the superclasses of the world** (amendment CF4, accepted 2026-10-10;
CLASSFORMS-REPL.md §2.3). `DynClass` gains a field `CF`, the `Compiler$CF$Klass` of a class of
Java forms made at the REPL (nil for `deftype`, `reify`, `proxy`). The DynSub types are made for
`arbace.j2g.dyn/class-supers` too (`Throwable`, `Exception`, `RuntimeException`, `Error`,
`IllegalArgumentException`, `IllegalStateException`, `Enum`, `Record`, `AFn`; since JC4b,
doc/classes/JAVA-CONFORMANCE-SURVEY.md, "As built: JC4b", the list is `arbace.j2g.model/class-supers`
and adds 42 classes jdk26u's tests extend: `Thread`, the collections (`ArrayList`, `HashMap`,
`LinkedHashMap`, `TreeMap`, the `Abstract*` bases...), the streams (`ByteArrayInputStream`,
`FilterInputStream`, `PrintStream`, `PrintWriter`...), `AssertionError`, `Calendar`, `Observable`,
`AbstractQueuedSynchronizer`...; a translated leaf the list names is no longer a leaf, as §5.3's
proxy-supers; a hand-written jrt class without a class interface cannot have one: since JC4c,
"As built: JC4c", jrt gives `WeakReference`, `SoftReference`, `AtomicReference` and
`InheritableThreadLocal` theirs, and they are listed with `CopyOnWriteArraySet`), so these classes
can be proxied as well. An
interpreted class extending one of `proxy-supers` or `class-supers` (`arbace.j2g.dyn/sub-supers`;
or an interpreted class that does) has DynSub_C
objects: j2g writes for each C, in `j2g_cf.go`, its allocation without a constructor
(`dynCfNew_C`: C's initialization, then the object), C's constructors on an allocated object
(`dynCfCtors_C`, by descriptor: the interpreted constructor's super call) and C's implementations
of its virtual methods (`dynCfSupers_C`, by name and descriptor: `super.m()`; since java-right-1224
`toString`, `hashCode` and `equals` too, `C`'s or else Object's, `dyn/object-fallback`'s value: `super.toString()` of a
class extending ArrayList, an enum's or an exception's was "is not in the Go build"). The natives of
`Compiler$CFGo` (`defineClass`, `alloc`, `klassOf`, `setMethod` with the members' modifiers and a
virtual member table entry, `addCtor`, `addField`, `addStatic`, `canExtend`, `superCtor`,
`superCall`, `setEnum`, `setOuter`; since JC4b `superField`) are `arbace.j2g.dyncf`'s. Since JC4b
j2g also writes `dynCfFields_C` (C's and its translated superclasses' protected instance fields, by
name: a getter and setter on the `DynSub_C`, the volatile ones through their atomics) and
`generics.edn`'s `:protected` (the protected instance methods, constructors and fields of the
extendable classes and their superclasses, which jrt's member tables, public members only, do not
list): the analysis enters them into the classes' infos (`arbace.classes.go/protected-members`), the
interpreter calls such a method through `Host.superCall` on the object's nearest superclass of the
world (`CF$CallV`'s fallback) and reads and writes such a field through `Host.superField`
(`CF$SuperField`). Whether that superclass has the method is asked before the call, by the native
`superHas` (`dynCfSupers_C`'s entry; jvm-super-unsupported-1224): `superCall`'s own
UnsupportedOperationException for a key it lacks cannot be told from the method's
(`AbstractList.removeRange` of a list without `remove`), so no caller may take it for an absence.
A protected method C leaves abstract (`RecursiveAction.compute`, which a program's abstract subclass
may call) is in `dynCfAbstract_C`, with the class that declares it, and the native `superAbstract`
gives that class: the loader's resolution finds such a method, and AbstractMethodError is left for the
receiver's class without a body (interp-super-default-1224; the fixture `abstract-world`).
C's package-private virtual methods, final ones too, are in `dynCfPrivate_C` with the package that declares each
(java-pkg-private-1225): a class of another package that declares the name and types of one overrides nothing (JVMS 5.4.5; §4.4 for
compiled classes), so `setMethod` leaves such a slot alone. The host asks `privateSlots` for them and gives a slot (`setSlot`) to the
method that does override it, `Compiler$CF$Klass.overrider`'s: the last declaration of the key in that package, or below a public or
protected one of it. Until then `HashMap.put` called a program's own `afterNodeInsertion(boolean)`, and a `LinkedHashMap` lost its
eviction to it. `dynOwn_C`, the methods a proxy of C overrides, leaves out the package-private and the final ones, as Clojure's
`generate-proxy` does. Where an interface the class implements declares the key too, the slot is shared and the class's method
takes it (doc/core/LIMITS.md).

Functions (`fn*`) need no dynamic type: they are instances of ordinary evaluator classes (§10.2).

**As built: the split program's Dyn** (2026-12-02; §4.2, "As built: the program's packages"). `lang`'s Go cannot name a
split program's interfaces (`arbace/jp` imports `lang`), yet every one of the 183 proxyable classes must keep its full
proxy behaviour, a proxy of a runtime or JDK class implementing a program interface included (the user's decision of
2026-12-02; the survey's "a2", DynSub types without the program's slots, was refused). So, with `arbace.j2g.dyn`'s
`*pkg*` the package the forms are written for:

- **One numbering.** `split-keys`: lang's interfaces' slots (`slot-keys`, Object's first), then the program interfaces'
  methods lang's lack, sorted; lang's `dynSlots` holds them all (a string needs no import), so `DynClass.Slots` and the
  evaluator's `setMethod` are as before. A proxy class's own methods the interfaces lack follow, numbered from
  `len(dynSlots)`: each DynSub type writes them as a slice (`dynExtras_DynSub_C`) and lang makes its slot map once, when a
  proxy of C is first defined (`dynSubSlots`), instead of 183 map literals of every slot (the survey's a5). (Since
  quick-start-0101 a program that is not split does the same: `dynSlots_DynSub_C` is a `dynExtraSlots`, those methods and the map
  `All` makes of them.)
- **lang** keeps `Dyn` and `dynCore` with lang's and the JDK's interfaces' slots and markers (their fallbacks lang's
  interfaces' defaults; their AbstractMethodError text the world's, `*text-ifaces*`), and no DynSub type. `DynClass` gains
  `PNew`; `newDyn` answers `PNew(dc, f)` when set: `dynDefine` (defineClass's and dyncf's) marks a class implementing a
  program interface (`dynMarkP`, the set `DynPRegister` gave); instance tests and `methodImpl` take any `dynObject`.
  `dynSubFor` and dyncf's `cfSubFor`, `cfSerialFor` and `cfFieldsFor` read a registry (`DynSubRegister`, `DynSubEntry`);
  `DynAddIfaceDefaults` and `DynSuperValue` serve jpdyn.
- **arbace/jpdyn** (`jpdyn-forms`): `DynCore` (lang's dynCore with every slot and every marker, its fallbacks every
  interface's defaults), `DynP` (`jrt.Object` and a `DynCore`, Dyn's six methods), `dynPNew`, the program interfaces'
  defaults for dyncf's super calls, and an `init` registering them in lang; its own copies of dynRef, dynUnbox,
  dynAbstract, dynObject and dynSuper (lang's are unexported).
- **arbace/jpdyn_N** (`shards`, `shard-forms`): the DynSub types (`sub-forms` as before, each C's struct and a
  `jpdyn.DynCore`, so every interface's methods by promotion) with dyncf's parts of them (`cf-entry`), cut into shards of
  about `J2G_SPLIT_SHARD_METHODS` (600,000) promoted methods (about 1.1 GB of object, M), each registered in lang at
  initialization. gc's wrappers, 2.06M functions for SleighCompile, are spread over those packages' objects instead of lang's.

## 6. Statics and initialization

### 6.1 Static fields and constants

- A static field is a package-level `go/var` named `C_f`, of its Go type, **without an
  initializer**: its Java initializer runs in the class's initialization (§6.2), never in Go's
  package initialization, whose order is not Java's.
- A **constant** (a final static field with a constant initializer of primitive type, which the
  analyzer gives a `ConstantValue`) is a `go/const` with its type and `:val`:
  `(go/const ^{:tag int32 :val -862048943} Murmur3_C1 -862048943)`. The analyzer inlines
  constant reads as javac does; j2g writes a folded constant as a Go literal of its value, never
  as a Go constant expression (gc folds untyped constant expressions exactly and rejects
  overflow, while Java's folded value has already wrapped).
- A `String` constant is a `go/var` initialized at Go package initialization with the pooled
  literal (§7.5), so that it is the same object as every equal literal.
- `float` and `double` constants that Go constants cannot express (NaN, the infinities, `-0.0`:
  Go constants have no negative zero) are `go/var`s initialized from jrt's
  (`jrt.NaN64`, `jrt.NegZero64` ...).

### 6.2 Class initialization

Java initializes a class lazily, at its first active use (JVMS 5.5: `new`, a static method
call, a non-constant static field access, a subclass's initialization, reflection), once,
superclass first, with a per-class lock that lets the initializing thread re-enter (a class
in progress is seen half-initialized by its own thread) and makes other threads wait. Clojure's
runtime depends on this: `RT`'s static initializer loads `arbace/core`, which uses `Var`,
`Namespace`, `Symbol`, `Compiler` and the collections, whose initializers in turn read `RT`'s
statics; the JVM's order resolves these cycles. Go's package initialization is eager and orders
variables by their dependencies, rejecting cycles, so it cannot do this. j2g reproduces Java's
protocol:

- A class `C` with **non-trivial** initialization has a state `C_init` (`jrt.ClassInit`) and a
  function `C_Init()`, inlinable, whose fast path is one atomic load
  (`(when (not (.Done C_init)) (.Run C_init C_clinit))`); `C_clinit` is the class's static
  initializer: the superclass's `Super_Init()` first (and those of superinterfaces that declare
  default methods and have non-trivial initialization), then the static field initializers and
  `static-initializer` bodies in textual order, as the analyzer orders them for `<clinit>`.
- `jrt.ClassInit.Run` is JVMS 5.5's procedure: done → return; in progress by the current thread
  (the thread identity of §8.4) → return; in progress by another → wait; erroneous → throw
  `NoClassDefFoundError`; otherwise run the initializer, and on an exception mark the class
  erroneous and throw `ExceptionInInitializerError` wrapping it (unless it is an `Error`).
- **Trivial** initialization (no static initializer code, no non-constant static field
  initializer, a superclass and superinterfaces with trivial initialization) has no state and no
  function: the class is always initialized. Most classes are trivial (`Murmur3`, `Reduced`).
- **Where `C_Init()` is called**: at the start of every static method of `C` and of every
  allocation function `C_New_*` (the callee checks, so call sites need nothing, but a `new` whose operands could tell that
  `C` is initialized after them: §7.2); before a static
  field read or write of `C` from code outside `C` and its subclasses; in reflection's `Init`.
  Not in `C`'s own static methods' calls to each other, not in instance code of `C` or its
  subclasses for `C`'s statics (an instance exists, so initialization has begun; deviation V6),
  not for constants (inlined).
- **Benign initialization** (amendment W3, accepted 2026-10-09). A static method of `C` has no
  entry guard when `C`'s initialization is **benign** and the method reads no static field of
  `C` or of its superclasses. Benign: trivial, or a static initializer that only stores pure
  values (constants, arrays, objects of `C`'s own file built by constructors that only store
  fields) into `C`'s own statics, with no assertion and no Clojure constant, over a superclass
  whose initialization is benign too (`arbace.j2g.model/benign-init?`). Such an initialization
  is observable only through `C`'s statics, so running it later, at the first guarded access,
  cannot be told apart. `Integer`, `Long` and `Murmur3`-like classes are benign; `Numbers` is
  not (`new BigDecimalOps()` initializes `RT`). The guard kept gc from inlining small static
  methods (`Integer.rotateLeft`): `Murmur3.hashLong` went from 9.4 to 3.7 ns.
- The guard costs about 0.07 ns per access when inlined, 0.3 ns at a non-inlined static
  method's entry (§13.4).
- **A long static initializer in parts** (standalone SA153, STANDALONE-NOTES.md, "S6: the
  compiled program's size"): `C_clinit`'s statements of more than 96 calls are cut into
  functions `C_clinit_p0` ... of at most 48, which `C_clinit` calls in order, unless one may
  leave early (`return`, `goto`, `defer`, a label) or declares locals for the rest; gc's stack
  maps of one function grow as its safepoints times its stack slots.
- **A compiled fn's code** (`:c2j/code`, standalone SA156, SA158, SA159): not a Java object in
  Go (a header word, its arities' methods, none of `Object`'s protocol, no member table, no
  instance check, registered by the package's static `jrt.CodeDecl` table); its `C_New`
  initializes its nest's top-level class, whose statics its methods then read unguarded. A cast
  to it (a call of a var linked to its code, Futamura F5, doc/FUTAMURA-SURVEY.md, "F5 as built",
  after the fn's class was compared) is Go's assertion, `jrt.As[*C]`.

- **Classes initialized at start** (Futamura F4, 2026-10-17; doc/FUTAMURA-SURVEY.md, "F4 and
  F2's j2g fixes as built"). `arbace.j2g.start/classes` lists, by their Go names, the classes
  whose initialization the program has started when a compiled namespace's code first runs
  (`test/j2g/start_classes.ae` derives it from the program's `ARBACE_TRACE_INIT` runs). For a
  listed class `C` (translated, with non-trivial initialization) each static method `C_m` is
  two functions: `C_m_NoInit`, the body without the guard, and `C_m`, the guard (when the method
  has one) and a call of `C_m_NoInit`. Compiled code (arbace.c2j's classes,
  `names/compiled-class?`) calls `C_m_NoInit` and reads and writes `C`'s statics unguarded;
  every other caller is as before. `jrt.StartCheck`, called at the start of a compiled loader's
  `load` and of every compiled class's static initializer, stops the program (status 70) when
  a listed class has not started its initialization (`jrt.ClassInit.Started`: done, or in
  progress by the current thread), so a stale list fails loudly. A stack trace leaves out
  `C_m`'s frame above `C_m_NoInit`'s.


*Deviation (2026-10-17, F4.3, the user):* compiled code calls the start classes' statics without
the guard (`C_m_NoInit`, after `jrt.StartCheck`); code of a compiled namespace run by another
thread while a start class is still being initialized by the main thread (during `arbace.core`'s
loading) would see it half-initialized, where the JVM makes that thread wait. The startup starts
no such thread (agents and futures run after it), so it is recorded, not prevented.
### 6.3 Go's package initialization

Go's own package initialization runs only data: the class registrations of §5.11, the string
literal pool, jrt's tables. No Java code runs before `main` starts the program (§10.6), which
then initializes classes as Java would. The exception is the replaced stand-ins with
non-trivial initialization, initialized by jrt's `init()` (§4.3, amendment C3, accepted
2026-10-09): `j2g_init.go`'s `init` calls their `C_Init()` in the order of their names, and each
initializes what its initializer uses by §6.2's protocol, so their initializers run before
`main`.

## 7. Code

### 7.1 Overview

| Java forms (classes/SPEC.md §5.1) | Go forms |
|---|---|
| `(do s1 s2)`, a body | statements in sequence |
| `(let [^T x e] ...)`, `^:mutable`, `^:const` | `(let [^G x e] ...)`; every Go variable is assignable; a `^:const` local is its folded value |
| `(set! x e)`, compound assignment | `(set! x e)` |
| `if`, `when`, `cond`, `if-not`, `when-not` | `if`, `when`, `cond` statements; as values, through a variable (§7.2) |
| `while`, `loop`/`recur`, `for-each`, `dotimes` | `(while true ...)` with labeled `continue`/`break` (§7.7) |
| `label`, `break`, `continue`, `return` | Go labels on `for` or `switch`, `(break :L)`, `(continue :L)`, `(return e)`; through `try`, control codes (§7.9) |
| `switch`, `if-instance`, `when-instance` | `switch`, `type-switch`, `if` chains (§7.8) |
| `throw`, `try`/`catch`/`finally`, `with-resources` | `(panic (jrt/Thrown e))`, a function literal with `(defer (jrt/Catch ...))` (§7.9) |
| `locking`, `^:synchronized` | `jrt.MonitorEnter`/`MonitorExit` with `defer` (§8.1) |
| `java-assert` | `(when (and (not C_assertionsDisabled) (not c)) (panic (jrt/Thrown ...)))` (§7.13) |
| `letclass`, `anon` | classes of their own (§7.12) |
| `this`, `Outer/this`, `super` | `t`/`this` (§5.4), the outer instance field, the embedded struct |
| `(.-f x)`, `C/f`, `(.-f super)` | `(.-F_f x)`, `C_f`, `(.-F_f (.-B t))` |
| `(.m x a)`, `(C/m a)`, `(.m super a)` | `(.M_..._R x a)`, `(C_M_..._R a)`, `(.Impl_M_..._R (.-B t) this a)` |
| `(C. a)`, `(.new o I a)`, `anon` | `(C_New_... a)`, `(I_New_... o a)` |
| `(new T/n d)`, `(new T/1 [a b])`, `aget`, `aset`, `alength` | jrt array constructors, `(aget (.-A a) i)`, `(.Store a i v)`, `(len (.-A a))` (§5.9) |
| `(cast T e)`, primitive conversions | `(T_Cast e)`, `(conv G e)` or a jrt conversion (§7.4) |
| `(instance? T e)` | `(T_InstanceOf e)` |
| `identical?`, `nil?`, `some?` | `(== a b)` after §5.6's conversions, `(== x nil)`, `(!= x nil)` |
| `==`, `<` ... on primitives, `not`, `and`, `or` | Go's operators |
| the operators of classes/SPEC.md §5.4 | Go's operators with Java's corrections (§7.4) |
| `(java-str a b)` | `(jrt/Concat ...)` (§7.5) |
| `(lambda FI ...)`, `(method-ref ...)` | the functional interface's adapter with a Go function literal (§7.11) |
| `T`, `Integer/TYPE`, `T/1` (class literals) | `T_class`, jrt's primitive and array classes |
| literals | Go literals of the Go type (§7.4); string literals from the pool (§7.5) |

### 7.2 Contexts, temporaries and the order of evaluation

The analyzer's nodes are expressions (Clojure's `if`, `let`, `loop`, `try` have values); Go
separates statements from expressions and has no conditional expression. j2g translates each node
in one of four **contexts**, as the JVM back end did (`arbace.classes.emit`, on
`arbace-for-java-26` since S4: `:stmt`, `:expr`, `:return`):

- **statement**: the value is discarded;
- **return**: the value is the enclosing Go function's result (a method, a function literal of
  a lambda or of a `try` body, §7.9);
- **assign v**: the value is stored into the Go variable `v`, declared before;
- **expression**: the node becomes one Go expression.

A node goes to expression context only if it is **simple**: constants, locals, field and static
reads, calls, operators, casts and conversions over simple operands. Any other node (an `if`, a
`let`, a loop, a `try`, a `switch`, a `throw`, a `label` used as a value) in an operand position
is translated before the enclosing expression into a fresh temporary, in assign context.

**The order of evaluation.** Java evaluates operands strictly left to right (JLS 15.7). Go
orders only function calls, method calls, receive operations and `&&`/`||` among themselves;
"the order of those events compared to the evaluation and indexing of x and the evaluation of y
and z is not specified" (Go spec, "Order of evaluation"). So in `g(t.x, h())` Go may read `t.x`
after calling `h`. j2g therefore moves an operand into a temporary when a later operand of the
same expression (or a later argument, or the right side of an assignment) has a side effect
(a call, an allocation, an assignment, a class initialization) and the operand reads state a
side effect could change: a field, a static, an array element. Java locals cannot be changed
by a callee (lambdas and inner classes capture only effectively final ones), so local reads stay
in place; so do constants and reads of final fields outside their class's constructors (and,
inside them, of final fields already assigned). gc keeps such temporaries in registers.

**The second rule** (amendment C8, accepted 2026-10-09). When an operand is moved into a
temporary, every earlier operand of the same expression that is not stable (not a constant, a
local or a final field read as above) is moved too, before it, so that the temporaries keep
Java's left-to-right order: in `g(f(), t.x, h())`, moving `t.x` (because `h()` follows) without
moving `f()` would read `t.x` before calling `f`. (The fixture `tLazySeq` found the rule
missing.)

The same rule orders a class initialization (§6.2) triggered by a static field access in the
middle of an expression after the operands to its left, and an assignment's target before its
right side (JLS 15.26: the array reference and index of `a[i] = f()` are evaluated before
`f()`).

**As corrected (branch j2g-order-1222, 2026-12-22).** The two rules above decided from the nodes alone, and four orders of
Java's were lost, in silence. The fixtures `test/j2g/fixtures/java/FxOrder*.java` hold the family (243 steps, each a string in
which every operand says its name, the answers java 26's); `bin/j2g-check order --controls` runs them, with each rule below
taken back in a copy.

- **The third rule: a simple node may write statements.** An operand that is one Go expression itself (§7.2, "simple") still
  writes statements when *its* operands go to temporaries: in `f() + (a[0] + g())` the right operand reads `a[0]` into a
  temporary, and that statement stood before the whole expression, so before `f()`; `a[i()] = a[0] + f()` is the same fault
  (JLS 15.7.1, 15.26.1). `arbace.j2g.code/operands` now keeps each operand's statements apart, and an operand not yet in a
  temporary, which has an effect or reads state (`hoist-late?`), goes to one as soon as a later operand wrote any statement; the
  statements are then joined in the operands' order. The text of an expression without such an operand does not change.
- **`new C(args)` initializes `C` first** (JLS 12.4.1, 15.9.4; javac's `new` comes before the arguments, and before an outer
  instance): `C_Init()` is a statement before the operands where something could tell (`init-before-operands?`): `C`'s
  initialization is neither trivial nor benign (§6.2) nor begun already, and an operand has an effect, may throw or reads
  what an initializer could change (`silent?` says which do not). `C_New_` keeps its own guard, for every other caller. A static
  call evaluates its arguments first and a static store its value (JLS 15.12.4, 15.26.1): these were right.
- **The check for null is the last thing before the call** (JLS 15.12.4.4; §5.6 says so): where the Go call would check the
  receiver first (`NN` of a pointer, the `Self_` of a private method's class interface), the check is made in the last
  argument, `(.m r a ((inst jrt/NNAfter T) b r))`, which Go evaluates after the others, when the receiver is a pointer read twice the
  same (`checked-last?`: an immutable local); an argument before it that throws where it stands goes to a temporary, since gc makes
  the calls first (`ahead-of-check?`). NNAfter is one call among the arguments': gc makes them left to right, so an argument that is
  a call stays before it, and NNAfter changes nothing that another reads; what an argument reads (a field, an element, a static) is in
  a temporary when a later argument could change it, by the second rule as ever (`reads-state?`, `effects?`), whether the receiver is
  null or not. The type of the last argument is written out, for a constant or `nil` has none of its own; arguments that are all
  constants or locals leave the check on the receiver (`tells?`). Else the arguments that could tell go to temporaries. A temporary costs its function's frame a
  place of its own (gc's stackalloc shares the places of values without a name only): with one for each argument of its twenty arities
  `Compiler$CodeNodes.compile` had a frame of 7,360 bytes for 2,072, and a form at the reader's nesting bound overflowed Go's stack in
  `eval` (go-smoke, `test/clojure/reader-nest.ae`). Not when the receiver is known not to be null (`never-null?`: `this`, a new object, a literal, a local that only
  such a value is bound to, a builder's `append`), nor for arguments that can do nothing but throw a
  `NullPointerException` themselves. The same for a field's store through a class interface: the value is evaluated before
  `Self_` (JLS 15.26.1), and an assignment used as a value has its target evaluated before its value. The outer instance of a
  `new` or of a superclass's constructor call was checked before the arguments already (JLS 15.9.4, 8.8.7.1): the analyzer
  writes that check itself.
- **An object's string** in a concatenation is made when its operand is evaluated (§7.5): when an operand after it goes to a
  temporary, what is kept is the string, not the object.
- **What a `finally` sees** when a `continue` leaves its `try`: §7.9.4.

- **A null array's index** that can throw where it stands (an element, a division: `throws-in-place?`; gc makes the calls
  first in any case) goes to a temporary, since the array's load would fail before it (JLS 15.10.4: `index-first?`).
- **A temporary is not copied** into another (`own-temporary?`): what `hoist` made for an operand is the operand's temporary.
- A class's initialization is benign (§6.2) only when that of the superinterfaces initialized with it, those that declare a default
  method, is too (`m/superinterfaces-benign?`): neither a `new` nor a static method leaves out the guard else.

*Known, left so* (`test/j2g/order-known.edn`): **an interface's receiver that is null**, when an argument throws without a call,
`q.m(a[9])`. gc evaluates the argument first, unless it sees that `q` holds null or one class only and calls the method directly: it then
checks `q` first, and the `NullPointerException` wins. Which receivers gc sees through depends on its inliner, so the cure would be a
temporary for each such argument of every interface call, for the choice between two exceptions.

*Not j2g's*, found by the same fixtures and cured in `arbace.repr.java.convert` (branch java-for-finally-1222, 2026-12-22), so at every
level alike: the Java forms put the update of a `for` loop inside the `try` that a `continue` leaves, so before its `finally` (JLS
14.14.1.3); now it stands after the body, `(label :for-body ...)`, whose break the `continue` is (doc/classes/SPEC.md, "Converter
style"). They evaluated a compound assignment's array after an index that reassigns it (JLS 15.26.2); now a name the index can assign
is read into a temporary first. Forms may still hold `(continue ARG ...)` inside a `try`: `FxOrderContinue.ae`, written as forms, keeps
j2g's rule for them (§7.9.4).

### 7.3 Locals

- A Java local is a Go variable declared by a `let` at the point Java declares it, scoping over
  the rest of the block (Go forms SPEC §7.3), with its Go type: `(let [^int32 i 0] ...)`.
  Untyped locals take the analyzer's type of their initializer.
- A local declared before its first assignment (the converter's `^:mutable` locals with default
  values, locals shared across `switch` arms) is declared with Java's default value, which is
  Go's zero value: `(let [^int32 n (zero int32)] ...)`.
- **Captured locals** (by a lambda's function literal, §7.11) are captured by reference in Go;
  Java captures only effectively final locals, so the two agree. Anonymous and local classes
  copy them into fields at construction, as javac does (§7.12). A `for-each` variable is
  declared inside the loop body, so each iteration has its own.
- Parameters are Go parameters; a `^:mutable` parameter is assigned in place.

### 7.4 Primitive types, arithmetic and conversions

Go's integer arithmetic is two's complement with wrap-around for signed types ("may legally
overflow", Go spec), like Java's, so most operators translate directly. The table gives the
exceptions.

| Java (classes/SPEC.md §5.4) | Go forms | why |
|---|---|---|
| `+ - *` on `int`, `long` | `(+ a b)`, `(- a b)`, `(* a b)` | wrap as in Java |
| `/`, `%` on `int`, `long` | `(/ a b)`, `(% a b)` | truncating like Java; `MIN_VALUE / -1` is `MIN_VALUE` and `MIN_VALUE % -1` is 0 in both; division by zero panics in Go and becomes `ArithmeticException("/ by zero")` (§7.9.5) |
| `+ - /` on `float`, `double` | Go's operators at `float32`, `float64` | IEEE, rounded per operation |
| `*` on `float`, `double` | `(conv float64 (* a b))` (`float32` likewise) | Go may fuse `x*y + z` into one fused multiply-add (Go spec, "Floating-point operators"); gc does on arm64 (`FMADDD`), and on amd64 with `GOAMD64=v3`; an explicit conversion forbids it (§13.5). Java rounds each operation |
| `%` on `float`, `double` | `(math/Mod a b)` (for `float`, on the widened values, then narrowed: exact) | Java's `%` is C's `fmod`, not IEEE remainder; so is Go's `math.Mod`, NaN and infinities included |
| `-a` | `(- a)` | |
| `& \| ^ ~` | `bit-and`, `bit-or`, `bit-xor`, `bit-not` | |
| `a << n`, `a >> n` on `int` | `(<< a (bit-and n 31))`, `(>> a (bit-and n 31))` | Java masks the count to 5 bits (to 6 bits, `63`, for `long`); Go shifts by the full count (giving 0 or -1 beyond the width) and panics on a negative one. A constant count is masked at translation |
| `a >>> n` on `int` (`long`) | `(conv int32 (>> (conv uint32 a) (bit-and n 31)))` | Go has no unsigned shift of signed types |
| `< <= > >= ==` and `!=` | Go's, at the promoted type | NaN compares as in Java |
| widening `i2l`, `i2f`, `i2d`, `l2f`, `l2d`, `f2d` | `(conv int64 x)`, `(conv float32 x)` ... | Go rounds `int64` → `float32` and `float64` → `float32` to nearest, as Java |
| narrowing `l2i`, `i2b`, `i2s`, `i2c` | `(conv int32 x)`, `(conv int8 x)`, `(conv int16 x)`, `(conv uint16 x)` | Go truncates two's complement, sign-extending signed sources first, as Java |
| `f2i`, `f2l`, `d2i`, `d2l` | `(jrt/D2I x)` ... | Java saturates and maps NaN to 0; Go's result is "implementation-dependent" for values out of range |
| `char` operands | `uint16`, promoted to `int32` as Java promotes (the analyzer gives each operator's type) | |
| `boolean` `&`, `\|`, `^` | written by the converter as `let` and `and`/`or`/`not`, classes/SPEC.md §5.4 | |
| `Math.addExact` and the other exact operations | jrt's `Math` (shim), with Go's overflow checks | |

**Literals.** An integer literal or folded constant is written as a Go literal of its Java value
at its Go type (the analyzer narrows Clojure's `long` literals where Java's context is `int`,
`short`, `byte` or `char`); a `char` constant as a number or a Go rune literal in the BMP; a
`float` or `double` as its shortest decimal representation (`Float/toString`,
`Double/toString`), which Go's exact conversion of the decimal to `float32` or `float64` brings
back to the same value. NaN, infinities and `-0.0` are jrt's variables (§6.1).

**Conversions of constants.** Go rejects a conversion of a constant its target type cannot
represent (`uint32(-8)` is a compile error, "constant -8 overflows uint32"), where Java would
convert the value. So when j2g itself puts a conversion around an operand that is a constant (the
`uint32` of `>>>` on `-8`, the `float64` of a product of constants the analyzer did not fold), it
writes the converted value instead (`4294967288`). The prototype of §15 met this case.

### 7.5 Strings

- **`jrt.String`** is hand-written (D4): `(struct jrt/Object ^{:tag (slice uint16)} value ^int32
  hash)`, immutable, final (`*jrt.String`), with Java's `String` API as the manifest declares it
  (`length`, `charAt`, `hashCode` as `s[0]*31^(n-1) + ...`, `compareTo` by UTF-16 code units,
  `equals`, `substring`, case mapping through the translated `Character` ...). A string of up
  to 108 code units is one Go object, its units after the header (`unsafe.Slice` over a
  trailing array, the length rounded up to Go's size classes); `new StringBuilder()` holds its
  first 16 units in itself (amendment O2, accepted 2026-10-10).
- **Literals** are interned: every string literal (and folded constant string) of a package is
  a variable of the package's pool `j2g_strings.go`, `Lit_<n>`, initialized at Go package
  initialization by `jrt.Intern` from a Go string literal (or, when the Java string has unpaired
  surrogates, which UTF-8 cannot hold, from a `uint16` slice). `jrt.Intern` keeps one global
  table, so equal literals of all classes are one object, and `String.intern` uses it too.
- **`java-str`** is `(jrt/Concat p1 ... pn)`, each operand converted to `*jrt.String` by its
  static type as JLS 5.1.11 says: `(jrt/StrOfInt i)` (`byte`, `short`, `int`), `StrOfLong`,
  `StrOfChar`, `StrOfBool`, `StrOfFloat` and `StrOfDouble` (Java's `Float.toString` and
  `Double.toString`, translated from `jdk.internal.math`), and for references
  `(jrt/StrOfObj x)`: `"null"` for `nil`, else `toString()` (`"null"` again if that returns
  `null`). Each operand is converted as soon as it is evaluated, left to right, which is javac's
  order since JDK 19 (JDK-8273914). Constant operands are already folded into literals by the
  analyzer.
- **`switch` on a string** follows javac's two steps: `(switch (.HashCode__I s) (case [h1] (when
  (.Equals_O__Z s Lit_1) (set! k 0))) ...)` with the Java hash codes of the labels as constants,
  then a `switch` on `k` holding the arms. A `nil` selector throws `NullPointerException`
  through the call.
- The host's text (files, standard streams, Go strings in jrt's internals) is converted at the
  boundary: UTF-8 Go strings to and from UTF-16 by jrt's charset classes.

### 7.6 Members, calls, boxing

- **Field access**: `(.-F_f x)` for a pointer Go type; `(.-F_f (.Self_C x))` for a class
  interface; `(.-F_f t)` for the class's own fields. Volatile fields are §8.2's.
- **Calls**: `(.M_..._R x args)` on the receiver's Go type (a leaf's pointer, a class's or an
  interface's Go interface): the analyzer's call names the static type of the receiver as its
  owner, so the receiver has a Go type with the method, except for `Object`'s own methods on an
  `Object`-typed receiver, which are jrt's helpers (§5.8). A call on a leaf class's pointer is a
  direct call.
- **Overloads** are the analyzer's choice, recorded on the node; j2g only names the chosen
  method. Signature polymorphic calls (`MethodHandle.invoke`) are out of scope (§12).
- **Variable arity**: the analyzer packs the array; it is an ordinary argument.
- **Boxing and unboxing** are the analyzer's `valueOf` and `xxxValue` calls, translated like any
  call: `Integer.valueOf` is jdk26u's, with its cache of -128 to 127, so `(identical?
  (Integer/valueOf 5) (Integer/valueOf 5))` is true and `(identical? (Integer/valueOf 500)
  (Integer/valueOf 500))` false, as on the JVM. Unboxing `nil` throws through the method call.
- **Class literals** are `C_class`; `Integer/TYPE` and the other primitive classes are jrt's.

### 7.7 Control flow

- **`if`** in statement context is Go's `if`/`when`; in assign or return context each branch
  assigns or returns. `cond` is an `else if` chain. Tests are Java booleans (the analyzer has
  converted Clojure truth on references to `nil` checks, and `Boolean` tests to
  `booleanValue`).
- **`loop`/`recur`** (and `while`, `dotimes`, which the analyzer expands into loops): the loop's
  bindings are Go variables declared, in a block of their own (`(do (let ...))`, so that they do
  not collide with later declarations of the Go block), before a labeled `(while true ...)`; the
  body is translated in a loop context where a tail `recur` assigns the new values (one parallel
  `(set! (values a b) (values ...))`, temporaries per §7.2) and continues, and any other tail
  value is assigned to the loop's result variable (when the loop has a value) followed by
  `(break :L)`:

  ```clojure
  ;; (loop [^int i 0] (when (< i n) (f i) (recur (unchecked-inc-int i))))
  (do
    (let [^int32 i 0]
      (label :L1
        (while true
          (when (< i n)
            (f i)
            (set! i (+ i 1))
            (continue :L1))
          (break :L1)))))
  ```

  gc compiles this as the obvious loop. `(continue args)` and `(continue :L args)` from any
  position assign and continue the targeted loop's label.
- **`for-each`** over an array is an index loop over a copy of the array reference and its
  length; over an `Iterable`, `(.Iterator__Iterator xs)` with `HasNext__Z` and `Next__O`, the
  element cast to the binding's type as the analyzer says. A loop without jumps out of its body
  is a plain `(while cond ...)` without label (§15.1).
- **`label`, `break`** on a non-loop form: `(label :L (switch (default ...)))`, a labeled
  `switch` with only a `default` clause, which `(break :L)` leaves; an unlabeled `continue`
  inside still reaches the enclosing loop (j2g labels every jump anyway). A labeled form with a
  value assigns its result variable before `(break :L)`.
- **`return`** is Go's `return`, with the method's result converted (§5.6), except inside a `try`
  body (§7.9).
- Forms that do not complete (classes/SPEC.md §5.7) end their Go statement list; where Go
  requires a terminating statement (a function with results ending in a loop), j2g adds
  `(panic "unreachable")`, which gc's termination analysis accepts.

### 7.8 `switch` and patterns

- On `int`-like selectors, `(switch sel (case [1 2] ...) (default ...))`: Go's `switch` on
  constants, with each arm complete (Java forms switches do not fall through; Go's do not
  either without `fallthrough`). The analyzer's folded labels are the case constants.
- On strings: §7.5. On enums: `(switch (.-F_ordinal e) ...)` (through `(.Self_Enum e)` when
  the enum has constant bodies and so is an interface type), with the constants'
  ordinals (whether javac would use a `$SwitchMap$` holder does not matter here: the ordinals of
  the closed world are known); `nil` throws `NullPointerException`.
- **Patterns** (`[^T x]`, record patterns, guards) and `nil` labels: when every label is a type
  pattern without guard and no type is an interface a dynamic object may implement, a Go
  `type-switch` (`(case [nil] ...)` for the `nil` label; the first matching case wins, as Java's
  dominance order guarantees); otherwise an `if` chain of `T_InstanceOf` tests, binding the cast
  values, with the guards, and record components read through their accessors (an exception
  from one wrapped in `MatchException`, as javac does). `if-instance` and `when-instance` are the
  one-pattern case.
- **The `if` chain as built** (amendment W2, accepted 2026-10-09) is in a labeled block,
  `(label :L (switch (default ...)))`: an arm whose pattern and guard match runs its body and
  leaves the block (`(break :L)`); a failed guard falls through to the next arm. (Repeating the
  later arms under each guard grew exponentially with the guards.) A record component is read
  from its field when the accessor is the derived one (a record is final, so the derived
  accessor can neither be overridden nor throw); a declared accessor is called in a function
  literal that catches, and its exception `t` is thrown as `new MatchException(t.toString(),
  t)`, as javac's code does. `MatchException` is a translated class when the closure has its
  source, else a jrt stand-in (§4.3).
- Exhaustive switches carry the converter's explicit `MatchException` default (classes/SPEC.md
  §5.8).

An enum `switch` whose enum class is outside the closed world switches on an operation-level
stub (`J2g_Missing[int32]`), its arms kept for Go's flow analysis (amendment JC2, accepted
2026-10-10).

### 7.9 Exceptions

#### 7.9.1 Throwing

Exceptions are Go panics whose value is the Java exception object (a `jrt.Throwable_I`).
`(throw e)` is `(panic (jrt/Thrown e))`: `jrt.Thrown` returns `e`, or a new
`NullPointerException` when `e` is `nil`, and the `panic` is written by j2g itself because a
call of `panic` is a terminating statement for Go (a method with results may end in a `throw`)
while a call of a jrt function that panics is not. The stack trace is captured when the
`Throwable` is constructed (`fillInStackTrace`, §7.9.6), not when it is thrown, as in Java;
rethrowing keeps it.

#### 7.9.2 `try` and `catch`

A Go `recover` only stops a panic in a deferred function, and a recovered panic resumes at the
return of the function that deferred, so a `try` body must be a function of its own. j2g writes
it as a **function literal called in place** (it does not escape, so its captured variables
stay where they are), and runs the handlers **after** it returns, in the enclosing function:

```clojure
;; (try body (catch IOException e h1) (catch Throwable e h2))     in statement context
(let [exc ((fn [] :results [^jrt/Throwable_I exc]
             (defer (jrt/Catch (addr exc)))
             <body>
             (return)))]
  (when (!= exc nil)
    (cond
      (jrt/IOException_InstanceOf exc) (let [e (jrt/IOException_Cast exc)] <h1>)
      :else (let [e exc] <h2>))))       ; without a catch of Throwable: :else (panic exc)
```

- `jrt.Catch(&exc)` is the deferred function: it calls `recover` itself (Go requires the call to
  be in the deferred function), stores a Java exception into `exc`, converts a Go run-time error
  into its Java exception first (§7.9.5), and re-panics anything else (a bug in jrt). A body
  that completes normally leaves `exc` `nil`.
- The handlers are tested in order with `T_InstanceOf`; a multi-catch `(catch [A B] e ...)`
  tests both; with no matching handler, `(panic exc)` rethrows the same object.
- Handlers run in the enclosing function, so a `return`, `break` or `continue` in a handler is
  an ordinary Go statement.
- A `try` with nothing to catch (no clause naming a class of the closed world, no
  normal-completion code) has no literal of its own: its body is translated in place, inside
  the `finally`'s literal when there is one (§7.9.4), else into the enclosing block (amendment
  O6, accepted 2026-10-10; an entered literal costs about 7.5 ns, §13.3).

#### 7.9.3 Control transfers out of a `try` body

A `return`, `break`, `continue` or `recur` inside the body leaves the function literal, so it
becomes a **control code**: the literal's results are `ctl int32`, the value `rv` (when needed)
and `exc`; each exit sets `ctl` (0 normal completion, 1 return, 2 + k the k-th jump target
outside) and returns; after the call, a `switch` on `ctl` performs the transfer in the
enclosing function (`(return rv)`, `(break :L)`, `(continue :L)`). A `try` body without such
exits has only `exc` (and `rv` if it has a value), as in the example. A `try` in expression
position has a value: `rv`, or the handler's.

#### 7.9.4 `finally`

```clojure
;; (try body (catch E e h) (finally f))
(let [(values ctl rv exc) ((fn [] :results [^int32 ctl ^T rv ^jrt/Throwable_I exc]
                             (defer (jrt/Catch (addr exc)))
                             <the try and its handlers, as in §7.9.2, with control codes>))]
  <f>                                   ; the finally code, in the enclosing function
  (when (!= exc nil) (panic exc))       ; an exception from the body or a handler
  (switch ctl ...))                     ; then the pending transfer
```

The body and its handlers run in a function literal whose own `jrt.Catch` takes whatever
escapes them; the `finally` code runs once, on every path, in the enclosing function; then the
pending exception is rethrown or the pending transfer performed. A `return`, `break` or `throw`
inside the `finally` code takes effect before and so discards the pending one, as in Java.

A `recur` (a `continue` of a `for` loop) out of the `try` brings the loop's variables' next values. They are part of the pending
transfer: when the `finally` code of a `try` it leaves reads one of the variables (`finally-reads?`), the values wait in temporaries
declared beside the loop's variables and are assigned where the transfer is performed, after every `finally` (JLS 14.20.2; until
2026-12-22 they were assigned at the jump, and `for (int i = 0; i < 3; i++) try { continue; } finally { print(i); }` printed
the next iteration's `i`). Without such a read they are assigned at the jump: nothing can tell.
`with-resources` arrives from the analyzer already desugared into `try`, `catch Throwable`,
`addSuppressed` and `close` (javac's pattern), and `:normal-finally` (code run only on normal
completion) is translated in the same position as `finally`, without the rethrow path.

#### 7.9.5 Implicit exceptions

| Java's check | in Go | becomes |
|---|---|---|
| call, field or array access on `null` | the run-time panic "invalid memory address or nil pointer dereference", or j2g's receiver check (§5.6) | `NullPointerException` |
| array index out of bounds | "index out of range [i] with length n" | `ArrayIndexOutOfBoundsException("Index i out of bounds for length n")` |
| integer division or remainder by zero | "integer divide by zero" | `ArithmeticException("/ by zero")` |
| negative array size | jrt's array constructors check | `NegativeArraySizeException("-1")` |
| failed `checkcast` | `T_Cast` checks | `ClassCastException` |
| array store | `RefArray.Store` checks | `ArrayStoreException` |
| `String` index | jrt's `String` checks | `StringIndexOutOfBoundsException` |

`jrt.Catch` recognizes Go's `runtime.Error` values and builds the Java exception; its stack
trace is taken at that point, which lies inside the frame that failed. (Correction,
2026-10-08, to follow jrt: the index and length of an out-of-range index are read from the
fields `x` and `y` of the runtime's `boundsError` by reflection, not parsed from the message.) Go's fatal errors (stack
overflow, out of memory, concurrent map writes in jrt) cannot be recovered (V1, V2).

**The message of an implicit `NullPointerException` is null** (amendment J6, accepted
2026-10-08; V11): the JVM's helpful messages (JEP 358: `Cannot invoke "..." because "..." is
null`) are not reproduced, as on a JVM run with `-XX:-ShowCodeDetailsInExceptionMessages`, and
the native `NullPointerException.getExtendedNPEMessage` (§9.1) returns null. The oracle's
cases that record helpful messages ([ORACLE.md](ORACLE.md)) are accepted mismatches, compared
as the bare class. Reproducing them would need j2g to pass the failing expression's text to
each check; j2g may generate them later.

#### 7.9.6 Stack traces, chaining, uncaught exceptions

- `Throwable` is jrt's (shim), with Java's API: cause, `initCause`, suppressed exceptions,
  `getStackTrace`, `printStackTrace`. Its constructor captures the program counters with
  `runtime.Callers` (about 240 ns, §13.3); `getStackTrace` maps them to `StackTraceElement`s
  through a table j2g generates (Go function name → declaring class, method name), with the file
  and line of the Java forms (§4.3). Frames of forwarders, function literals of `try` bodies and
  jrt's machinery are elided; frames of the evaluator show its Java methods, and the evaluated
  Clojure code's own frames come from the evaluator's frame chain (§10.7).
- **The frame table** (amendment J4, accepted 2026-10-08). j2g writes a file `j2g_frames.go`
  per package whose `init` calls `(jrt/RegisterFrames (lit (slice jrt/FrameInfo) ...))`, each
  entry `{Go, Class, Method, Flags}`: `Go` is the function's name as `runtime.Frame.Function`
  gives it, `Class` and `Method` the Java names, and the flag `jrt.FrameElide` hides the frame.
  Frames without an entry go to jrt's **demangler**, which reads §4.4's names (`(*T).M_..._R`,
  `T_m...`, `Impl_`, `Ctor` shown as `<init>`, `_New` elided as an allocation function,
  `_clinit` as `<clinit>`). So j2g registers only what the names cannot express: lambdas
  (`lambda$m$0`), methods whose Java name contains `_`, and frames to elide. A function literal
  without an entry stands for its function (a `try` body), whose own frame below it is
  dropped. jrt also drops, in a trace, a lambda's adapter (`F$$Lambda`: a hidden class's frame on the JVM, which StackWalker
  alone shows, when asked; java-probes-1230), a forwarder (its callee is `Impl_` of its own name), the frames
  before the last `runtime.gopanic` (an exception built in `Catch` for a run-time error starts
  at the failing frame), and at the top `fillInStackTrace` and the constructors of `Throwable`
  classes, as HotSpot does.
- **Lines** (amendment W1, accepted 2026-10-09). The frame table stays as J4 has it, names
  only: a `StackTraceElement`'s file and line are gc's, from the `--line-file` build's line
  tables (§4.3), so an element of translated code names its Java forms file and line. A
  function literal nested in a function literal (`f.func1.1`) stands for its function as
  `f.func1` does. A statement has its own line, and so have a lambda's expression and a constructor's call of another
  (`code.ae`'s `on-line`, java-reds-1230; until then the line of the statement or the member around them), as in javac's
  line table. jrt's translated classes are named by their Go file
  (`java_util_HashMap.ae`, not `HashMap.java`), and a member a variant replaces shows the
  variant file's line under its class's file.
- An exception that leaves a thread's `run` (or `main`) is handed to the thread's uncaught
  exception handler, else the default one, else printed as the JVM prints it (`Exception in
  thread "main" ...`, `jrt.Uncaught`) by jrt's thread entry; for `main`, `jrt.RunMain` then
  makes the program's status 1 (§8.4, §10.6). In an j2g program, `printStackTrace()` and the
  uncaught exceptions print through `System.err`, as the JVM's do (jrt's `StderrPrint`, which
  j2g's support redirects; the host's stream while `System.err` is null: amendment K2, §11). The
  redirection is in an `init` of `j2g_support.go`, and Go runs a package's `init`s in the files' order:
  no `init` of jrt's may set `StderrPrint` (one of `system.go`'s did until java-main-aot-1225, and
  `System.setErr` moved no stack trace; `bin/j2g-unit`'s `test-launch`). As in jdk26u's `ThreadGroup.uncaughtException` and
  `Throwable.printStackTrace()`, the heading is printed, then `e.printStackTrace(System.err)` is called
  (`jrt.PrintStackTraceErr`, which the same `init` sets to `J2g_PrintStackTraceStream` on `System.err`): a class's own
  `printStackTrace(PrintStream)` answers it (java-throwable-1225; until then the trace was printed past it, and a call on a
  `Throwable` did not reach it either). `jrt.PrintTrace` is Throwable's own body, a `println` a line: `toString`,
  `getMessage`, `getLocalizedMessage` and `getCause` are the exception's own, a cause's and a suppressed one's too,
  `getStackTrace` is not asked (jdk26u reads `getOurStackTrace`), and what one of them throws leaves the lines before it.
- The Go function `main.main`, which stands under every frame of the thread `main`, is elided
  (java-main-aot-1225): Java shows no frame below the program's own `main`.

### 7.10 Monitors in code

`(locking x body)` and `^:synchronized` methods are in §8.1, with the memory model.

### 7.11 Lambdas and method references

- For each functional interface `F` the closed world uses as a lambda's or method reference's
  target, j2g generates an **adapter** class `F_Fn`: a struct with the header and `Fn`, a Go
  function of the erased SAM signature; it implements `F` (its marker, its SAM method calling
  `Fn`, forwarders for `F`'s default methods) and has a `Class` named `F$$Lambda`. One adapter
  serves all lambdas of `F` (V4).
- `(lambda F params body)` is `(addr (lit F_Fn :Fn (fn ... )))`: a Go function literal over the
  erased signature, whose parameters are cast to the lambda's instantiated types (as
  `LambdaMetafactory` does) and whose result is converted to the erased return type. The literal
  captures what the lambda captures: the enclosing method's `this` and `t`, and effectively
  final locals (§7.3). `(return v)` inside returns from the literal.
- `(method-ref F ...)`: a static method reference is a literal calling the function; a bound
  receiver (`expr::m`) is evaluated once and null-checked (`Objects.requireNonNull`, as javac)
  before the literal captures it, and a bound reference to a private method of a non-leaf class
  calls its `Impl_` with the receiver's struct and the receiver, as an invocation of it does
  (amendment PR7, accepted 2026-10-10); an unbound one takes the receiver from the first argument;
  `C/new` allocates; the analyzer's lambda form of array constructor references is a lambda.
- Marker interfaces of intersection targets (`(& Comparator Serializable)`, javac's
  `(Comparator<T> & Serializable)`) give the lambda an adapter of its own, `F_Fn_M1_..._Mn`,
  registered as `F$$Lambda$M1...`, that also implements the markers in the world which `F` does
  not already extend (Serializable when the target is serializable, then the others, sorted), as
  `altMetafactory` makes the lambda's class implement them; javac's cast to `Serializable`
  after such a lambda then succeeds (`Comparator.comparing`, `thenComparing`,
  `Map.Entry.comparingByKey`) (amendment JB5, accepted 2026-10-10). Serializability itself is
  cut (§12); since JCS169 (a) a serializable lambda is made by its site's factory of its captured values and its
  adapter's `writeReplace` answers a `SerializedLambda` (`arbace.j2g.code/serial-lambda-val`). Since java-probes-1230 the
  site is made and registered by a function of the package, `C_serialSiteK`, which the code calls and which gives the factory;
  `C_serialSites` initializes C and calls each, and the package's `init` hands it to jrt (`RegisterSerialSites`), so that
  `SerialLambdas.deserialize` finds a site whose code has not run, as the JVM finds `$deserializeLambda$` (JCS242 (a)).
- `FromFn` in the functional interface's class (§5.11) wraps an `IFn` into the adapter, `Fn`
  calling `invoke`: that is how jrt's `Reflector` support adapts a Clojure function passed where
  a functional interface is expected, without `java.lang.reflect.Proxy` (cut).
  `Proxy.newProxyInstance` throws `UnsupportedOperationException` (since JCS170 (a) it makes a class over `Dyn`,
  §12's amendment, but `Reflector` keeps the adapters); the `Reflector` variant's
  `boxArg` calls `jrt.AdaptFn(paramType, arg)`, which is the interface's `FromFn`. j2g therefore
  generates the adapter and sets `FromFn` for every interface `Compiler.FISupport` may adapt,
  the `@FunctionalInterface` ones, whether or not a lambda targets it, and
  `Class.isAnnotationPresent(FunctionalInterface)` answers `FromFn != nil` (amendment R13,
  accepted 2026-10-08).
- **`FromFn` is written in `arbace/lang`** (amendment E5, accepted 2026-10-09), in the
  generated `j2g_fromfn.go`, since it calls `IFn` and `RT`, which jrt cannot name. Its `init`
  sets `FromFn` of every `@FunctionalInterface` interface translated, jrt's included (the
  annotation of a class with Java forms is read from its declaration, §4.1). The adapter
  behaves as the JVM's `Reflector` proxy does: the arguments boxed, the fn called with
  `applyTo`, the result converted as `Reflector.coerceAdapterReturn` converts it; an array
  result is checked against the return type's array class, as `Dyn`'s results are (amendment
  JB3, accepted 2026-10-10). Reachability
  treats these interfaces as lambda targets (their adapters and default methods are reached).
- **`:fi-adapter`** (the analyzer's conversion of a Clojure `fn` to a functional interface
  inside class bodies) is the interface's adapter whose `Fn` calls the `FnInvokers` invoker the
  analyzer chose (amendment E5).

### 7.12 Nested, inner, local and anonymous classes

- Every nested class is a class of its own (§4.4 names). Static nested classes need nothing
  more.
- **Inner, local and anonymous classes** get the fields the analyzer derives: the outer instance
  `this$0` (Go `F_this_0`, of the outer class's Go type) and the captured locals `val$x`
  (`F_val_x`), passed to the constructor in the analyzer's order (javac's, `ctor-real-desc`) and
  stored before the superclass constructor call. `Outer/this` reads `F_this_0` (a chain of them
  for deeper nesting, as the analyzer's `:this-path` says); `Outer/super` calls the outer
  class's implementation through it; the converter's `this1` receivers are the outer instance
  itself.
- `(Inner. args)` in an instance context passes `this` as the outer instance; `(.new o Inner
  args)` passes `o` after its null check.
- An anonymous class's constructor passes its arguments to the superclass's constructor, as
  the analyzer derives it. `anon` and `letclass` expressions are allocations of these classes.

### 7.13 Enums, records, assertions, initializers

- **Enums** extend jrt's `Enum` (shim: `F_name`, `F_ordinal`, the final methods). The constants
  are static fields set by the class initialization in order; `values()` clones `$VALUES`;
  `valueOf(String)` searches the constants (the analyzer derives both members; j2g writes their
  bodies as `arbace.classes.emit` did, on `arbace-for-java-26`). A constant with a body is an
  anonymous subclass, which makes the enum non-leaf. `Enum`'s promotable methods (§5.4, §9.1) are
  `name`, `ordinal`, `hashCode` and `equals`; `clone` is `Impl_Clone__O` (final, throwing
  `CloneNotSupportedException` without a message, as `Enum.clone` does), to which every enum
  class's `Clone__O` forwards (amendment J10, accepted 2026-10-08).
- **Records** extend jrt's `Record`. Their fields, accessors and canonical constructor come from
  the analyzer; `toString`, `hashCode` and `equals`, which javac links to
  `ObjectMethods.bootstrap`, are generated as `java.lang.runtime.ObjectMethods` computes them in
  jdk26u (`Name[a=1, b=x]`; `31 * h + hash(c)` over the components in order; component-wise
  equality from the last component to the first, `==` for primitives as `Float.compare`/`Double.compare`
  and `ObjectMethods.eq` for references). They are derived members written in Go (amendment C7, accepted 2026-10-09):
  `toString` is `Name[c1=v1, c2=v2]` (the simple name, each component through `StrOf*`),
  `hashCode` is `31 * h + hash(c)` from 0, a component's hash its wrapper's `hashCode` for a
  primitive (over `J2g_FloatBits` and `J2g_DoubleBits`, `floatToIntBits` and
  `doubleToLongBits`, for the floating ones) and `J2g_ObjHash` (`Objects.hashCode`) for a
  reference, and `equals` is identity, or the same class (`getClass`) and every component
  equal, the last component first (`makeEquals`' guards nest from the first outward; the control
  `FxComponentsFirst` of `bin/j2g-check order`): `==`, on those bits for the floating ones, and
  `J2g_ObjEquals` (`ObjectMethods.eq`: a null equal to a null alone, another's `equals` called, on
  itself too; not `Objects.equals`, java-records-1224) for references. The helpers are j2g's, in jrt's `j2g_support.go` (§11).
- **`java-assert`**: each top-level class has `C_assertionsDisabled` (`true` unless jrt's
  configuration enables assertions for it, as `-ea` does); a failed assertion throws
  `AssertionError` with the analyzer's constructor overload.
- **Instance initializers and field initializers** are already folded into the constructors by
  the analyzer (§5.2); static ones into the class initializer (§6.2).
- **Interfaces' static fields** and nested classes of interfaces are ordinary statics and classes.

### 7.14 Clojure inside class bodies

Class bodies may use Clojure outside the Java subset (classes/SPEC.md §5.13): vars, keywords,
`fn`. The analyzer lowers these into Java: constants in synthetic static fields (initialized in
the class initialization), `fn` into anonymous `AFunction` classes, var calls into
`Var.getRawRoot().invoke(...)`. j2g translates the result like any other code. Calls the
analyzer leaves reflective (`Reflector.invokeInstanceMethod`) go through jrt's reflection at run
time, as on the JVM.

## 8. Concurrency and the memory model

### 8.1 Monitors

- Every object can be locked. The **lock state lives in the header word** (§5.2): unlocked; a
  **thin lock** holding the owner's thread number and a recursion count, taken and released by
  compare-and-swap; or **inflated**, an index into jrt's monitor table, where a
  `jrt.Monitor` (a `sync.Mutex`, the owner, the count and a condition queue for `wait`/`notify`)
  lives while contended or waited on. jrt inflates on contention and on `wait`, and deflates when
  the monitor is free with no waiters. Uncontended locking costs one compare-and-swap (about
  5 ns, as `sync.Mutex`, §13.4) and the current thread's number (3.7 ns through the slot, §8.4):
  monitors are reentrant, so they need the owner's identity, which `sync.Mutex` has not.
  Measured, an uncontended `MonitorEnter` and `MonitorExit` cost about 14 ns, not the estimated
  10: two reads of the thread's number and two compare-and-swaps, since the exit must CAS too
  (another thread may inflate the word or set the identity hash meanwhile) (amendment T16,
  accepted 2026-10-08; V13).
- **The header word** (amendment J7, accepted 2026-10-08): the low 32 bits hold the identity
  hash, the high 32 bits the lock word, which is unlocked (0), **thin** (state 1, an 8-bit
  recursion count and a 22-bit owner thread number) or **inflated** (state 2, a 30-bit index
  into jrt's monitor table). jrt inflates on contention, on recursion beyond 255, on `wait`, and
  when the owner's number does not fit 22 bits; jrt recycles thread numbers (§8.4), so that last
  case does not arise in practice. The identity hash is kept through inflation and deflation.
- **`MonitorEnter` and `MonitorExit` require a Java object**: they take the header by address
  (the `any`'s data word: every Java object begins with its header), with no assertion to
  `jrt.Object_I`; j2g's output passes only Java objects (amendment T16, accepted 2026-10-08).
- `(locking x body)` is `(jrt/MonitorEnter x)` (which throws `NullPointerException` on `nil`)
  followed by the body in a function literal with `(defer (jrt/MonitorExit x))`, with control
  codes as for `try` (§7.9.3): the monitor is released on every exit, exceptions included.
- A `^:synchronized` method begins with `(jrt/MonitorEnter this)` (`C_class` for a static one)
  and `(defer (jrt/MonitorExit this))`: Go's open-coded defers make this cheap, and they run on
  panics.
- `wait`, `notify` and `notifyAll` are `jrt.Wait(x)`, `jrt.Notify(x)`, `jrt.NotifyAll(x)`, with
  `IllegalMonitorStateException` when the current thread does not own the monitor; the timed
  `wait` is `jrt.WaitTimeout`, and `jrt.HoldsLock(x)` tells whether the current thread owns the
  monitor (§11).

### 8.2 `volatile`

Java's `volatile` reads and writes are sequentially consistent; Go's `sync/atomic` operations
are too ("all the atomic operations executed in a program behave as though executed in some
sequentially consistent order", Go memory model). So a volatile field's Go type is an atomic
one, and every access is an atomic load or store:

| volatile field type | Go field type |
|---|---|
| `boolean`, `int`, `long` | `atomic.Bool`, `atomic.Int32`, `atomic.Int64` |
| `byte`, `short`, `char`, `float`, `double` | `atomic.Int32`, `atomic.Uint32` or `atomic.Uint64` holding the value (bits for floats) |
| a pointer Go type (leaf class, `String`, array) | `atomic.Pointer[T]` |
| an interface Go type (`any`, `C_I`, `J`) | `jrt.Volatile[T]`: an `atomic.Pointer` to a boxed copy of the two-word value; a store allocates (16 bytes), a load is an atomic load and a copy |

Volatile statics likewise. jrt's atomics (`AtomicInteger`, `AtomicReference` ...) and the
`Unsafe` subset are built the same way.

### 8.3 Data races and two-word references

A Java program may race on a plain field and still be memory-safe: a reference is one word and
reads see some written value. A Go interface value is two words (type and data), and a racing
read can combine the two halves of different writes, which breaks memory safety. Pointers,
`int32`, `int64` and smaller are single words on amd64 and arm64, so the risk is limited to
**non-volatile fields of interface Go type written after construction without a lock**.

- j2g lists those fields per class (a report, not an error): a non-final, non-volatile field of
  interface Go type assigned outside constructors and not inside a `synchronized` method or
  `locking` on `this`. Most of Clojure's racy idioms cache single-word values (`_hash`,
  `_hasheq`, `Keyword._str` as `*jrt.String`).
- jrt's and Arbace's tests run under Go's race detector (`-race`), which reports such races.
- A field found racing becomes volatile in a variant (§4.6), or jrt.Volatile directly (§16 Q10).
  So made: `AbstractQueuedSynchronizer`'s `Node.waiter` and
  `AbstractOwnableSynchronizer.exclusiveOwnerThread`, two-word fields other threads read, when
  the synchronizer was translated (amendment JC6, accepted 2026-10-10; §8.4).
- **As built** (amendment W5, accepted 2026-10-09). j2g records every store into a candidate
  field as defined above (outside its class's constructors and static initializer; a lambda's
  body starts a context of its own, outside any lock) and lists them in `report.edn`
  `:race-candidates`, by class, with the writing methods (67 fields in 36 classes for the
  check's world: the JDK collections' caches and iterators, `Compiler`'s expression builders,
  `LazySeq` and `Delay` fields written under a `ReentrantLock`, which the report cannot see).
  `bin/j2g-race` builds a program of threads sharing translated objects as Clojure's runtime
  shares them (hash caches, `Symbol` and `Keyword` interning, `Namespace.findOrCreate`, an
  `Atom`'s compare-and-set, `RT.nextID`; `test/j2g/race`) with `-race`, and summarizes the
  reports; it also runs a given j2g program so. `-race` needs cgo, which the race build alone
  turns on (it works on Alpine's musl). Found: races on the `int32` hash caches only, one-word
  races Java allows; none on a two-word field.

**Final fields.** Java guarantees that an object's final fields are seen initialized by any
thread that obtains a reference to it, even through a race. Go makes no such promise for racy
publication (and arm64 reorders stores). Arbace publishes shared objects through atoms, refs,
vars and agents (atomic operations, which publish everything written before them in Go too), so
this only matters for racy publication, which the race detector also finds.

**A compiled package's literals and code classes** (quick-start-0101; by theory, not met) are written once, at the package's
first use (§5.11), no longer before `main`. The thread that looks a class of the package up by name sees them, and so does each
thread that gets a class, a fn or any object of it with an order between the two: a var, an atom, a volatile field, a lock, a
thread's start, `Class.forName`. Promised is that and no more: a thread that gets such an object through a data race may, on
arm64, find a literal still nil, as it may the object's final fields. (A read made safe would cost each use of a literal an
atomic load or a check; not taken. A decision, not ruled.)

### 8.4 Threads and thread identity

- `java.lang.Thread` is jrt's (shim). `start` runs `run` in a new goroutine, which first sets the
  goroutine-local slot (§9.3) to its `Thread`. `currentThread()` reads the slot; a goroutine jrt
  did not start (Go's own) gets a `Thread` created on first use. `join`, `sleep`, `interrupt`,
  `isAlive` are implemented over channels and `time`.
- **The threads API** (amendment T13, accepted 2026-10-08):
  - `jrt.CurrentThread() *jrt.Thread` returns the current thread's struct (3.4 ns);
    `Thread_CurrentThread__Thread()` is Java's `currentThread()`, returning `Thread_I` (`Thread`
    is non-leaf: `ForkJoinWorkerThread` extends it).
  - `jrt.RunMain(run func()) int` runs the program's main as the JVM does (§10.6): the calling
    goroutine becomes the thread `main`; an uncaught exception is reported (§7.9.6) and makes
    the status 1; then the thread `main` ends (a `join` of it returns) and the goroutine goes on as the
    thread `DestroyJavaVM`; it waits for the non-daemon threads (`jrt.WaitNonDaemon()`), runs the
    shutdown hooks as the JVM's `DestroyJavaVM` does (amendment FS5, accepted 2026-10-10:
    before, only `System.exit` ran them, so `deleteOnExit` did not delete at a normal end) and
    returns the status (`System.exit` ends the process before). It also keeps a ticker pending
    for the program's life, so that Go's run time never ends a program whose threads all wait
    forever with "all goroutines are asleep - deadlock!": it waits, as the JVM does
    (amendment JC9, accepted 2026-10-10; JRT-NOTES.md, "Concurrency").
  - `jrt.Go(name, f func()) *jrt.Thread` starts a Go function as a daemon jrt thread;
    `jrt.RunnableOf(f func())` is a `Runnable` of a Go function; `Thread_defaultHandler` holds
    the default uncaught exception handler.
  - **The interrupt status** is a token in a channel of capacity 1: `interrupt` sends it without
    blocking, `isInterrupted` is its length, `Thread.interrupted()` receives it. Every
    interruptible wait (`Object.wait`, `sleep`, `join`, `lockInterruptibly`, `Condition.await`,
    `Future.get`, `CountDownLatch.await`, `ReferenceQueue.remove`) selects on it and consumes it
    when it throws `InterruptedException`, which is Java's "the status is cleared when the
    exception is thrown"; `park` returns on it and leaves it set.
  - **Thread numbers** (the thin lock's owner field, §8.1) are recycled: a jrt thread frees its
    number when its run ends, an adopted goroutine's by a `runtime.AddCleanup` on its `Thread`,
    so numbers stay below the peak count of live threads.
- `ThreadLocal.get` finds the current `Thread` through the slot (3.7 ns, §13.3) and its value in
  the thread's map. `Var`'s dynamic bindings, `LockingTransaction` and `Agent`'s nesting use it.
- **Stopgap**, before the runtime patch was in the build (jrt's phase 1; replaced in phase 2a):
  the goroutine id parsed from `runtime.Stack`'s header, with a `sync.Map` from id to `Thread`
  (about 3 µs per lookup, §13.3), entries removed at a jrt thread's end.
- `CountDownLatch`, `LockSupport`, the locks with `Condition` (`ReentrantLock`,
  `ReentrantReadWriteLock`) and `Semaphore` are jrt's hand-written shims over `sync` and
  goroutines (JAVA-SURFACE.md decision 4; `Semaphore` by amendment Y3, accepted 2026-10-09: the
  full public API with Java's messages, fairness not kept, as for `ReentrantLock`). The executors
  (`ThreadPoolExecutor`, `ScheduledThreadPoolExecutor`, `FutureTask`, `Executors`;
  `ExecutorService` over a stand-in, §4.3) are translated from jdk26u, and jrt's hand-written
  pools are gone (amendment JC5, accepted 2026-10-10; JRT-NOTES.md, "Concurrency").
  `AbstractQueuedSynchronizer` and `AbstractQueuedLongSynchronizer` are translated for the
  executors' workers, `Node.waiter` and `AbstractOwnableSynchronizer.exclusiveOwnerThread`
  volatile by variants (§8.3's cure for a two-word field read by other threads; amendment JC6,
  accepted 2026-10-10: it reverses the earlier "measured and not taken"). `ConcurrentHashMap`,
  the blocking queues and the rest of `java.util.concurrent` are translated, over `Unsafe`'s
  compare-and-set (§9.2) and §8.5's `VarHandle`s. `ThreadLocalRandom` is translated too: jrt's
  `Thread` has the JDK's three random fields as `F_` fields and registers its Go type for
  `Unsafe.objectFieldOffset` (§9.2), and jrt's hand-written probes are gone (amendment JC4,
  accepted 2026-10-10).
- **The fork-join pool** (amendment S5, accepted 2026-10-09; it reverses the cut of
  `ForkJoinPool` under D6, JAVA-SURFACE.md "What the cut leaves out") is jrt's hand-written
  `ForkJoinTask` (non-leaf, §5.3) and `ForkJoinPool` (`forkjoin.ae`), with the JDK's semantics
  but not its work-stealing: a pool of parallelism P runs a task given from outside (`invoke`,
  `execute`, `submit`) in a worker of its own, and a task forked in a worker in a new worker
  while fewer than P − 1 forked tasks run, else in the forking thread at once. Workers are jrt
  threads (goroutines) that know their pool (`inForkJoinPool`, `getPool`), not
  `ForkJoinWorkerThread`s. A task runs once: whoever claims it first (the forked worker,
  `join`, `invoke`) runs it, the others wait for its completion; a task whose `exec` returns
  false (a `CountedCompleter`) is done when completed explicitly, and runs `exec` again when it
  is forked again before then, as the JDK's `doExec` runs any task not done
  (`ArrayPrefixHelpers` reforks a parent to continue its cumulation; amendment JB4, accepted
  2026-10-10). `commonPool` has the
  processors less one. So reducers' `fold` and parallel streams run in parallel. jrt's
  `ForkJoinPool` is an `ExecutorService`, with `ManagedBlocker`, `managedBlock`,
  `asyncCommonPool`, `isQuiescent`, termination and `ForkJoinTask`'s tags; j2g gives it
  `shutdownNow`, `invokeAll` and `invokeAny` through jrt's Java (`out/fjp-support-forms`, §11),
  and `CompletableFuture`'s delays run on jrt's `Delays` threads (amendments JC5, JC7, accepted
  2026-10-10).
- **References** are jrt's: a `WeakReference` holds a `weak.Pointer` to the referent's header
  and its type word, and a `runtime.AddCleanup` on the referent enqueues it on its
  `ReferenceQueue`. A `SoftReference` holds its referent strongly and is cleared only by
  `clear()` (V12).

### 8.5 VarHandles

(Amendment JC1, accepted 2026-10-10; [JRT-NOTES.md](JRT-NOTES.md),
"Concurrency".) `java.lang.invoke` is not in the Go build (§12), but JDK 26's concurrent classes
do their atomic work through `VarHandle`s, and always in one shape: a class makes its handles
once, in its static initializer, into `static final` fields, and uses them only through those
fields, as receivers of the handles' access modes:

```java
private static final VarHandle NEXT;      // in a static initializer:
NEXT = MethodHandles.lookup().findVarHandle(Node.class, "next", Node.class);
private static final VarHandle AA = MethodHandles.arrayElementVarHandle(Object[].class);
...
NEXT.compareAndSet(p, null, newNode)      // javac: invokevirtual VarHandle.compareAndSet
                                          //   (LNode;LNode;LNode;)Z, a polymorphic signature
```

j2g compiles them statically (`arbace.j2g.vh`):

- **The constant handles.** j2g reads every class's static initializer (field initializers
  included) for stores into `static final VarHandle` fields of the class whose value is
  `findVarHandle(C.class, "f", T.class)` on any lookup, `MhUtil.findVarHandle(lookup, "f",
  T.class)` (the class of the code that made the lookup, the initializer's class) or
  `MhUtil.findVarHandle(lookup, C.class, "f", T.class)`, or
  `MethodHandles.arrayElementVarHandle(T[].class)`. The class arguments may be class literals,
  `Integer.TYPE` and its kin, or final locals bound to them; the field `f` must be an instance
  field of `C` or a superclass whose type is `T`, as `findVarHandle` requires. Each such field
  is a **constant handle**: on a field `C.f`, or on the elements of arrays of type `T[]`.
- **The initializers.** The stores of constant handles are dropped with their values (§4.1's
  rule for a static initializer's store into a field of a type outside the world), so the
  lookups never run; `MethodHandles.lookup()` itself, bound to a local before them, is a `nil`
  of no use.
- **The access modes.** A call of an access mode on a constant handle (`get`, `set`,
  `compareAndSet`, `compareAndExchange`, `getAndSet`, `getAndAdd`, `getAndBitwiseOr`/`And`/`Xor`
  and their `Volatile`, `Acquire`, `Release`, `Opaque`, `Plain` and weak variants) is the
  atomic operation on the field of the receiver (the call's first argument) or on the array
  element (the first two). The arguments are converted to the field's (the component's) type
  as the handle converts them (a checked cast when their static type is not assignable), and
  the result to the call's descriptor type (the JVM's `checkcast` after a polymorphic call).
  `VarHandle`'s static fences are `jrt.VhFence()`, an atomic operation.
- **Fields a handle names are volatile in Go.** Their Go type is the volatile representation
  of §8.2 (`atomic.Int32`, `atomic.Pointer[T]`, `jrt.Volatile[T]` ...) whether or not Java
  declares them `volatile`, and every access to them, plain or by the handle, is atomic:
  `ConcurrentSkipListMap`'s `Node.next` and `val` are plain fields the JDK reads plainly and
  writes by its handles; a two-word interface value read while a handle writes it would tear
  (§8.3). Plain accesses become sequentially consistent ones: stronger than Java, correct.
- **The operations**, per volatile representation: `get` is `Load` (narrowing the `int32`
  of a `byte`, `short` or `char`, a float's bits back), `set` is `Store`, `compareAndSet` is
  `CompareAndSwap` (a float's or double's bits compared, as the JVM's handles compare them;
  `Volatile`'s `CompareAndSet`, by identity), `getAndSet` is `Swap`, `getAndBitwiseOr` and
  `And` of an `int` or `long` are the atomic types' `Or` and `And` (Go 1.23); the others are
  jrt's functions: `VhCmpXchg{Int32,Int64,Uint32,Uint64,Bool,Ptr,Vol}`,
  `VhGetAndAdd{Int32,Int64,Float32,Float64}`, `VhGetAndXor{Int32,Int64}`,
  `VhGetAnd{Or,And,Xor}Bool`. Array handles call `Vh{Int,Long,Ref}Array{Get,Set,Cas,CmpXchg,Swap}`
  and, for `int[]` and `long[]`, `...GetAndAdd`, `GetAndOr`, `GetAndAnd`, `GetAndXor`: int
  and long elements by `sync/atomic` on the slice element, reference elements (`any` slots)
  under the striped locks of `Unsafe`'s reference slots (§9.2), with Java's
  `NullPointerException`, `ArrayIndexOutOfBoundsException` and `ArrayStoreException`.
- **Memory order.** Go's atomics are sequentially consistent, so every access mode is the
  volatile one; a weak compare-and-set never fails spuriously. Java allows both.
- **Views of byte arrays** (amendment SC1, accepted 2026-10-10). A constant handle may also be
  `MethodHandles.byteArrayViewVarHandle(int[].class or long[].class, ByteOrder.BIG_ENDIAN or
  LITTLE_ENDIAN)` (or, since F23, `ByteOrder.nativeOrder()`, little-endian on both of the Go build's targets, amd64 and
  arm64: `ChaCha20Cipher.asLongView`), with or without `.withInvokeExactBehavior()`: its plain `get` and `set` are
  jrt's `VhView{Get,Set}{Int,Long}{BE,LE}`, with the view's bounds check and message (the index
  below the array's length less the element's size less one, else
  `ArrayIndexOutOfBoundsException` with that reduced length); its other access modes are
  operation-level stubs. (`sun.security.provider.ByteArrayAccess`, `SHA3`.)
- **Not compiled.** A handle that is not a constant handle (passed around, made outside a
  static initializer, `findStaticVarHandle`), an access mode on
  element types other than `int`, `long` and references, and `getAndAdd` on `boolean` or
  `byte`/`short`/`char` fields are operation-level stubs (§4.1) that name this section.
- **Reachability** (§4.1) follows the access modes into the field's class and the
  arguments' classes, not into `java.lang.invoke`.
- As with `Unsafe` (§9.2), plain reads of an array's reference elements that race with a
  handle's writes of them are two-word races; the JDK's classes access such arrays only through
  their handles (`AtomicReferenceArray`, `Exchanger`'s arena).

**As built: JB4** (queue 620, 2026-12-07; java.base's plan, doc/go/JAVA-BASE-SURVEY.md on the branch `jb0-1207`, §8 and
JBS3 (a), the user's decision of 2026-12-07: VarHandle over jrt's Go atomics, constant handles as above, any other handle a
jrt object). `java.lang.invoke.VarHandle` is a class of the world since JB4, jrt's own Java (`overlay/jdk/java.base`):

- **The classes.** `VarHandle` (abstract: the 31 signature polymorphic access modes as natives that throw
  `UnsupportedOperationException` when called by reflection, as the JDK's; `AccessMode`, `VarHandleDesc`, `varType`,
  `coordinateTypes`, `accessModeType`, `isAccessModeSupported`, `toMethodHandle`, the exact behaviour, `describeConstable`, the
  fences over `Unsafe`'s), `VarHandleImpl` (its kinds: an instance field, a static field, an array's elements, a `byte[]` view
  and a `ByteBuffer` view, each with the JDK's support matrix, checks and exceptions: a `byte[]` view's plain `get` and `set`
  alone, a heap buffer's atomic access an `IllegalStateException`, as the JDK's since JDK 23 (an array's element alignment is
  not promised); the order of the checks JDK 25's, run on the VM's OpenJDK 25.0.5.1), `jdk.internal.jrt.VarHandleMemory`
  (the natives: `go/arbace/jrt/varhandle.ae`, `sync/atomic` on a field's slot by `Unsafe`'s field keys, on an array's or a
  buffer's bytes, word-wide compare-and-swap for 1- and 2-byte variables, a striped lock for a misaligned one), and the rest of the
  package's public types: `ConstantBootstraps` (with jdk26u's `java.lang.NoSuchFieldError`, the error it maps a missing
  field's lookup to, now in the world), `MethodHandleProxies` (over `java.lang.reflect.Proxy`), `SwitchPoint`. `Lookup`'s
  `findVarHandle`, `findStaticVarHandle`, `unreflectVarHandle` (the JDK's access checks) and `MethodHandles`' `arrayElementVarHandle`,
  `byteArrayViewVarHandle`, `byteBufferViewVarHandle`, `varHandleInvoker` and `varHandleExactInvoker` make them.
- **The call.** An access mode called on a handle j2g does not compile statically (above) is `jdk.internal.jrt.VarHandles`'
  `accessR(vh, "mode", R.class, new Class[] {A...}, new Object[] {a...})`, R the call site's return kind, as the interpreter has
  written it since F15 (`arbace.classes.analyze/vh-runtime-access`; `arbace.j2g.reach/vh-runtime?`, scanned in the call's place
  by reach and translated by code.ae): `VarHandle.accessFrom` checks the exact behaviour (`WrongMethodTypeException`) and the mode
  (`UnsupportedOperationException`), then calls the mode's method handle adapted to the call site's type (`asType`'s
  conversions, `ClassCastException`, `WrongMethodTypeException`). Such a handle: one in a local, a parameter or a field that is
  not a constant, a constant of a program's own class in a mode the list above does not compile (`getAndAdd` on a `short`, a
  view's atomic updates), any handle made by `findStaticVarHandle`, `unreflectVarHandle` or `byteBufferViewVarHandle`.
  In the interpreter's code VarHandle's other methods (`varType`, `isAccessModeSupported`, ...) are `VarHandles.call`'s as
  before, their result now cast to the method's return type (a primitive's through its wrapper): a conversion from `Object`
  alone refused both a `boolean` and a `Class` result, so no interpreted class could call them before.
- **The constants stay as they were.** A program's own class's constant handles are still compiled statically in the modes
  above; their static initializers now run (their lookups are real: `MethodHandles.lookup()` is a lookup of the caller's class
  outside the JDK since F15), so the same field also holds the handle, for the other modes. A JDK class's static `VarHandle`
  fields are §8.5's as before (`arbace.j2g.reach/jdk-vh-field?`): their stores are dropped with their values (the JDK's lookups
  are `nil`), reach scans neither, and an access mode on one is compiled statically or is the stub that names this section;
  a program that makes no handle of its own reaches no class of `java.lang.invoke`'s `VarHandle` machinery.
- **The volatile representation** (JBS3 (a): "fields made volatile when a constant string or the program's metadata names
  them"): the instance fields a program's own class names to a finder by constants anywhere in its code (`findVarHandle(C.class,
  "f", T.class)` outside a static initializer's constant, `MhUtil.findVarHandle`, `ConstantBootstraps.fieldVarHandle`) are volatile
  in Go too (`arbace.j2g.vh/runtime-fields`), so that a run-time handle's atomic operation and the class's plain accesses agree.
  A field no constant names (its name computed at run time) keeps its plain representation: a primitive one is still updated
  atomically through its slot (`sync/atomic` on its address), a reference one through `Unsafe`'s reference slots, whose plain
  reads by the class's own code can tear while a handle writes it (§8.3; the report's Lows). An object of a class made at run
  time (the interpreter's, `isDynamic0`) and every static field are reached by reflection under a striped lock.
- **Memory order** as above: every mode is the volatile one, a weak compare-and-set never fails spuriously.
- **The combinators and the loops.** `MethodHandles`' `filterValue`, `filterCoordinates`, `insertCoordinates`,
  `permuteCoordinates`, `collectCoordinates` and `dropCoordinates` make a `VarHandleImpl.Indirect` (jdk26u's
  `IndirectVarHandle`): the target's variable, each access mode's method handle the target's (`toMethodHandle`) adapted by
  `MethodHandles`' combinators, the target's modes; a filter that is a direct handle declaring a checked exception refused,
  any other's checked exception an `IllegalStateException` when thrown, as the JDK's. `loop` (one adapter interpreting the
  clauses), `whileLoop`, `doWhileLoop`, both `countedLoop`s and `iteratedLoop` (built on `loop` as the JDK builds them),
  `tableSwitch` and `dropArgumentsToMatch`. Their checks, their order and their messages are jdk26u's, compared with JDK 25's
  (`test/java/jls/InvokeCombinators.java`).
- **Not built.** `MethodHandleProxies`' default methods (jrt's `Proxy` has no `InvocationHandler.invokeDefault`: an
  `UnsupportedOperationException`) and hidden-class wrappers (the wrapper is a `Proxy` instance); `MethodHandles.classData`
  and `classDataAt` (no hidden classes) and `MemoryLayout.varHandle` (no `java.lang.foreign`) are proposals of the report.
  `BootstrapCallInfo` and `ConstantGroup` are package-private in jdk26u: not API.

## 9. The boundary to jrt

### 9.1 The manifest

`go/arbace/jrt/manifest.edn` (Clojure reader) declares, for each hand-written jrt class, what
the translated code may use, as the analyzer needs it:

```clojure
{java.lang.String
 {:flags #{:public :final}
  :super java.lang.Object
  :interfaces [java.io.Serializable java.lang.Comparable java.lang.CharSequence
               java.lang.constant.Constable java.lang.constant.ConstantDesc]   ; amendment S3
  :members [[:ctor "([C)V" #{:public}]
            [:method "length" "()I" #{:public}]
            [:method "charAt" "(I)C" #{:public}]
            [:method "valueOf" "(Ljava/lang/Object;)Ljava/lang/String;" #{:public :static}]
            [:field "CASE_INSENSITIVE_ORDER" "Ljava/util/Comparator;" #{:public :static :final}]
            ...]
  :promotable #{"hashCode()I" "equals(Ljava/lang/Object;)Z"}}
 ...}
```

- j2g enters these declarations into the class environment; a use of an undeclared member is a
  translation error naming it, so jrt's coverage is checked before anything runs.
- The jrt Go forms must define every declared member under its §4.4 name; the build fails
  otherwise (gc reports the missing identifier), so manifest and implementation cannot drift.
- `:promotable` lists the methods whose implementation needs no dynamic `this` (§5.4), for
  which j2g writes no forwarders in subclasses (`Object`'s `hashCode` and `equals`, `Enum`'s
  `name`, `ordinal`, `hashCode` and `equals`; not `Enum`'s final `clone`, to which enum classes
  forward, §7.13: amendment J10, accepted 2026-10-08).
- A hand-written class declares the JDK's interfaces even when it cannot implement all their
  methods (amendment S3, accepted 2026-10-09): `String` implements `java.lang.constant.Constable`
  and `ConstantDesc` (translated in an j2g program, marker stand-ins in jrt's own build), so that
  `supers` and `ancestors` of `String` and the boxed numbers are the JVM's; `describeConstable`
  is j2g's (§11), and `resolveConstantDesc`, whose parameter is `MethodHandles.Lookup`, does not
  exist in Go.
- **Natives.** A `^:native` method of a translated JDK class is a call of the jrt function
  `C_M..._native`, hand-written; the manifest lists them. The closure has five, in three classes
  (`java-surface.edn`, `:native`): `Double.longBitsToDouble` and `doubleToRawLongBits`,
  `Float.intBitsToFloat` and `floatToRawIntBits`, `NullPointerException.getExtendedNPEMessage`
  (which returns null: §7.9.5, V11). jrt's own Java (§4.1, amendment K1, accepted 2026-10-09)
  adds `jdk.internal.jrt.HostFiles`' natives (`open0`, `read0`, `write0`, `available0`,
  `skip0`, `close0`: the file table over the host, in `go/arbace/jrt/files.ae`), static and
  with primitive and array parameters only, so that jrt builds without the translated types;
  and, with sockets (NT1-NT5, accepted 2026-10-10), `jdk.internal.jrt.HostNet`'s (`listen0`,
  `accept0`, `connect0`, `read0`, `write0`, `available0`, `close0`, `shutdown0`, `address0`,
  `port0`, `setOption0`, `getOption0`, `lookup0`, `reverse0`, `hostName0`, `hasFamily0`: the
  socket table and the name service over §9.4's `NetHost`, in `go/arbace/jrt/net.ae`), the same
  way (`String` parameters too).
  With processes (PR3, accepted 2026-10-10) jrt defines natives of translated classes directly:
  `ProcessEnvironment.environ`, `ProcessHandleImpl`'s `getCurrentPid0`, `isAlive0`,
  `waitForProcessExit0`, `destroy0`, `parent0` and `getProcessPids0`, and the static natives the
  variants add, `ProcessImpl.hostForkAndExec` and `ProcessHandleImpl.Info.hostInfo` (in
  `go/arbace/jrt/process.ae`, over §9.4's `HostProc`), all static over primitives, arrays and
  `String`; the children's pipes are entries of `HostFiles`' table, whose `available` asks a
  file that can tell (a pipe: `FIONREAD`).
- **Natives of `arbace.lang`** (amendments P1 and E6, accepted 2026-10-09). A `^:native` method
  a variant declares (§4.6) is translated the same way, a call of `C_M..._native` with the
  receiver first for an instance method. The function is **jrt's when jrt defines it**: the
  hand-written natives in `go/arbace/jrt/natives.ae` (`Reflector.adaptFn`; `RT$HostWriter`'s
  `hostWrite` and `hostFlush` and `RT$HostReader`'s `hostRead` until amendment K2 removed
  them, §9.4), called qualified, `(jrt/Reflector_AdaptFn_Class_O__O_native c f)`; such a
  native must be static and take and
  return only types jrt can name (jrt cannot import `arbace/lang`). **Otherwise it is in the
  class's own Go package, where j2g writes it**: `Compiler$Dyn`'s `defineClass`, `setMethod`,
  `newInstance`, `getField` and `setField`, in `arbace/lang`'s `j2g_dyn.go` (§5.12). The
  manifest does not list these (it declares jrt's classes). **`arbace.lang.GoInterp`'s natives
  are goi's** (amendment GR1-1, from GOI-SPEC.md S32, 2026-10-17): a call of
  `(goi/GoInterp_M..._native ...)` in the package `arbace/goi`, goi's back end, hand-written Go
  forms that j2g copies into the program as it copies jrt's (`go/arbace/goi.ae`,
  `go/arbace/goi/`); goi imports jrt and std, never `arbace/lang`, so these natives too take and
  return only what jrt can name. `arbace.lang.GoValue`'s `instanceof` is `jrt.IsGoValue` (a
  non-null value that is no Java object: the class of Go values in Arbace, GOI-SPEC.md §5.5).

- **Members the program's support code provides** (amendment TL3, accepted 2026-10-11): a
  method of a hand-written class that j2g writes or forwards in the program counts as jrt's:
  `System.getProperties()` (j2g writes `System_GetProperties__Properties` when `Properties` is
  translated) and `String`'s `chars()` and `codePoints()` (j2g's forwarders to
  `CharSequence`'s default methods) (`arbace.j2g.model/j2g-static?`, `j2g-method?`).
- **Classes that left the manifest.** A hand-written class replaced by jdk26u's or by jrt's own
  Java leaves jrt and the manifest: the locale providers `LocaleProviderAdapter`,
  `LocaleResources` and `ResourceBundleBasedAdapter` (amendment TM4, accepted 2026-10-10, §4.1),
  the executors' pools (JC5, §8.4); jrt's `Locale` and `Locale.Category` stay as stand-ins for
  jrt's own build (TL2, §4.3).

### 9.2 What j2g's output calls

The functions and types of §11, and the hand-written classes through their Java API. The
translated JDK code reaches jrt's edge through 69 boundary classes (JAVA-SURFACE.md, "Boundary";
`String`, `StringBuilder`, `Unsafe`, `Math`, `Throwable`, `Class` ...), all declared in the
manifest. `Unsafe`'s compare-and-set on reference slots (used by `ConcurrentHashMap`'s table)
cannot be one hardware operation on a two-word interface value; jrt implements the `Unsafe`
reference operations on array slots and fields under a striped lock keyed by the slot's address
(64 stripes), and every reference access `ConcurrentHashMap` makes to its table goes through
them (`tabAt`, `casTabAt`, `setTabAt`), so they are atomic with respect to each other.

**`Unsafe`'s offsets** (amendment T11, accepted 2026-10-08):

- **Array offsets** are the JVM's numbers: base 16, scales 1, 2, 4 and 8, and 4 for references
  (as compressed oops), so Java's arithmetic on them holds (`ConcurrentHashMap`'s `ABASE + ((long)
  i << ASHIFT)`); jrt maps an offset back to the element of the Go slice, or to its bytes for the
  unaligned and byte accesses, bounds-checked.
- **Field offsets** are keys into jrt's table of fields: `objectFieldOffset(Class, name)` finds
  `F_name` in the class's Go struct type (through embedded superclasses) and records its Go
  offset and how its Go type is accessed (`sync/atomic` for `int32`, `int64` and their atomic
  types, atomic pointer operations for pointer slots, the striped locks for `any` and other
  interface slots, its own CAS for a `jrt.Volatile`). The struct type comes from
  `jrt.RegisterGoType(C_class, reflect.TypeFor[C]())`, which j2g calls in `j2g_classes.go` for
  the classes whose fields reach `objectFieldOffset` (§5.11). (A `reflect.Type` field of
  `ClassInfo` would serve as well; the registration call is what jrt implements.)
  jrt's hand-written `Thread` registers its own Go type, with the JDK's three random fields
  as `F_` fields, so that the translated `ThreadLocalRandom` reaches them by their offsets
  (amendment JC4, accepted 2026-10-10; §8.4).

### 9.3 The goroutine-local slot

The Go runtime held as forms (B1-PLAN.md, decision 5 of JAVA-SURFACE.md) gets one field and two
functions, for `linux` now and `tamago` later:

- `runtime2.go`: in `type g struct`, after `coroarg`, the field `arbaceLocal unsafe.Pointer`
  (scanned by the GC as any pointer field of `g`).
- `proc.go`: in `gdestroy`, `gp.arbaceLocal = nil` before the `g` is put on the free list, so
  that a reused `g` starts empty.
- a new file `arbace_local.go` in `runtime`:

  ```go
  //go:linkname arbace_getLocal
  //go:nosplit
  func arbace_getLocal() unsafe.Pointer { return getg().arbaceLocal }

  //go:linkname arbace_setLocal
  //go:nosplit
  func arbace_setLocal(p unsafe.Pointer) { getg().arbaceLocal = p }
  ```

  (the one-argument `//go:linkname` pushes the symbol, as go1.23 and later require for pulling
  runtime symbols), pulled by jrt with `//go:linkname getLocal runtime.arbace_getLocal`.

New goroutines start with `nil`: Java threads do not inherit thread locals (`Inheritable
ThreadLocal`, unused by the closure's run-time paths, would be copied by jrt's `Thread.start`).
Checked with go1.27.1 (§13.3): the slot is per goroutine (100 goroutines, each reading back its
own value), costs 3.7 ns per `currentThread()` (the linknamed function is not inlined), and
works on arm64 (under `qemu-aarch64`). The build needs the three runtime files replaced: either
`bin/build-go` gains an overlay option (Go's `-overlay`) or the runtime package is part of the
forms tree; that is an amendment to BUILD.md (§16 Q19), accepted as `--overlay` (BUILD.md,
amendment B5).

**Where the patch lives** (amendment T15, accepted 2026-10-08). The patched runtime files are Go
forms in a forms root of their own, `overlay/go/runtime/`, outside `go/` (whose package files
`bin/build-go` collects): `overlay/go/runtime.ae` is the package file naming the four files,
`arbace_local.ae` is hand-written, and `proc.ae` and `runtime2.ae` are the toolchain's
`proc.go` and `runtime2.go` as `bin/repr-go read --goos linux runtime` converts them, with the
patch's two lines each marked `; Arbace` (the same forms serve amd64, arm64 and, having no
build constraints, `GOOS=tamago`). `bin/jrt overlay` prints them and writes the overlay file
for `$ARBACE_GOROOT`; `bin/jrt overlay --check` converts the toolchain's runtime again and requires
the forms to equal the conversion but for the marked lines, so a toolchain update shows up as a
failure. Without the overlay jrt fails to link (`relocation target runtime.arbace_setLocal not
defined`), so a build cannot silently miss the patch.

**gc for arm64's bounds records** (window-getmethod-1224). `panic.ae` is the toolchain's `panic.go`,
converted as `proc.ae` is, with one line marked `; Arbace`: `panicBounds64` calls `arbaceBoundsFix`
(`arbace_local.go`) before it panics. gc for arm64 (go1.27.1) moves a constant index or slice bound
outside 0..31 into a register when the length is in one, but records it as the constant 0 (or 1),
so `a[-1]` with a length not known when compiling said `Index 0`; amd64's same case is right.
Where the recorded constant could not have failed the check against the length, the record is that
fault and the value is the register's; an index 0 or 1 against a length 0 (or 1), and a slice bound
1 against 0, stay as recorded (JRT-NOTES.md).

**The box's event goroutine** (amendment BX52, accepted 2026-10-12; BOX-NOTES.md, "Wake on
events"). The patch also holds what lets the box's guest wait for its host without polling:
`arbace_local.go` keeps one goroutine parked in `arbace_eventPark` (`gopark`, as `IO wait`) and
a hook set by `arbace_setEventHook` (both pushed by `//go:linkname`, pulled by jrt's
`hostbox_tamago.ae`), and one line of `findRunnable` (proc.go, marked `; Arbace`), right after
the P's due timers are run, makes that goroutine runnable and returns it when the hook says an
event came (`arbaceEventReady`) -- the mechanism wasm's runtime has for its event handler, whose
`beforeIdle` returns the handler's goroutine, at every look for work rather than only when idle,
so that a vCPU that only yields (`Gosched`) sees an event too. On Linux no hook is set: the line
is a nil check.

### 9.4 The host interface

jrt's use of the operating system is one Go interface, `jrt.Host` (B1-PLAN.md, point 4):
standard streams, files (open, read, write, close, stat, list, delete), the clocks
(`currentTimeMillis`, `nanoTime`), the environment and system properties, the command line,
exit, random seeds for `SecureRandom`, the embedded resources (§10.3). B1a's implementation is
over Go's `os` and `time`; B1b replaces it with the monitor's host calls. Translated code never
reaches the host except through jrt's classes (`FileInputStream`, `System`, `PrintStream` ...).

**As implemented** (amendment T14, accepted 2026-10-08): `jrt.Host` (in `host.ae`) has the
standard streams, files (`Open` with `os.O_*` flags, `Stat`, `ReadDir`, `Remove`, `Mkdir`,
`Rename`, `Getwd`, through `jrt.HostFile` and `jrt.HostFileInfo`), the clocks (`Now`,
`Nanotime`), the environment (`Getenv`, `Environ`), the command line (`Args`), `NumCPU`,
`RandomBytes`, the embedded resources (`Resource`) and `Exit`. `jrt.OSHost` is B1a's, over `os`,
`time` and `crypto/rand` (its `Resources` field takes an `fs.FS`, such as an `embed.FS`);
`jrt.SetHost` and `jrt.CurrentHost` swap and read it. The standard streams are `jrt.Stdin`,
`jrt.Stdout` and `jrt.Stderr`, unbuffered byte streams over the host's; `System.in`, `out` and
`err` are defined with `InputStream` and `PrintStream` over them, and `printStackTrace()`'s
`StderrPrint` goes through `System.err`, so that `setErr` redirects it. jrt's timed waits use
Go's runtime timers, which TamaGo's runtime provides too.

**An optional `HostFS`** (amendment FS3, accepted 2026-10-10; JRT-NOTES.md, "Files"). What
`java.io.File` asks beyond `Host`'s file calls is a second interface, `jrt.HostFS` (in
`hostfs.ae`): `Access` (`access(2)`), `Chmod`, `Chtimes` (the modification time, the access
time kept), `Realpath` and `Statfs` (space and the longest name). A host implements it when it
can; `jrt.CurrentHostFS()` is the current host as one, or nil. `OSHost` implements it on Linux
(`hostfs_linux.ae`, `//go:build linux`, over `syscall`, `os` and `path/filepath`). Without it
the natives of `UnixFileSystem`'s variant (`filesystem.ae`) answer as the JDK does when the
system call fails (no permission or time changes, canonical paths only collapsed, no space).
`Host` itself is unchanged, so B1b's host and other additions (sockets) are not touched by it.

**An optional `HostLinks`; the host's zone and clock** (amendment TM6, accepted 2026-10-10;
JRT-NOTES.md, "Time"). `TimeZone`'s natives `getSystemTimeZoneID` and `getSystemGMTOffsetID`
are jrt's (`timezone.ae`) and find the default zone as jdk26u's `TimeZone_md.c` does on Linux:
`TZ` (without a leading `:` or `posix/`), else the target of the symbolic link `/etc/localtime`
after `zoneinfo/`, else the file of `/usr/share/zoneinfo` with its contents (`UTC`, `GMT` first,
then sorted order), else the host's offset now as `GMT+hh:mm`. The symbolic link is read through
a fourth optional interface, `jrt.HostLinks` (`Readlink`; `OSHost` implements it over
`os.Readlink`), the files through `Host`. `VM.getNanoTimeAdjustment` (java.time's system clock)
is the host's clock with its nanoseconds, so `Instant.now()` has them.

**An optional `HostProc`; the JVM's process texts** (amendments PR2, PR5, accepted 2026-10-10;
JRT-NOTES.md, "Processes"). The processes are a fifth optional interface, `jrt.HostProc` (in
`hostproc.ae`): `Start` (a path, the arguments, the environment or nil for the program's, the
directory, each standard stream a pipe, the program's own or an open file of the host, error output
to standard output), `Pid`, `ProcStat`, `ProcInfo`, `Pids`, `Kill`; a started child is a
`jrt.HostChild` (`Pid`, `Wait`, `Signal`). `OSHost` implements it on Linux (`hostproc_linux.ae`,
`//go:build linux`) over `os.StartProcess`, `os.Pipe` and `/proc`, a goroutine reaping each child
at its end (no zombies; a reaped child's pid is never signalled). Without it no program starts.
jrt's generic process files name no `syscall` or `os` (errors carry Linux's numbers as `int`s), so
jrt builds for `GOOS=tamago` without them. A failed start's message is `ProcessImpl_md.c`'s
`IOE_FORMAT` with musl's `strerror` (`Exec failed, error: 2 (No such file or directory) `), the
program is looked for as this machine's JVM looks for it (musl's `execvp` with the environment
inherited, `childproc.c`'s `JDK_execvpe` with it given, no `/bin/sh` fallback), and the exit
status is the JDK's encoding (0x80 plus the signal) (PR5, with NT5).

**`SecureRandom`'s entropy** (amendment SC6, accepted 2026-10-10; JRT-NOTES.md, "Security").
`Host.RandomBytes` is unchanged; `OSHost`'s, Go's `crypto/rand` (getrandom(2)), is in the
Linux-tagged `hostrand_linux.ae` (`//go:build linux`). jrt's own Java
`jdk.internal.jrt.HostRandom` (a static native over it, and an endless `InputStream`) is what
`NativePRNG`'s and `SeedGenerator`'s variants read where the JDK reads `/dev/random` and
`/dev/urandom`.

**The program's host; the box's** (amendments BX1-BX3, accepted 2026-10-11;
BOX-NOTES.md, S1). The host a program starts with is `jrt.ProgramHost(resources)`, which the
main package's `main` sets (§10.6) and which is `theHost`'s default (with no resources): on an
operating system (`programhost.ae`, `//go:build !tamago`) `OSHost`, as before; built with
`GOOS=tamago` (B1b's box) `hostbox_tamago.ae`'s box host, over the monitor's calls through the
board (`arbace/box/board`, `abi`): the standard streams over `WaitRead`, `Write` and `Message`
(the input asked for without a wait, the reading goroutine then waiting for the host's next
event, which the monitor posts when input comes, so that a read never stops the guest:
BOX-SURVEY R3; until BX50-BX54 it slept 1 to 10 ms between polls), `RandomBytes` over `Random`, `Exit` over the
board's (the console flushed), the files `OSHost`'s over Go's `os`, which TamaGo answers from its
in-memory file system (D11), `Now` Go's clock, which the board offsets by the host's wall clock
at the entry (D10), `NumCPU` the vCPUs (`GOMAXPROCS`), and the command line and the environment
those the monitor wrote at the entry, which jrt's `init` makes `os.Args` and the process's
environment (TamaGo's runtime gives neither) before jrt reads them, applying `GOGC` too. It has
none of the optional interfaces below: no `HostFS`, `HostLinks`, `NetHost`, `HostProc` or
`HostExecutable`, so those features fail as on a host without them (BX1); but when the
launcher gives the box a network (`ARBACE_BOX_NET`, the monitor's `NetInfo`), its host is
`netbox_tamago.ae`'s `boxNetHost`, the box host with a `NetHost` over the monitor's network
calls: connections and listeners as `net.Conn` and `net.Listener` over the monitor's handles,
errors as Linux's (amendment BX42, accepted 2026-10-11; BOX-NOTES.md, S5). The box host's `init`
drops the system properties a package variable's initializer made before the environment was
set, so that `JAVA_TOOL_OPTIONS`' `-D` options are properties in the box too (BX43, accepted). `OSHost`'s network
(`NetHost`'s methods, with their `syscall` socket options and `TIOCINQ`) is Linux's,
`net_linux.ae` (`//go:build linux`): jrt builds for `GOOS=tamago` (BX2). j2g's view of jrt (its
names, the collisions it checks) leaves out the files named for another system than Linux
(`_tamago.ae`), as a Linux build of Go does (BX3).

**An optional `HostExecutable`** (amendment FX6, accepted 2026-10-10; JRT-NOTES.md, "Resources
by URL"). The executable's path, which the URLs of embedded resources name (§10.3), comes from
an optional interface `jrt.HostExecutable`, as `HostFS`; `OSHost` implements it on Linux
(`resources_linux.ae`, `//go:build linux`: `os.Executable`, links resolved). A host without it
(B1b's box, `GOOS=tamago`) names `/arbace`.

**An optional `NetHost`** (JRT-NOTES.md, "Sockets (go-net)"; accepted with NT1-NT5,
2026-10-10). The network is a third interface, `jrt.NetHost` (in `net.ae`): `Listen`, `Dial`
(with a local address and a timeout), `LookupIP`, `LookupAddr`, `Hostname`, `HasFamily`,
`SetOption`/`GetOption` (by `java.net.SocketOptions`' numbers) and `Available`. jrt asks the
current host for it at each use; a host without it has no network (every `HostNet` native fails,
`Network not available`). `OSHost` implements it over Go's `net` (the pure Go resolver) and
`syscall` (options, `TIOCINQ`), undoing Go's defaults that differ from the JVM's (keep-alive,
`TCP_NODELAY`). Errors are kinds that `HostNet.exception` turns into the JVM's exceptions, with
the C library's texts as this machine's (musl) JVM gives them (amendment NT5).

**`JAVA_TOOL_OPTIONS`** (amendment NT2, accepted 2026-10-10). The system properties are made
from the host (above) and then from the `-Dname=value` options of the environment variable
`JAVA_TOOL_OPTIONS`, split as HotSpot splits it (`tooloptions.ae`), as the JVM reads it at its
start; no "Picked up" line is printed. Leading `-D` arguments of the executable are the
launcher's (step 6). `System.getProperties()` is j2g's (§11): a `Properties` holding a copy.

**`RT`'s streams, for now** (amendment P4, accepted 2026-10-09). Until jrt has `System`'s
streams with `OutputStreamWriter` and `InputStreamReader` (whose `StreamEncoder` and
`StreamDecoder` are `java.nio`'s, cut by R18), `RT`'s variant binds `*out*` to an `RT$HostWriter`
over fd 1, `*err*` to a `PrintWriter` (autoflush) over an `RT$HostWriter` over fd 2, and `*in*`
to a `LineNumberingPushbackReader` over an `RT$HostReader`: two member classes the variant adds
(§4.6), whose natives (§9.1) reach the host's streams with the JVM's behavior: UTF-16 to UTF-8
through an 8 KiB buffer per stream written at `flush` (or when full), a lone surrogate written
as `?`, write errors as `IOException`; UTF-8 to UTF-16 with malformed bytes as U+FFFD, a read
blocking for the first char and then taking only what is buffered. Nothing flushes `*out*` at
exit, as on the JVM. When jrt has the two adapters, the variant's `OUT`, `ERR` and `IN` return
to the JVM's initializers and the two classes and their natives go.

**`System`'s streams in an j2g program** (amendment K2, accepted 2026-10-09; it supersedes P4's
interim streams above, which are gone, and P4's class lookup stays, §10.3). jrt now has the two
adapters, as jrt's own Java (§4.1, K1): `OutputStreamWriter` and `InputStreamReader` over jrt's
three charsets with the JDK's REPLACE behavior (the behavior P4 describes, now the JDK's
classes'), over `FileInputStream` and `FileOutputStream` on `HostFiles`' file table (handles 0,
1 and 2 are the host's standard streams). `RT`'s variant no longer touches `*out*`, `*err*`,
`*in*`: they are `RT`'s own fields with the JVM's initializers (an `OutputStreamWriter` over
`System.out`, a `PrintWriter` over one over `System.err`, a `LineNumberingPushbackReader` over
an `InputStreamReader` over `System.in`), all translated. `System.in`, `out` and `err` are
package variables of jrt that j2g writes (§11), initialized at jrt's package initialization by
jrt's Java `StandardStreams`, as `System.initPhase1` makes them: a `BufferedInputStream`, and
autoflush `PrintStream`s over a 128-byte `BufferedOutputStream` in `stdout.encoding` and
`stderr.encoding`. This is how T14's "`System.in`, `out` and `err` ... over them" is met: jrt's
hand-written code defines no `System` stream, and in jrt's own build (no translated classes)
there is none, `StderrPrint` writing to the host's `Stderr`.

## 10. The boundary to the evaluator

The evaluator is plan step 5; this section fixes what j2g gives it.

### 10.1 `Compiler` translated

`arbace.lang.Compiler` is translated like any class: the reader, the analyzer (`analyze`, the `Expr`
classes and their parsers), macroexpansion, `eval`. Its back end (the `emit` methods, `ObjExpr`'s
class generation, `Intrinsics`, everything naming ASM) is removed by its variant (§4.6), and its
`eval` paths that load generated classes (`FnExpr`, `NewInstanceExpr`) are replaced by evaluator
classes. **ASM is erased by package** (amendment E2, accepted 2026-10-09; EVAL-PLAN Q7, decided
2026-10-09): the variant file's `(j2g/erase "arbace/asm/")` makes every ASM value nil and its
computation skipped, so the `emit` methods, whose descriptors name ASM, do not exist in Go, and the
variant replaces only what loads or writes classes (`ObjExpr.compile` generates nothing,
`getCompiledClass` is nil, AOT compilation throws, `StaticInvokeExpr.parse` links nothing directly),
copying no line of `Compiler`. `bin/j2g --root 'arbace.lang.Compiler$*'` translates 94 of its 96
classes. Since 2026-10-12 (standalone S4) the back end is gone from `Compiler.ae` itself (on the
branch `arbace-for-java-26`; `Intrinsics`, `Compile`, `DynamicClassLoader` too): what the
variant replaced only to drop the back end (`compile`, `writeClassFile`, `primInterface`,
`buildArrayClassDescriptor`, `RT.makeClassLoader`, `RT.classForName`) is the base's now,
`StaticInvokeExpr` (direct linking) is removed, `ObjExpr.compile` and
`NewInstanceExpr.compileStub` throw in the base and stay the variant's, and nothing is erased. Interop expressions resolve and run through reflection (§5.11): `InstanceMethodExpr`,
`StaticMethodExpr`, `InstanceFieldExpr`, `NewExpr` find their `Method`, `Field` or `Constructor`
with jrt's `Class.getMethods` and the rest at analysis, and their `eval` calls the invoker;
un-hinted calls go through `Reflector` at run time, as on the JVM. The invokers take Go
representations (§5.11), so the evaluator may call one with Go values directly, without boxing, on
hinted interop. A Clojure function passed where a functional interface is expected is adapted by the
`Reflector` variant's `boxArg` through `jrt.AdaptFn`, not `Proxy` (§7.11, amendment R13, accepted
2026-10-08).

**Closure compilation** (amendments EC1, EC2, EC5, accepted 2026-10-10; SPEED-NOTES.md, "The
evaluator: closure compilation"). The evaluator compiles each method of an evaluated fn,
deftype, defrecord or reify, at its first call, into a tree of `Code` nodes
(`arbace/lang/Compiler.ae`'s `Code`; until standalone S6 the variant file `CompilerCode.ae`): locals as slot indexes, `long` and `double` locals unboxed
in the frame's `prims`, constants made once, a node of a primitive analyzed type answering
`runLong`, `runDouble` or `runBool` (the bytecode's `emitUnboxed`), `recur` by a frame flag;
`evalIn` remains the evaluation of top-level forms and of node kinds the compiler does not know
(compat mode). The public static methods of `Numbers`, `RT`, `Util` and jrt's `Math` with at most
three parameters of the kinds long, int, double, boolean or a reference are called directly, as Go
calls: `arbace/lang/go/CompilerOps.ae` (`CodeOp0` .. `CodeOp3`), generated by
`test/j2g/eval_ops.ae` from the classes' reflection (on Arbace's Go executable built from the
checkout's sources since standalone S4, on the JVM's until then) and checked in, regenerated when
those methods change. Other resolved methods go through `Evaluator.invokeResolved` (their invoker
directly, when the declaring class is public), resolved constructors through jrt's
`Compiler_CodeRun_Construct_Constructor_O1__O`, exceptions unwrapped.

### 10.2 Functions

`fn*` evaluates to an instance of an **evaluator class**, written in Java forms in a variant of
`Compiler`, holding the analyzed `FnExpr` and the closed-over values; its `invoke` methods run
the body. j2g translates these classes like the rest: an evaluated function is a Go value of a
struct type implementing `IFn` (and `AFunction`'s other interfaces), and translated code calls
it with a Go interface call, `(.Invoke_O__O f x)`. Step 7's closure compilation kept the
classes and replaced the tree walk with a tree of `Code` nodes compiled per method at its first
call (EC1, §10.1).

**The evaluator's classes** (amendment E3, accepted 2026-10-09; EVAL-PLAN Q3, decided
2026-10-09) are member classes the `Compiler` variant adds (§4.6): `Compiler$Frame` (the slots
of one invocation, indexed by `LocalBinding.idx`), `Compiler$EvalFn`, `Compiler$Evaluator` (the
walk: `eval(Expr, Frame)`, `invokeFn`) and `Compiler$Dyn` (§5.12). **One `EvalFn` serves every
arity**, fixed or variadic: it extends `RestFn` with required arity 0, so every `invoke`
arrives at `doInvoke` with the arguments as a seq, and `invokeFn` picks the `FnMethod` of the
arity (fixed first, then the variadic one). This replaces the `EvalFn`/`EvalRestFn` pair this
section first gave as its example (`(instance? RestFn f)` is true of every evaluated fn; nothing
in the namespaces asks). Since step 7 it also answers `invoke` of 0 to 5 arguments itself,
calling the compiled method of that fixed arity without a seq; variadic calls and `apply` go
through `RestFn`'s `doInvoke` as before (amendment EC3, accepted 2026-10-10; EVAL-PLAN §2.2).
`ObjExpr.eval` of a `FnExpr` is an `EvalFn`.

**A run-time class per fn** (amendment M2, accepted 2026-10-09). Each `FnExpr` has a class
made at run time (`Compiler$Dyn.defineFnClass`), a subclass of `EvalFn` named as the JVM names
the fn's class (`arbace.core$map`, `user$eval12$fn__13`), held in `EvalFn`'s field `j2g$class`,
which `getClass` answers (§5.11): messages, `class`, printing and stack traces show the JVM's
names.

**A fn's class declares its closed-over locals** (amendment SL1, accepted 2026-10-10): one field
per closed-over local, named and typed as `ObjExpr.compile` declares them (not public; a primitive
local's field of its primitive type), whose reflective `get` reads the `EvalFn`'s captured value
(and `set`, for a reference type, writes it): `Compiler$Dyn.defineFnField`, a native j2g writes
(`arbace/j2g/dyn.ae`). The evaluator clears locals as compiled code does (EVAL-PLAN §2.1), so
such a field of a `^:once` fn reads null once the fn has run (Clojure's `clearing` tests).

**Primitive fns are evaluated boxed** (EVAL-PLAN Q1, decided 2026-10-09). An `EvalFn` cannot
answer `invokePrim`: one Go type cannot implement, per fn, whichever of `IFn`'s 322 primitive
interfaces (`IFn$LL` ...) the analyzer picks, and `Dyn` covers only the interfaces the world
uses. So the Go build's variant makes
`FnMethod.primInterface` return nil: the analyzer then makes no fn primitive and its callers
call `invoke`, not `invokePrim`. `invokeFn` converts a `^long` or `^double` parameter with
`RT.longCast`/`doubleCast` on entry and a primitive return on exit, so the arithmetic is the
JVM's. `IFn$LL` and the rest stay in the closed world for translated code.

**Functional interfaces of `let` and `loop` locals** (amendment FX3, accepted 2026-10-10;
EVAL-NOTES.md, "The suite's Java fixtures"; EVAL-PLAN §2.6). The evaluator adapts or casts the
init of an object local tagged with a functional interface, as `LetExpr.doEmit` compiles it: a
fn bound to such a local is the interface's adapter (`jrt.AdaptFn`, §7.11).

**The JVM's errors of `new` and of a stub's name** (amendment FX4, accepted 2026-10-10;
EVAL-PLAN §2.5). The resolved `new` of an abstract class throws `InstantiationError` naming the
class before evaluating its arguments, as the JVM's `new` instruction does (the reflective path
keeps `Constructor.newInstance`'s `InstantiationException`); a `deftype*` stub whose name has
`/` or a leading `[` is `NoClassDefFoundError: IllegalName: NAME`, as
`ClassLoader.preDefineClass` refuses it. `java.lang.InstantiationError` joins the closure
(`test/jrt/jrt_sources.ae`).

### 10.3 Classes and resources by name

`RT.classForName` and `Class.forName` look names up in jrt's registry (§5.11): the closed world, the
classes the evaluator defined (§5.12), and array classes (`"[Ljava.lang.String;"`, Clojure's
`String/1`). There is one loader: `RT`'s variant makes `baseLoader` ignore the thread's context
loader, `makeClassLoader` return nil, and `classForName(String, boolean, ClassLoader)` call
`Class.forName` without `DynamicClassLoader` (amendment P4, accepted 2026-10-09). `RT.load` reads a
namespace's source from jrt's embedded resources (the `.ae` files of the REPL's namespaces,
embedded with `//go:embed`) or from the file system through the host, and evaluates it; there are no
`__init` classes. `DynamicClassLoader`, `FnLoaderThunk`, `Compile` are not translated.

**Embedded sources** (amendment M5, accepted 2026-10-09). `bin/j2g --program` writes the
namespaces' sources under the main package's forms directory
(`go/arbace/cmd/arbace/res/arbace/...`), marked as data for `bin/build-go` by a file `.build-go-data`
(BUILD.md, "The program's layout"), lists them as the package's `:embed-files` and declares
`//go:embed res`; `main` sets the host's `Resources` to `fs.Sub(resources, "res")` (§9.4)
before `Main.main`. The embedded tree is `arbace/**/*.ae` less the tools (`classes`, but for
the Java forms' analysis, CF2 below; `repr/java`, `repr/go`, `j2g`), the runtime's Java forms
(`arbace/lang`), ASM, and the namespaces the Go build
leaves out (JAVA-SURFACE.md decision 6; D6's Swing and SAX: `inspector`, `xml`; processes,
`arbace.java.shell` and `arbace.java.process`, are in since amendment PR1, accepted 2026-10-10)
(`arbace.j2g.embed/excluded`). `RT.load` (variant) finds `NAME.ae`, else `NAME.clj`, else
`NAME.cljc` among the embedded sources, then in the directories of the environment variable
`ARBACE_PATH`, the class path's counterpart, as the JVM's `RT.load` looks for them on the class
path (VENDOR-NOTES.md, hand change 19: Arbace's sources are `.ae` since 2026-10-11, `.clj` stays
for Clojure libraries, such as the renamed suite on `ARBACE_PATH`); the embedded sources' resource
paths, and so the image's keys (EXEC-NOTES.md) and the file names of stack traces (§10.7), are
the `.ae` names (`arbace/core.ae`); `RT.doInit` loads `user.ae`, else `user.clj`;
`ClassLoader.getResourceAsStream` (a table entry j2g writes, §11) searches the same places. RT's initialization loads `arbace.core` when the program has its sources.

**Resources by URL** (amendment FX6, accepted 2026-10-10; JRT-NOTES.md, "Resources by URL").
jrt's own Java `jdk.internal.jrt.ClassPathResources` finds a resource in `RT.load`'s order, the
embedded resources, then the directories of `ARBACE_PATH`, and gives it a URL: an embedded one a
`jar:` URL naming the executable (`jar:file:/path/to/arbace!/arbace/core.ae`, as the JVM names
a resource of `arbace.jar`), whose handler, `ClassPathResources`' own, reads the embedded bytes;
a file of an `ARBACE_PATH` directory its `file:` URL, as the JVM's class path directories give
it. `ClassLoader.getResource` and `getResources` of the built-in loaders are table entries j2g
writes (§11): the application loader's are `ClassPathResources`', the platform and bootstrap
loaders find none. `java.net.URLClassLoader` is jrt's own Java with jdk26u's public API, finding
resources as the JDK's does (the parent first, then its URLs; `jar:` and other protocols find
nothing) and loading no classes; it left §4.1's library cuts. `VM.isSystemDomainLoader` is jrt's.
The executable's path comes from an optional host interface `HostExecutable` (§9.4), which
`OSHost` implements on Linux (`os.Executable`, links resolved); a host without it names
`/arbace`.

**The class path's entries by name** (GH4 (iii) of the Ghidra case study's G1 plan, the user's go-ahead of 2026-11-11;
branch `ghidra-gh4iii`). A program with `--resources` has a class path of entries, the directories in order, and
`System.getProperty("java.class.path")` lists them by name alone: each directory's last component, joined by `:` (a
`--property java.class.path=...` of the program, `program.edn`'s `:properties`, wins). For a `:java` project the names
are `bin/java-project`'s `resources.jars/NNN-MODULE` (`001-util:002-app`: the plan's order). The names are no files of
the host's file system. j2g embeds two indexes beside the roots': `META-INF/arbace/classpath` (`K NAME` a line, every
directory, `arbace.j2g.meta/classpath-index-text`) and `META-INF/arbace/owners` (`K PATH` a line: the directory that
has each plain path of the program's resources first, `embed/user-resources`' third result; a path the others hold
too is their root copy). `ClassPathResources.classPath()` lists the names and `findIn(entry, name)` resolves a
resource of one entry to its `jar:` URL: directory K's root copy, else the plain path when K owns it, else null
(the JDK's resources and another entry's are no entry's). `inDirectory`, which a `URLClassLoader` over a `file:` URL
of a directory asks, answers for a directory that is no directory of the host's but an entry's name (the name, or
the file it names under the working directory): so `new URLClassLoader(new URL[] {new URL(new File(e).toURI().toURL() +
"/")}, null).getResource(p)` finds what entry `e` has. Not done: `java.io.File`, `FileInputStream` and `Files` do not see
an entry's resources (a program that walks the class path with `File`, as Ghidra's `ApplicationUtilities` does, finds
nothing there). Fixture: `test/programs/classpath`; unit tests in `test/j2g/unit.ae`.

**Resources of several directories, class files, and ClassLoader's methods in translated code** (A5 of the
Ghidra case study's G1 plan, GH4 (iii) in part; on branch `ghidra-run`, write-ahead). `--resources DIR` is the
class path's jar: a data file several of them hold is embedded once each, the first directory's at its path,
directory K's (K its index among the `--resources`) at `META-INF/arbace/roots/K/PATH`, and the index
`META-INF/arbace/roots-index` (`K NAME` a line; not `META-INF/arbace/roots`, a file the copies' directory would
shadow: ENOTDIR at the write, 2026-11-30) lists the directories with copies (`arbace.j2g.embed/user-resources`;
a namespace's source held twice stays an error). `ClassPathResources.findAll` (getResources) gives one URL a
copy, in the directories' order, `jar:file:EXE!/META-INF/arbace/roots/K/PATH` for the copies; `find`
(getResource) the first. A translated class's class file (`p/C.class`, p.C in jrt's registry) has a URL,
`jar:file:EXE!/p/C.class`, after the embedded resources and `ARBACE_PATH`, though no bytes: opening it throws
`FileNotFoundException`, so `getResourceAsStream` answers null, as the JDK's does for a URL it cannot open
(Ghidra's `SystemUtilities` only asks that the URL exist). Translated code's calls of `ClassLoader.getResource`,
`getResources`, `getResourceAsStream` and the static `getSystemResource`, `getSystemResources`,
`getSystemResourceAsStream`, operation-level stubs until then (§11: table entries only), are j2g's support
functions (`m/support-call-helpers`, `m/class-loader-resource-helpers`; `J2g_ClassLoaderGetResource` and the
rest): a loader's own override of the method first (a translated subclass's: `URLClassLoader`'s, a user's),
else `ClassPathResources`' statics `getResource(ClassLoader, String)`, `getResources`, `getResourceAsStream` (the
JDK's: getResource's URL opened, null when it cannot be) and `systemResource`, `systemResources`,
`systemResourceAsStream`, which `main.ae` roots (`class-path-resources-roots`: until clj-small-1230 the rule asked the
translation's world before it was bound and never held, so that only `--program`, which roots every public member, had them). A world whose `ClassPathResources` lacks them (forms converted
before A5) keeps the stubs (`m/class-loader-resource-ready?`). Since jvm-resources-1224 `Class.getResource` and
`Class.getResourceAsStream` ask the class's own loader by the same functions (the bootstrap loader's for a class without one),
the name resolved as `Class.resolveName` does, and `ClassPathResources` is the one lookup behind the three methods: a loader's
parent first, then its own; a name with `..` that leaves the directories is in none of them. A subclass's
`super.getResource`, `super.getResources`, `super.getResourceAsStream` and `super.resources` are ClassLoader's own
(`J2g_ClassLoaderGetResourceSuper` and the rest). Before, `getResourceAsStream` searched the embedded resources and
`ARBACE_PATH` alone, and answered null for a class file's class path where `getResource` found the file. Deviations: a JDK
class's own lookup finds the program's embedded resources and `ARBACE_PATH`'s, where HotSpot's boot loader answers null. GH4 (iii)'s names-only listing: below, A17.

**Package listings** (A17 of the Ghidra case study's G2 plan, GH15 (a); branch `n-g2-next`, 2026-11-17, write-ahead: the
forms of `ClassPathResources` wait for `bin/jrt-convert predict`). With `--resources`, j2g embeds a third index,
`META-INF/arbace/entries` (`K NAME` a line, by K then name; `arbace.j2g.meta/entries-listing`, `entries-text`): entry K's
resources (the plain paths it owns, the plain paths of its root copies), the class files `p/C.class` of its classes, and
every directory `p/` above them. An entry's classes are those of the Java forms trees `--entry-classes NAME=DIR` gives it
(`meta/tree-class-names`: each file's top-level classes and their member classes, recursively; local and anonymous classes
are not listed); `bin/arbace-go --build-program` gives each `:java` module's entry (`resources.jars/NNN-MODULE`) its
module's forms, `WORK/forms/MODULE`. `ClassPathResources.findAll` (getResources) of a name no resource has but a directory
some entries list (`p` or `p/`) answers one URL an entry, in the class path's order: the first entry's at the plain path
(`jar:file:EXE!/p`), entry K's at its root copy's path (`...!/META-INF/arbace/roots/K/p`), as A5's copies; `find` the first,
`findIn` an entry's. An embedded URL's connection is a `java.net.JarURLConnection`: `getEntryName()` the plain path (a root
copy's prefix taken off), `getJarFile()` the URL's entry (a root copy's K, else the plain path's owner, else the first
entry listing it; none: an empty jar) as a `JarFile` whose entries are its listing, a resource with its bytes, a directory,
and a translated class names only (its `getInputStream` throws `FileNotFoundException`, as A5's connection does for a class
file). The `JarFile` is a stored zip of the listing written to `java.io.tmpdir` and deleted as it is opened
(`ZipFile.OPEN_DELETE`), made once an entry for connections that use caches; its `getName()` is the entry's name (as
`java.class.path` lists it). The connection of a root copy's path that entry K owns at its plain path reads the plain
path's bytes, so a URL made relative to an entry's package URL (`new URL(base, "C.properties")`, Spring's) reads entry K's
resource. Not done: a `:java` module without resources is no entry (`bin/java-project` makes no `resources.jars`
directory for it), so its classes are listed nowhere; a scanner that opens the jar's file by its path (log4j's
`ResolverUtil`'s `JarInputStream` over `extractPath(url)`) finds the executable, no jar. Fixtures: `test/programs/scan`,
`test/j2g/unit/scan` (`bin/j2g-unit`'s `entries:`).

**Class files by entry location** (the Ghidra demo's job 4, round 5; branch `ghidra-job4-1203`, 2026-12-04). A5's URL of a
translated class's class file names the executable, `jar:file:EXE!/p/C.class`, so code that finds a class's jar or class
directory from that URL finds the executable: Ghidra's `SystemUtilities.getSourceLocationForClass` takes EXE for a jar, and
`Application.getModuleForClass` asserts that its name ends in `.jar` and takes its grandparent for the module ("Expected jar
file but got: .../junitg1", then "module not found: work" for SleighLanguageValidator's `language_definitions.rxg`: G1's
SolverTest, job 4's round 4). `--entry-location NAME=PATH` (with `--resources` NAME and `--entry-classes` for it; repeated)
gives an entry the path the JDK's class path would name for it, embedded as `META-INF/arbace/locations` (`K PATH` a line,
`arbace.j2g.meta/locations-text`); `ClassPathResources.find` and `findAll` answer a translated class's class file under the
location of the first entry whose listing names it (A17's): `jar:file:/PATH!/p/C.class` when PATH ends with `.jar` (the
module's jar, as an installation's `lib/`), else `file:/PATH/p/C.class` (a class directory), PATH made absolute and canonical
as the JDK's class path makes its entries. Ghidra then finds a jar's module as its `lib/` parent's parent, or, for a
directory, the module whose source tree holds the class's `.java` (`findModuleForJavaSource`), as from the reference's
class directories. Still no class bytes: such a URL's connection (`NoClassFileConnection`, behind the handlers
`LocatedFileHandler` and `LocatedJarHandler`) throws `FileNotFoundException` at `connect`, so `getResourceAsStream` answers
null as for A5's URL; only the URL's text read back into a new `URL` (the default handlers) opens what the host's file at
PATH holds, as the JDK would. An entry without a location, a class of no entry, and every resource keep their URLs (A5,
A17). The program's side: a `:java` module's `:location` (`bin/java-project`: resolved as `:src`, its entry
`resources.jars/NNN-MODULE` made even when it has no resource, listed in `WORK/locations`), which `bin/arbace-go
--build-program` passes as `--entry-location`. Not done: `Class.getProtectionDomain().getCodeSource()` stays null for every
class (jdk26u's `allPermDomain`, j2g's support form of java-tail-1125: a code source a class would need jrt's `Class` to hold
its entry; no Ghidra code of G1's path asks it, only `CertificateManagerLauncher`); A17's package URLs (`getResources("p")`)
still name the executable. Fixtures: `test/programs/locations` (a jar's and a directory's locations, the controls: an entry
without one, the refused bytes, an absent class, a resource) and `test/programs-fail/bad-location`.

**Packages from a jar's manifest** (jar-manifest-1201, 2026-12-01). jrt makes a class's `java.lang.Package` on demand
with its name alone (`go/arbace/jrt/classloader.ae`'s `classPackage`), the JDK's answer for a class path directory; a
class path jar's packages the JDK defines from the jar's manifest (jdk26u's `BuiltinClassLoader.defineOrCheckPackage` and
`definePackage(String, Manifest, URL)`: each of `Specification-Title`, `-Version`, `-Vendor`, `Implementation-Title`,
`-Version`, `-Vendor` and `Sealed` from the section `Name: p/q/` of the package's path when it has it, else from the main
section; sealed, the seal base the jar's URL, when `Sealed` is `true` in any case). `--package-manifest MANIFEST=DIR`
(repeated, in the class path's order) names a jar's manifest and the Java forms tree of its classes: j2g parses the
manifest as `java.util.jar.Manifest.read` does (`arbace.j2g.meta/parse-manifest`: lines ended by CR LF, LF or CR,
continuations, names ignoring case, sections of one name merged; a malformed header an error, as Manifest's
`IOException`), takes each named package of the tree's classes (`meta/manifest-packages`; a package two jars hold the
first's, as the class path's first class of it defines it) and the main package's `main` defines them, before the host
and any class of the program, by the application loader's `ClassLoader.definePackage` (jrt's, an absent attribute
null; the seal base, which jrt holds as a value and no method returns, the jar's name as a `String`): `classPackage`,
`Package.getPackage` and `getDefinedPackage` find the loader's own package first. Unlike the JDK the packages are
defined at the start, not as their first class loads (`getDefinedPackages` lists them all from the start). jrt is
unchanged (no runtime key moves). `bin/arbace-go --build-program` gives each `:java` module whose binary jar has a
manifest its own (BUILD.md, "Java sources by module"). Unit tests: `test/j2g/unit.ae`'s `test-package-manifest`;
fixture `test/programs/java-project`.

**The JDK's resource data** (amendment RD1, accepted 2026-10-10; JRT-NOTES.md, "The JDK's
resource data"). Besides the sources, `--program` embeds the data that `bin/jrt-convert` makes
(the directory `data` beside the `--jdk` input: `jdk/data` beside the default `jdk/forms`, the
committed tree since standalone S1, JRT-SOURCES.md; `.tmp/jrt/data` before: `java/lang/uniName.dat`,
`jdk/internal/icu/impl/data/icudata/nfc.nrm` and `nfkc.nrm`), as binary files under their
resource paths (`arbace.j2g.embed/data`). `Class.getResourceAsStream` is a method j2g writes on (since jvm-resources-1224 by the class's loader, above; what follows is
its search of the embedded resources)
jrt's `Class` (in `j2g_support`, when `ByteArrayInputStream` is translated; jrt cannot name the
translated stream): the name resolved as `Class.resolveName` resolves it (absolute without its
`/`, else in the package of the class or of an array class's element class), then searched as
`ClassLoader.getResourceAsStream` searches (`jrt.ResourceOrPath`), the bytes as a
`ByteArrayInputStream`, null when absent. Deviation: no module encapsulation of resources (the
JVM gives Clojure code nil for `java.base`'s; jdk26u's own classes read them as on the JVM; V16).
An embedded resource is stored zlib-compressed as `P.z` when that is at least a quarter smaller
(the namespaces' sources, `generics.edn`, `tzdb.dat`, ICU's data), and the host's `Resource`
inflates `P.z` when asked for `P` (amendment SZ2, accepted 2026-10-10; JRT-NOTES.md, "Size"). The
compressor is j2g's own, `arbace/j2g/zlib.ae` (a DEFLATE writer in Arbace: the same bytes on
every host, so that j2g on the Go executable writes the JVM's tree; amendment SA21 of
doc/STANDALONE-NOTES.md, "S3: the Go-hosted fixpoint"); until then j2g used the JDK's
`Deflater`, zlib's level 9, which the Go build does not have. The
data include an image file, `lib/tzdb.dat`, the time-zone database made as the JDK build's
`GendataTZDB.gmk` makes it and compared with the image's `jdk/lib` (a data file under `lib/` is
the image's, the others are module resources): `TzdbZoneRulesProvider` and `ZoneInfoFile` read it
as the resource `/lib/tzdb.dat` (amendment TM2, accepted 2026-10-10); and the image file
`conf/security/java.security`, the security properties made as the JDK build's `Gendata.gmk`
makes them (`MakeJavaSecurity` for linux) and compared with the image's `jdk/conf`, which
`Security` reads as the resource `/conf/security/java.security` (amendment SC5, accepted
2026-10-10). java.text adds `java/util/currency.data` (`Currency`), the break
iterators' rule data `sun/text/resources/WordBreakIteratorData`, `LineBreakIteratorData`,
`SentenceBreakIteratorData` (read by `BreakIteratorResourceBundle`'s variant) and ICU's
`ubidi.icu` (`Bidi`), each made or copied as the JDK build does and compared with its image
(amendment TL4, accepted 2026-10-11).

**Prepared namespaces** (amendment U1, accepted 2026-10-09; EXEC-NOTES.md). The program holds an
image of its embedded namespaces analyzed at build time, and `RT.load` of an embedded source the
image holds replays it instead of reading and analyzing it (`Compiler$Image`, in the `Compiler`
variant; in `Compiler.ae` since SA150): for each *unit* (a top-level form, or each form of a
top-level `do`, as `Compiler.eval` splits them) it decodes the `Expr` tree the analysis made,
makes again the *events* of that analysis (deftype's stub and class, `gen-interface`'s interfaces
and methods, `proxy`'s class, the boot `ns` macro's `*ns*`), and evaluates the tree as
`Compiler.eval` does.
Evaluation is unchanged; only the analysis is skipped, as for the JVM's AOT-compiled namespaces.
The image is recorded by the program itself, run once with `ARBACE_PREPARE=FILE` requiring every
embedded namespace (`bin/arbace-go --build`): `Compiler.load` hands each top-level form of an
embedded source to `Compiler$Image.evalUnit`, which records the unit between its analysis and
its evaluation, with the events gathered while the analysis runs (`genclass.ae` and
`core_proxy.ae` report theirs, the `RT` variant's boot `ns` macro its own). Objects are encoded
by Go's reflection over the program's struct types, by name (`Var`, `Keyword`, `Namespace`,
`Class`, members), by value (strings, boxes, arrays, patterns) or as the canonical empty
collections and `Compiler`'s constant nodes; the graph keeps its sharing and the objects their
identity hashes; fields only the bytecode back end reads (`ObjExpr.src`, the clearing paths) are
not encoded. A load from source (`ARBACE_PATH`, `load-file`, a program without an image,
`ARBACE_NO_IMAGE`) is as before. Since S6 (2026-10-14, `ARBACE_AOT=1` the default of
`bin/arbace-go`) the namespaces are compiled to Go and the image holds only what stays evaluated
(`ARBACE_AOT=0`: all of them evaluated from the image, as before; STANDALONE-NOTES.md, "S6: the
compiled build as the default").

**Namespace variants** (amendment M1, accepted 2026-10-09). The Go build's differences in the
namespaces live in `arbace/lang/go/ns/`, applied by `--program` when it embeds the sources:
`P.ae` replaces `arbace/P.ae`, `P.after.ae` is appended to it, and `P.subst.ae`, a vector of
strings `[old new ...]`, replaces each `old`, which must occur exactly once. They are
`genclass.ae` (`gen-interface` at run time, `gen-class` throws; since 2026-10-12 the source,
`arbace/genclass.ae`, and `gen-class` does nothing), `core_proxy.ae` (§10.4; the source since
2026-10-12),
`instant.ae` (JAVA-SURFACE.md decision 7), `main.after.ae` and `main.subst.ae` (the REPL's
trimmed start, no `DynamicClassLoader`, the error report printed with `prn`), and
`java/io.subst.ae` (no reflection warnings; `copy` between two files through their streams,
not their channels; the escape of `+` written out as `"%2B"`, not computed with `URLEncoder`),
`core_bean.subst.ae` (`bean`, §10.4: no modules, every package counts as exported),
`core/server.subst.ae` (prepl makes no `DynamicClassLoader` for its thread; NT1) and
`reflect/java.subst.ae` (`arbace.reflect` without ASM: the names ASM's `Type` gives classes,
computed; amendment FX5, accepted 2026-10-10), besides those of the Java forms (CF2, below).
Since 2026-10-12 `genclass`, `core_proxy`, `main` (both), `core/server` and `reflect/java` are
applied to their sources (the JVM's versions left main with the back end) and deleted from
`arbace/lang/go/ns/`, as `instant`, `java/io` and `core_bean` were the same day with the JVM-only
namespaces (ac66b27), and the Java forms' `types`, `env` and `analyze` on 2026-10-13 (35255c7):
since then `arbace/lang/go/ns/` is gone, every namespace is its source (`arbace/j2g/embed.ae`
keeps the mechanism, with nothing to apply).
Since files are in the world (amendment FS6, accepted 2026-10-10), the error report goes to a
temporary file through `Files/createTempFile` as on the JVM, and `Compiler.loadFile` has no
variant: `load-file` is the JVM's, with `File`'s absolute path and name.

**The Java forms' analysis** (amendment CF2, accepted 2026-10-10; CLASSFORMS-REPL.md). The
embedded tree holds the Java forms compiler's analysis (`arbace/classes/types`, `env`, `parse`,
`lower`, `analyze`; not `emit`, `compiler`, `shape`, `verify`, `build`, `boot`), with namespace
variants in `arbace/lang/go/ns/classes/`: `types.subst.ae` (the runtime's package name),
`env.subst.ae` (a `HashMap` for reflection's cache; the constructors jrt's reflection does not
list), `analyze.subst.ae` (ASM's `TypeReference` and the world's generic signatures from
`arbace.classes.go`; no source path lookup), `native.subst.ae` (the classes interpreted:
`arbace.classes.interp`'s `compile-and-load!`), and the Go build's own namespaces `go.ae` and
`interp.ae`. (Since 2026-10-12, with the back end gone: `native`, `go` and `interp` are sources
in `arbace/classes/`, the access flags come from `arbace.classes.opcodes`, and the embedded tree
leaves out `arbace/classes/jvm.ae`, the JVM's class file reading. Since 2026-10-13 `types`, `env`
and `analyze` are one source for both hosts too, `arbace.classes.go/go-build?` choosing.)
`Compiler.classForms`' variant loads them on the first Java form without
checking the macros' specs, as the JVM loads them compiled.

**The world's generic signatures** (amendment CF5, accepted 2026-10-10). `--program` also
embeds `arbace/classes/generics.edn`: the generic view (`class-generics`) of the world's interfaces
and of the classes an interpreted class can extend, and the constructors of abstract ones, which
jrt's reflection does not have and javac's bridges need (`arbace.j2g.dyncf/generics-text`).

### 10.4 Types made at run time

`deftype`, `defrecord` and `reify` create a `jrt.Class` at run time (name, `Object` as
superclass, interfaces, fields, methods as closures, member tables for reflection) and their
instances are `Dyn` objects (§5.12), through `Compiler$Dyn`'s natives (amendment E4, accepted
2026-10-09): `NewInstanceExpr.compileStub` becomes `defineClass`, each method an `EvalFn`-like
fn set per descriptor by `setMethod` (a covariant override answers every signature
`gatherMethods` gives it), a constructor call `newInstance`. Protocols work as on the JVM:
`instance?` on the protocol's interface, and the class-keyed method cache on `Class` objects.

**Interfaces made at run time** (EVAL-PLAN Q5, decided 2026-10-09): `definterface` and
`defprotocol`'s `gen-interface` are `Compiler$Dyn.defineClass` of an interface kind: a
`jrt.Class` with the interface's methods in its member table, no Go type. A `Dyn` class
implementing one lists it among its interfaces (`instance?` holds through the nominal check of
§5.12); its methods, which no Go interface declares, are called by reflection (`Reflector`, the
class's member table), so inline protocol implementations in `deftype` work as reflective calls
(step 7 left them so: protocol call sites are among SPEED-NOTES.md's "Next"). This is not
§12's `gen-interface`, which generates a class file.

**`proxy` over `Dyn`** (amendment X2, accepted 2026-10-09; it reverses D6 for `proxy`, B1-PLAN.md;
`gen-class` stays out). The namespace variant `core_proxy.ae` (§10.3) keeps upstream's
`proxy-name`, `get-proxy-class`, `construct-proxy`, `init-proxy`, `update-proxy`,
`proxy-mappings`, `proxy`, `proxy-call-with-super` and `proxy-super`, and replaces
`generate-proxy` with `define-proxy`: a class made by `Compiler$Dyn.defineProxyClass` (§5.12),
named and cached as on the JVM (`user.proxy$java.lang.Object$IDeref$...`), whose methods are the
ones `generate-proxy` chooses (the superclass's non-final public and protected instance methods,
the interfaces' and the abstract ones, the bridges of covariant groups; of `Object`'s, the three
a `Dyn` can override), each set to a fn that looks its name up in the fn map (field 0) and
applies the mapped fn to the proxy and the arguments; without one, a superclass method answers
the super marker and an interface or abstract method throws `UnsupportedOperationException`
with its name, as the generated bytecode does. `bean` is upstream's over the readable properties
found by reflection as `java.beans.Introspector` finds them (`java.beans` is not in the Go
build). Not provided: proxies of leaf classes and of classes outside §5.12's list,
serialization of proxies, and methods of more than 18 parameters (the JVM calls super for them;
here the fn is called).

**Java forms at the REPL** (amendment CF3, accepted 2026-10-10; it reverses D6 for `defclass`
and the code forms, B1-PLAN.md; `gen-class` stays out). `defclass` and the code forms (SPEC
§9.5) are analyzed by the embedded analysis (§10.3) and interpreted (CLASSFORMS-REPL.md):
`arbace.classes.native`'s boundary is kept, `compile-and-load!` is `arbace.classes.interp`'s,
which builds from the analyzed nodes trees of the interpreter's nodes (`Compiler$CF`, Java forms
in `arbace/lang/Compiler.ae`, until standalone S6 the variant `arbace/lang/go/ClassForms.ae`,
translated), one per method, and
makes the classes through the host `Compiler$CFGo` (§5.12, amendment CF4): classes made at run
time whose objects are `Dyn` (DynSub_C for a superclass of the world, `Compiler$CF$FnObj` for a
Clojure fn's class), their members in the member tables and `Dyn`'s slots.

### 10.5 Recursion depth

Go's stack overflow is fatal (V1). The evaluator counts its own depth (fn invocations,
`eval` of nested forms) per thread and throws `StackOverflowError` beyond a limit (§16 Q15);
translated code does not count. The counter is per thread, kept by `invokeFn` (EVAL-PLAN Q4,
decided 2026-10-09), and the limit is about **10,000 evaluator frames**, about the JVM's default
depth on simple recursion and far below Go's 1 GB stack.

### 10.6 The program

`arbace/cmd/arbace`'s `main` (hand-written Go forms) sets up jrt (host, main thread, slot),
then calls `arbace.main`'s entry through the evaluator as `clojure.main` would (`RT.init`,
`require`, `apply`), inside jrt's thread entry (§7.9.6): `(os/Exit (jrt/RunMain (fn [] ...)))`,
`jrt.RunMain` making the calling goroutine the thread `main` and returning the exit status
(§8.4, amendment T13, accepted 2026-10-08).

**`--program`** (amendment W6, accepted 2026-10-09). `bin/j2g --program` translates the whole
program, without a slice: `arbace.lang.Main#main` is a root, and j2g writes the main package
`arbace/cmd/arbace` (`DIR/prog/go/arbace/cmd/arbace.ae`), whose `main` passes the command line
as a `String[]` to `Main.main` inside `jrt.RunMain`:

```clojure
(go/func main []
  (let [args (jrt/NewRefArray jrt/String_class (conv int32 (- (len os/Args) 1)))]
    (range [i a (subslice os/Args 1)]
      (aset (.-A args) i (jrt/Str a)))
    (os/Exit (jrt/RunMain (fn [] (lang/Main_Main_String1__V args))))))
```

So the main package is j2g's output, not hand-written, and `Main.main` takes the place of the
calls above. Until the evaluator loads `arbace.core` (step 5), `RT`'s initialization runs and
`RT.doInit` stops at `arbace.core/refer`, unbound; the uncaught exception is printed as the
JVM prints it, with Java forms lines (§7.9.6), and the status is 1. Measured: 668 classes and
5,022 methods reached; a cold `--line-file` build 30-55 s, warm 9-16 s; a static executable of
22-24 MB; 7 ms from start to that exception on amd64. Since step 5, `--program` also embeds the
namespaces' sources (§10.3, amendment M5) and registers the classes they name outside the world
(§4.1, M3), and the program loads `arbace.core` and runs `arbace.main` (`bin/arbace-go`;
EVAL-NOTES.md). `RT.doInit` then loads `arbace.core.server` and starts the socket servers of
the `arbace.server.*` properties as the JVM's does (amendment NT1, accepted 2026-10-10;
`System.getProperties()` through the reflection tables; about 20 ms with the image of prepared
namespaces).

**`--entry CLASS`** (a user's program, `:main-class`; the rule since java-main-aot-1225). The start is the
java launcher's (JLS §12.1.4; jdk26u's `MethodFinder`, java.c's JNI lookup, `LauncherHelper.validateMainMethod`),
chosen when j2g runs, from the class's own members and its supertypes' (`arbace.j2g.main/launch-plan`):
`main(String[])` before `main()`, a method that is not private, static or not, its own, inherited or an
interface's; an instance main on the object the constructor without parameters makes. What is called is
rooted (`launch-roots`), the classes' initializers with it. A class the launcher refuses (no main, a constructor
missing, private or an inner class's, an abstract class) is not a build's failure: the program prints the
launcher's text on the standard error and exits 1, before the class is initialized, as `java` does. A class
whose members could not be read is a build's failure. A compact source file (JLS §7.3) needs nothing more:
repr/java gives its implicit class as a final class with its fields and methods.

What such a program answers of the way it was started (java-throwable-1225):

| | the compiled program | `java` 26 |
|---|---|---|
| `sun.java.command` | the class and the arguments, a blank between (`--entry-arg`'s too), over a `--property` of the name | the same (java.c's `SetJavaCommandLineProp`), over a `-D` |
| `java.class.path` | empty: there is none; with `--resources`, their directories' names (above); a `--property`'s value wins | the class path given |
| `sun.java.launcher` | null: no launcher | `SUN_STANDARD` |
| the thread `main` | `Thread[#3,main,5,main]`, id 3 | the same; the first thread a program starts is not #4 there, as the JVM's own come between |

**The main package's files** (amendment U3, accepted 2026-10-09). Besides `main.go` and the
embedded sources (`res/`), `--program` writes `image.go` (the image's encoding, hand-written Go
forms `go/arbace/cmd/arbace/image.ae`, copied), `image_types.go` (generated: every exported,
non-generic struct type of `arbace/lang` and `arbace/jrt`, registered by name for decoding) and an
empty `image.bin`, embedded as a string (`//go:embed image.bin`), which `bin/arbace-go --build`
replaces with the prepared image before linking the executables again. `main` installs the image
(`setupImage`) before `Main.main` and writes it after, when preparing (`finishImage`); jrt reaches
it through `jrt.ImageHooks` (`jrt.Image`), which `Compiler$Image`'s natives call. A variant of
`Main` tells the image when `arbace.main` is loaded (`Compiler$Image.started`).

**The REPL's world** (EVAL-PLAN Q2, decided 2026-10-09; amendment P2): what the REPL can name
is the closed world, and it reaches members by reflection, which reachability does not follow
(§4.1). So the REPL's program roots **every public member of every built-in class** (all of
`arbace.lang` and the JDK closure's public API, each class `--root C`), so that reflection finds
translated code, not stubs that throw. **Except the classes of JDK packages their module does not
export** (`jdk.internal.*`, `sun.*`; the running JDK's boot layer decides): the JVM refuses
Clojure code access to them (`IllegalAccessError`), so rooting them only grew the executable;
classes of no JDK module (Arbace's, jrt's own `jdk.internal.jrt`) stay rooted (amendment RD2,
accepted 2026-10-10; `arbace.j2g.main/repl-visible?`). A root instance method is also a **virtual
call**: its overrides in every instantiated class are translated, those of classes that are not
roots themselves (RD2's) included, so that reflection on their instances reaches no stub; the
reachability pass indexes virtual calls by their receiver's type and instantiated classes by their
supertypes (amendment TM8, accepted 2026-10-10; `arbace.j2g.reach`).

**The Java API** (amendment SL6, accepted 2026-10-10): `--program` also translates
`arbace/java/api/Clojure.ae`, so `arbace.java.api.Clojure` (`Clojure/var`, `Clojure/read`; its
static initializer requires `arbace.edn` at first use) exists in the Go build as on the JVM. It is
a class of the program, not an embedded namespace's source.

**The test build** (amendment FX1, accepted 2026-10-10; EVAL-NOTES.md, "The suite's Java
fixtures"; it supersedes SL4). `bin/arbace-go --build-tests` makes a second program,
`target/arbace-go/<arch>/arbace-tests`: the shipped program plus the suite's Java fixtures,
converted by repr/java from the renamed `test/java` (`bin/clojure-tests --java-fixtures`) and given to
j2g as one more input; since 2026-10-12 the converted forms are committed in
`test/java-fixtures/` (its README.md), which the test build reads without javac, and
`bin/clojure-tests --java-fixtures verify` (in `bin/gate --full`) proves them repr/java's output. `bin/clojure-tests` requires it of `CLOJURE_TESTS_GO`, and `bin/gate
--full`'s suite on Go uses it; `test/arbace-go-results.edn` is its reference, with the
namespaces that need the fixtures (`compilation`, `generated-*`, `java-interop`, `param-tags`,
`reflect`, `try-catch`) no longer skipped. The shipped executables do not hold the fixtures.

**The interactive REPL under rlwrap** (amendments RL1, RL2, accepted 2026-10-10; EXEC-NOTES.md,
"Line editing: rlwrap"). The main package's `main` first calls `execRlwrap`
(`rlwrap_linux.go`; an empty `rlwrap_other.go` for other systems), before jrt's host and the
image: when the arguments start the REPL (none, or `arbace.main`'s init options then
`-r`/`--repl`), fds 0 and 1 are terminals and fd 0 reports a width, `TERM` is set and not
`dumb`, the parent is not rlwrap, `rlwrap` is an executable on `PATH`, and `ARBACE_RLWRAP` is
neither `off` (the user's switch) nor `wrapped` (the marker for the child), it replaces itself
(`syscall.Exec`) with `rlwrap` with `clj`'s flags around the executable's own path and
arguments, `ARBACE_RLWRAP=wrapped` added; otherwise, or when the exec fails, it runs on,
silently. The JVM launcher `bin/arbace-j` followed the same convention (until S4; on
`arbace-for-java-26`). `Host` is unchanged.

**The box's program** (amendment BX4, accepted 2026-10-11; BOX-NOTES.md, S1). `main` sets the
host with `jrt.ProgramHost` (§9.4) rather than `OSHost`, so the same main package serves both
systems: `bin/arbace-go --build --box` builds the program j2g wrote, unchanged, with
`GOOS=tamago` (`bin/build-go --goos tamago --root box`: the board's package and `abi` join the
module, TamaGo's `goos` module is required for `GOOSPKG`), embedding the image of prepared
namespaces the Linux build made from the same program (the image is valid for the program that
made it: BOX-SURVEY R6), and links it at the box's addresses with its symbol table. `os.Args`,
`os.Exit` and `rlwrap_other.go`'s empty `execRlwrap` work there as they are (jrt's box host sets
the first, the board answers the second).

**Arbace's version** (2026-10-11; doc/VENDOR-NOTES.md, hand change 20). The main package has a
string variable `arbaceVersion`, empty in j2g's output: `bin/arbace-go`'s final links (with the
image, and the profile-guided ones) set it with `go build -ldflags "-X
'main.arbaceVersion=...'"` to the version map of `bin/lib/version.bash` (`{:describe "..."
:commit "..." :dirty false}`, from git in a checkout, from `VERSION` in a tarball), read at link
time. `main`, after `execRlwrap`, sets the system property `arbace.version` to it when it is not
empty, and `arbace.core` reads `*arbace-version*` from that property when it loads (on the frozen
JVM, from the resource `arbace/version.edn`). So j2g's output, the Go build's cache and the image of
prepared namespaces hold no version (the executable that prepares the image, from the first
link, has none: its `*arbace-version*` says `unknown`, and nothing of it is kept), and a new
commit only links again. `-ldflags -X` rather than a constant j2g writes: j2g's output stays a
function of the sources, and the version is the checkout's when linking, not when translating.
Go's `-buildvcs` does not apply: the program builds from a generated module.

**A program's properties** (2026-11-11, the Ghidra case study's A13; doc/go/BUILD.md, "A program's
properties"). `--property K=V` (repeated) makes `main` call `System.setProperty(K, V)` for each pair, in
order, right after `arbace.version` and before jrt's host, the image and the program's `main` (in both
mains, the REPL's and a user program's): a class initializer of the program sees them. With none, `main`
is the same forms as before (`bin/j2g-unit`'s `properties:` checks).

### 10.7 Stack traces

The evaluated Clojure code's frames are not Go frames: the Go stack shows only the
evaluator's methods (§7.9.6). So the evaluator records the **Clojure fn and line per frame**
(EVAL-PLAN Q6, decided 2026-10-09): `Compiler$Frame` holds the running fn and, in a field,
the line of the form being evaluated, and the `StackTraceElement`s of the evaluated code come
from the chain of frames (the fn's name and line, as the JVM's compiled fns give them), not from
the evaluator's Go frames, which are unreadable to the user. How they join the translated
frames of §7.9.6 is step 5's.

**Evaluated frames, as built** (amendment M6, accepted 2026-10-09). When an exception is made,
jrt asks the evaluator for the current thread's evaluated frames through a hook, `jrt.EvalTrace`
(a `Supplier` the evaluator sets from `Compiler$Evaluator`'s static initializer, through the
native `Compiler$Evaluator.setTraceHook`), as `StackTraceElement`s: the fn's class name, `invoke`
or the method's name, the source file the fn was analyzed in, the line of the call being
evaluated (`Compiler$Frame`, per-thread `Compiler$EvalState`). jrt's frame mapping (§7.9.6) puts
each in place of the Go frame of the evaluator's call body (`Evaluator.invokeFn`'s `try`
literal; `Compiler$CodeRun.invokeFn`'s since doc/go/EVAL-SPEED.md) and leaves out the evaluator's own frames, the `Dyn` and `DynSub_C` dispatch, member
tables' invokers, and the reflective call frames under an evaluated host call, which compiled
code calls directly. So `arbace.main`'s error report names the Clojure frame (`Execution error
(ArithmeticException) at user/f (REPL:1)`).

With the closure compiler (amendment EC5, accepted 2026-10-10) the call body is still
`Evaluator.invokeFn`'s and `invokeMethod`'s `try` literal (`CodeRun`'s since doc/go/EVAL-SPEED.md:
a class without a static initializer, so its static methods have no initialization guard); the compiled nodes' frames
(`arbace/lang.(*Compiler_Code...`, `Compiler_Code...`, jrt's `Compiler_CodeRun_` natives) are
the evaluator's own, and a `CodeHost*` node (a host call) hides the reflective frames above it,
as the host nodes' `evalIn` did. A compiled node sets the frame's line before each call, so the
line is the call's.

## 11. jrt's API as j2g uses it

The Go identifiers j2g's output refers to, all in package `arbace/jrt`. j2g checks that no Java
class of the closed world has one of these names (§4.4). The table is the API as jrt implements
it; names in **bold** were added by amendments J5 (jrt's core), R14 (reflection and the shims)
and T11, T13, T14 (threads and the host), accepted 2026-10-08.

| group | names |
|---|---|
| object model | `Object` (the header struct; methods `Self_Object`, `HashCode__I`, `Equals_O__Z`, **`ClearHeader`**), `Object_I`, **`Object_New`**, **`Object_class`**, `Object_toString`, `Equals`, `HashCode`, `ToString`, `GetClass`, `IdentityHash`, **`CloneNotSupported`** |
| classes | `Class` (Java methods by §4.4's names; Go methods **`Info`**, **`GoName`**, **`ArrayClass`**), `ClassInfo`, `FieldInfo`, `MethodInfo`, `CtorInfo`, `Define` (registration), **`ForName`**, **`Kind`** (`KindClass` ... `KindPrimitive`), **`Acc...`** (modifier bits), **`Prim_boolean` ... `Prim_void`**, **`RegisterGoType`** (§9.2), `Class_ForName_String__Class`, `Class_GetPrimitiveClass_String__Class` |
| reflection | **`As`** (a reference argument's conversion), **`Box`**, **`Unbox`** (§5.11), **`AdaptFn`** (§7.11), **`Method.Info`**, **`Constructor.Info`**, **`Field.Info`** |
| arrays | `BooleanArray` ... `DoubleArray`, `RefArray` (fields `A`, `Comp`; methods `Store`, **`Copy`**); `NewIntArray` ..., `NewRefArray`, `NewMultiArray`, `IntArrayOf` ..., `RefArrayOf`; **`Arraycopy`**, **`IndexOutOfBounds`**, `System_Arraycopy_O_I_O_I_I__V`, `System_IdentityHashCode_O__I`, `Array_NewInstance_Class_I__O` (§5.9) |
| class initialization | `ClassInit` (`Done`, `Run`) |
| exceptions | `Throwable_I`, `Throwable`, `Thrown`, `Catch`, **`FromRuntimeError`**, `NN` (the receiver check, §5.6), `NPE`, `ClassCast`, **`StackTraceString`**, **`PrintTrace`**, **`Uncaught`**, **`StderrPrint`**, **`PrintStackTraceErr`**, **`FrameInfo`**, **`FrameElide`**, **`RegisterFrames`** (§7.9.6), `StackTraceElement` |
| conversions | `D2I`, `D2L`, `F2I`, `F2L`; `NaN32`, `NaN64`, `PosInf32` ..., `NegZero32`, `NegZero64`; **`FormatDouble`**, **`FormatFloat`**; the natives `Double_DoubleToRawLongBits_D__J_native` and the other three (§9.1); **`Math_PI`**, **`Math_E`**, **`Math_TAU`** and `StrictMath`'s, as constants |
| strings | `String` (Go methods **`String`**, **`UTF16`**), `Intern`, **`InternUTF16`**, **`Str`**, **`NewStringUTF16`**, `Concat`, `StrOfInt`, `StrOfLong`, `StrOfChar`, `StrOfBool`, `StrOfFloat`, `StrOfDouble`, `StrOfObj`, **`DecodeUTF8`**, **`EncodeUTF8`**, **`DecodeBytes`**, **`EncodeBytes`**, `StringBuilder`, `StringBuffer`; **`Charset.Aliases`**, **`Date.InstantText`** |
| monitors, memory | `MonitorEnter`, `MonitorExit`, `Wait`, **`WaitTimeout`**, `Notify`, `NotifyAll`, **`HoldsLock`**, `Volatile` (`Load`, `Store`, **`CompareAndSet`**, **`Swap`**), **`Inflated`** (a counter) |
| threads | **`CurrentThread`** (`*Thread`), `Thread`, **`RunMain`**, **`Go`**, **`RunnableOf`**, **`WaitNonDaemon`**, **`Thread_defaultHandler`** (§8.4) |
| the host | **`Host`**, **`HostFile`**, **`HostFileInfo`**, **`OSHost`**, **`SetHost`**, **`CurrentHost`**, **`Stdin`**, **`Stdout`**, **`Stderr`** (§9.4); the natives of jrt's own Java (§9.1): *`HostFiles_Open0_String_I_String1__I_native`*, *`HostFiles_Read0_I_B1_I_I__I_native`*, *`HostFiles_Write0_I_B1_I_I__V_native`*, *`HostFiles_Available0_I__I_native`*, *`HostFiles_Skip0_I_J__J_native`*, *`HostFiles_Close0_I__V_native`* |
| run-time classes | *`Dynamic`* (`DynImplements`), *`DefineDynamic`*, *`Class.Descriptor`* (§5.12) |
| j2g's helpers (`j2g_support.go`, written by j2g into jrt's package) | *`J2g_Missing`* (§4.1), *`J2g_NotTranslated`*, *`J2g_Throw`* (a super call with no body to run, §5.4), *`J2g_NotNull`*, *`J2g_Finalize`* (a call resolving to Object.finalize() on an interface-typed receiver: the receiver's own `Finalize__V` when it has one, D340-1 (a)), *`J2g_Truth`* (a `Boolean` or `Object` condition), *`J2g_Discard`* (§5.7; *`J2g_CastArray`* until JFS65 (b), §5.9), *`J2g_RefP`*, *`J2g_ObjectClone`*, *`J2g_ObjHash`*, *`J2g_ObjEquals`*, *`J2g_DoubleBits`*, *`J2g_FloatBits`* (§7.13); *`String_Format_String_O1__String`* and its `Locale` overload; jrt's members with translated values (K2, below): *`System_in`*, *`System_out`*, *`System_err`*, *`System_SetIn_InputStream__V`*, *`System_SetOut_PrintStream__V`*, *`System_SetErr_PrintStream__V`*, *`String_CASE_INSENSITIVE_ORDER`*, and `String`'s Go methods *`Split_String__String1`*, *`Split_String_I__String1`*, *`ReplaceAll_String_String__String`*, *`ReplaceFirst_String_String__String`*, *`Matches_String__Z`*; jrt's members naming translated classes (S4, below): *`String_Join_CharSequence_Iterable__String`*, `String`'s Go methods *`Formatted_O1__String`*, *`Lines__Stream`*, *`DescribeConstable__Optional`*, *`J2g_PrintStackTraceWriter`*, *`J2g_PrintStackTraceStream`*, *`J2g_SystemGetenv`*, and the default-method forwarders of §5.4 |
| natives of `arbace.lang` and of the JDK's variants (hand-written, §9.1) | *`Reflector_AdaptFn_Class_O__O_native`*; the evaluator's (M6 and step 5): *`Compiler_Evaluator_SetTraceHook_Supplier__V_native`*, *`Compiler_Evaluator_MonitorEnter_O__V_native`*, *`Compiler_Evaluator_MonitorExit_O__V_native`*, *`Compiler_Evaluator_CheckCast_Class_O__O_native`*, *`RT_HostResource_String__B1_native`*; *`ExceptionInfo_ElideTop_Throwable_String__V_native`*; `UUID`'s variant's natives (M7) were removed with SC4; java.security's (SC4, SC7): *`HostRandom_Fill0_B1_I_I__V_native`*, *`MD5_GoBlocks_I1_B1_I_I__V_native`* and the other digests' (P1's `RT_HostWriter_...` and `RT_HostReader_...` natives are gone with amendment K2, §9.4) |

The hand-written classes (`Object`, `String`, `StringBuilder`, `Class`, `Throwable`, `Enum`,
`Record`, `Thread`, `Math`, `System`, the reflection classes, atomics, locks ...) are used through
their Java API by the names of §4.4, like translated classes; the manifest (§9.1) lists them,
and so do the structure tables of [JRT-NOTES.md](JRT-NOTES.md) (amendment R14).

Names in *italics* were added on 2026-10-09 by amendments C2, C4, C5, C7 (the helpers), P1, E4
and E6, K1 (`HostFiles`' natives) and K2 (jrt's members j2g writes, below), and, with step 5, the
evaluator's natives (by P1's rule; the trace hook is M6's), `UUID`'s (M7) and more members j2g
writes (S4, below).

**`String.format`** (amendment C5, accepted 2026-10-09): when `java.util.Formatter` is
translated and jrt does not define them, j2g generates `String_Format_String_O1__String` and
`String_Format_Locale_String_O1__String` in `j2g_support.go`, over `Formatter`, as `String.format`
is in jdk26u; jrt's hand-written `String` cannot call a translated class otherwise. The
helpers `J2g_*` are generated likewise, so that their names are j2g's (§4.4's check covers
them).

**jrt's members that j2g writes** (amendment K2, accepted 2026-10-09). For the same reason,
jrt's members whose values are translated objects, or whose code calls translated classes, are
written by j2g into `j2g_support.go`, each only when its classes are translated:

- `System_in`, `System_out`, `System_err` (package variables of jrt, declared to the analyzer as
  `System`'s static fields, their classes' members rooted) and `System.setIn`, `setOut`,
  `setErr` (`System_SetIn_InputStream__V` ...), when `jdk.internal.jrt.StandardStreams` is
  translated: an `init` of jrt's package sets the three from `StandardStreams.in()`, `out()`,
  `err()` (§9.4), and redirects `StderrPrint` through `System.err` (`print`, then `flush`; the
  host's stream while `System.err` is null) and `PrintStackTraceErr` to `J2g_PrintStackTraceStream` on it, so that `printStackTrace()` and uncaught
  exceptions print to `System.err` and follow `setErr`, as on the JVM;
- `String_CASE_INSENSITIVE_ORDER`, set by the same `init` to the instance of
  `jdk.internal.jrt.CaseInsensitiveComparator` (registered as
  `java.lang.String$CaseInsensitiveComparator`, §4.1);
- `String`'s methods over `java.util.regex`, Go methods of jrt's hand-written `String` declared by
  j2g when `Pattern` is translated: `split` (both), `replaceAll`, `replaceFirst`, `matches`,
  as jdk26u's `String` defines them (`split`'s one-character fast path gives what
  `Pattern.split` gives, so it is left out):

```clojure
(go/method Split_String_I__String1 "Split_String_I__String1 is String.split(regex, limit).\n"
  ^{:tag (* RefArray)} [^{:tag (* String)} t ^{:tag (* String)} regex ^int32 limit]
  (.Split_CharSequence_I__String1 (Pattern_Compile_String__Pattern regex) t limit))
```

**jrt's members naming translated classes** (amendment S4, accepted 2026-10-09). The same rule
covers the members of hand-written classes whose signatures or code name translated classes,
each written when its classes are translated: `String.join(CharSequence, Iterable)`,
`formatted`, `lines` (over an `ArrayList`'s stream: sequential, not jdk26u's lazy spliterator)
and `describeConstable`, as Go functions and methods in `j2g_support.go` with their entries in
the member tables (`reflect_tables_j2g.go`, whose `init` runs after jrt's `reflect_tables.go`);
`Throwable.printStackTrace(PrintStream)` and `(PrintWriter)` (the exception's own override, else the trace, a `println` a
line with the stream locked; a super call, and what a `DynSub_C` inherits, the trace alone: `m/support-super-helpers`,
`m/support-virtuals`) and
`System.getenv()` (the host's environment, unmodifiable) and `System.getProperties()` (a
`Properties` copy of the properties, when `Properties` is translated; NT2), as functions `J2g_*`
with table entries; `Runtime.exec`'s six overloads, each an entry calling jrt's own Java
`jdk.internal.jrt.RuntimeExec`'s method of the same parameters (rooted; when `RuntimeExec` is
translated; PR4, accepted 2026-10-10); `Date.toInstant` and `Date.from(Instant)` and
`ClassLoader.getResourceAsStream` (and, since FX6, `getResource` and `getResources`, §10.3)
as table entries only, for reflection. Translated code calling a member that exists only as a
table entry is an operation-level stub (§4.1; none does). And the forwarders of hand-written
leaf classes to translated default methods (§5.4). By the same rule j2g gives jrt's
`ForkJoinPool` `shutdownNow`, `invokeAll` and `invokeAny` through jrt's Java
(`out/fjp-support-forms`; amendment JC5, accepted 2026-10-10; §8.4).

**Additions to jrt's hand-written classes for `java.util.concurrent`** (amendment JC8, accepted
2026-10-10; JRT-NOTES.md, "Concurrency"): `Thread.State` and `getState` (three of its six
states), `Thread.Builder`, `Future.State` and `Future`'s JDK 19 default methods, `LockSupport`'s
blockers and class object, `Unsafe`'s `weakCompareAndSetReference`, `getAndBitwiseAndInt`,
`putIntOpaque`, `getLongOpaque`, `storeStoreFence`, `park` and `unpark`, and the casts of the
new types. They are Java API, listed in the manifest (§9.1), not names of the table above.

## 12. Out of scope

D6 and the evaluator make these unnecessary for B1a; each comes back when its Go-side meaning is
defined, except what the user decided on 2026-10-10 stays out of the Go build for good: XML
(SAX, `arbace.xml`), `gen-class`, Java serialization, Swing/AWT and loading classes from jars.
D6's other cuts were reversed one by one (the status at the top, B1-PLAN.md D6).

- **`java.util.ServiceLoader` is in** (GH4 (ii), the user's approval of 2026-11-10: taken out of `:classloading`'s
  by-design list; A4 of the Ghidra case study's G1 plan): a closed-world registry that loads no class. jrt's own
  `java.util.ServiceLoader` (overlay/jdk/java.base, jdk26u's public API written anew: `load`, `loadInstalled`,
  `load(ModuleLayer, ...)`, `iterator` lazy and cached, `stream` of `Provider`s whose classes are found as the
  stream reaches them, `findFirst`, `reload`) iterates the table j2g generates (§4.1, "Roots from a program's
  metadata"): a provider is found by name in jrt's registry and made by reflection, a module provider by its
  static `provider()` when it has one, else by its public no-argument constructor; the JDK's
  `ServiceConfigurationError`s ("Provider P not found", "not a subtype", "could not be instantiated"); the
  platform loader and `loadInstalled` see the module providers alone. The JDK's variants that name their
  providers directly (Charset, SelectorProvider, FileTypeDetectors, HttpServerProvider, RMIClassLoader,
  ScriptEngineManager, LoginContext, javac's tool world's ToolProvider, JCS159) stay as they are; retiring them
  one by one is GH4 (ii)'s later part. javac's tool world keeps its variant (overlay/jdk/javac/variants/
  ServiceLoader.ae, which now applies to this class: ToolProvider's provider alone).
- **Class loading and bytecode**: `ClassLoader`, `defineClass`, `DynamicClassLoader`, class files
  (loading classes from jars for good; `URLClassLoader` finds resources but loads no classes,
  §10.3), ASM, `Compiler`'s back end and the Java forms compiler's (Java forms at the REPL are
  interpreted instead, amendment CF3, §10.4), `gen-class` (for good), `gen-interface` as class
  generation (the interfaces the evaluator makes at run time are §10.4's, EVAL-PLAN Q5).
- **XML** (SAX, `arbace.xml`) and **Swing/AWT** (`arbace.inspector`): for good.
- **`java.lang.reflect.Proxy`** (the functional interface adaptation is done by adapters,
  §7.11). `InvocationHandler` exists as an interface; `Proxy.newProxyInstance` throws
  `UnsupportedOperationException`, and `Reflector` adapts functions through `jrt.AdaptFn`
  (amendment R13, accepted 2026-10-08). Clojure's `proxy` is no longer out of scope: it is made
  over `Dyn` (§10.4, amendment X2, accepted 2026-10-09), but for proxies of leaf classes and of
  classes outside §5.12's list.
- **`invokedynamic` as such**: `java-str` and lambdas are compiled directly (§7.5, §7.11);
  `KeywordInvokeSite`, `ReflectorCallSite`, `MethodHandle`, `VarHandle`, `MethodType` and
  signature polymorphic calls are reworked or cut (JAVA-SURFACE.md). A signature polymorphic
  call in translated code is a translation error. Amended by F15 (doc/classes/JAVA-DEFERRED-TRIAGE.md, "As built: F15
  (java.lang.invoke)", write-ahead): java.lang.invoke's run-time classes (MethodHandle, MethodHandles and
  its Lookup, MethodType, MethodHandleInfo, the call sites, LambdaMetafactory) are in the world as jrt's
  own Java over java.lang.reflect (direct handles over the member tables, adapters as handles of their
  own), and the Java forms' analyzer writes a polymorphic call of `MethodHandle.invokeExact` or `invoke`
  as a call of `jdk.internal.jrt.Invokers.invokeExactR`/`invokeR` (R the call's return kind; the
  arguments boxed into an `Object[]`, the call site's type made of class literals), and
  `MethodHandles.lookup()` as `Invokers.lookup(C.class)`, C the caller: j2g translates both as ordinary
  calls, but the lookup in a JDK class (`pkg-of :jrt`), which stays §8.5's nil. VarHandle stays outside
  the world (§8.5 compiles its constant handles); `invokedynamic` itself stays as said.
- **Serialization** (`writeReplace`, `readObject`, serializable lambdas' `$deserializeLambda$`):
  cut with `ObjectInputStream`/`ObjectOutputStream`; their members are cut by variants. For good.
  Amended by JCS167 (a) (the user, 2026-11-07; doc/classes/JAVA-DEFERRED-TRIAGE.md, "As built: JCS167
  (write-ahead)"): serialization is ported, jdk26u's object streams in the world; j2g lists a
  Serializable class's serial members in its table, reaches their hooks and writes its allocation
  (`C_SerialNew`, `cfSerialFor`); serializable lambdas and proxies stay out until JCS169, JCS170. Amended by JCS169 (a)
  and JCS170 (a) (the user, 2026-11-08; the triage's "As built: JCS169 (write-ahead)", "As built: JCS170 (write-ahead)"):
  a serializable lambda's site registers with jrt's `jdk.internal.jrt.SerialLambdas` (§7.11's adapter gains `Ser` and
  `writeReplace`), and `java.lang.reflect.Proxy` makes its classes over `Dyn` (§5.12, `Compiler$ProxySupport`).
  Since JBS52 (a) (queue 622, doc/go/JAVA-BASE-SURVEY.md, "As built: JB5's own") `InvocationHandler.invokeDefault` runs
  a proxy interface's default body non-virtually: jrt checks as jdk26u does, then asks the hook `jrt.DefaultMethodFor`,
  which the dyn forms set with the proxy hook (`dynDefaultMethod`: an interpreted interface's body by key, `DynClass.ByKey`,
  else the translated interface's entry of `dynIfaceDefaults`, the one `superCall` uses, the arguments boxed).
- **Annotations at run time** and generic reflection (`getAnnotation`, `ParameterizedType`)
  (amendment R16, accepted 2026-10-08):
  - no annotations are kept: `isAnnotationPresent` is false, except
    `isAnnotationPresent(FunctionalInterface)`, answered by `ClassInfo.FromFn != nil` (§7.11),
    which `Compiler.FISupport` needs;
  - **R16 reversed for declaration annotations** (F14's first slice, 2026-11-08, JCS94 (b)'s
    amendment; doc/classes/JAVA-DEFERRED-TRIAGE.md, "As built: F14 (first slice, write-ahead)"):
    j2g records each translated class's RUNTIME-visible declaration annotations and an
    annotation type's element defaults as data, `ClassInfo.Annots` (a `--program`'s own classes
    their members' and parameters' too), in the format `arbace.classes.annot` writes and
    `go/arbace/jrt/annotation.ae` decodes; every annotation type gets a Go type of its
    annotations, `C_ann` (embedding `jrt.AnnotationObj`: AnnotationInvocationHandler's
    equals, hashCode, toString; a method a member) made by `ClassInfo.AnnNew`, in place of the
    JDK's Proxy; Class, Method, Constructor and Field answer `getAnnotation`,
    `getAnnotations`, `getDeclaredAnnotations`, `getAnnotationsByType` (with @Inherited and
    @Repeatable), `isAnnotationPresent` from it, `FunctionalInterface` by FromFn as before
    besides; java.lang.annotation.Annotation and java.lang.reflect.AnnotatedElement are jrt's
    hand-written interfaces. The bullets below (generic reflection, exception types) still hold;
    type annotations, `Parameter` and `AccessFlag` are F14's later slices;
  - **R16 reversed for type annotations** (JCS271 (b), 2026-11-08; doc/classes/JAVA-DEFERRED-TRIAGE.md, "As built:
    JCS271 (b) (write-ahead)"): the same data holds each class's and member's RuntimeVisibleTypeAnnotations
    attribute as the class file holds it (`Y` records, its bytes in hex) and the constant pool entries it indexes
    (`N` records), so that jdk26u's TypeAnnotationParser, AnnotationParser and AnnotatedTypeFactory, translated,
    read them through jrt's own `jdk.internal.reflect.ConstantPool` (`jdk.internal.jrt.TypeAnnotationData`'s
    natives decode the records); j2g writes the `getAnnotated*` methods of jrt's Class, Method, Constructor and
    Field (`arbace.j2g.out/support-forms`, with their member table entries) over `jdk.internal.jrt.
    TypeAnnotationSupport` once TypeAnnotationParser is translated; their annotations are the JDK's Proxy
    objects (AnnotationParser.annotationForMap over §5.12's `Dyn`), where declaration annotations stay `C_ann`;
    likewise `accessFlags` (JCS273: jrt's `AccessFlagSupport` once `AccessFlag` is translated);
  - generic reflection returns plain `Class` objects: `getGenericInterfaces` and
    `getGenericSuperclass` give the classes in a `Type[]` and as a `Type`, so no
    `ParameterizedType` is ever seen (`HashMap.comparableClassFor` finds none and orders tree
    bins of comparable keys by `tieBreakOrder`, which leaves iteration order unchanged);
    `getTypeParameters` and `getGenericParameterTypes` are cut;
  - `getExceptionTypes` is empty and `Method.toString` has no throws clause
    (`NewInstanceExpr`'s `exclasses` feed only the class writer, which the evaluator has not).
    Reversed for the Java forms' classes: F25 recorded a program's and the interpreter's Exceptions attributes (the `E`
    records of `go/arbace/jrt/classdata.ae`), and since F27 (JCS240 (a), doc/classes/JAVA-DEFERRED-TRIAGE.md, "As built:
    F27 (write-ahead)") j2g writes them for every class it translates, the JDK's too (`arbace.classes.annot/throws-lines`,
    `class-data`'s `:throws`), so that java.rmi's `Util.checkMethod` sees the JDK's remote interfaces declare
    `RemoteException`; jrt's hand-written classes keep none (their member tables have no throws), nor do Clojure's
    evaluated fns;
- **Modules and packages** as run-time objects (`Module`, `Package`), the security manager.
- **Finalization** (V8), thread groups and priorities (V10).
- **Locales** (amendment R17, accepted 2026-10-08; refines JAVA-SURFACE.md decision 2): the
  default locale is `en_US` (`Locale.getDefault()`, for every `Locale.Category`), as a JVM
  started in an English, US environment has it, so that `Formatter` takes its `Locale.US` path
  for grouping, which needs no `DecimalFormat` (cut). Its data is the root locale's
  (`DecimalFormatSymbols`, the number patterns), with the currency `$`/`USD` for the United
  States and `¤`/`XXX` otherwise. `String.toLowerCase(Locale)` and `toUpperCase(Locale)` apply
  the root locale's mapping for every locale: no Turkish, Azerbaijani or Lithuanian rules.
  Since java.time (amendment TM4, accepted 2026-10-10) the number patterns and java.time's text,
  patterns, week rules and zone names come from java.base's CLDR data of the root and English
  locales, through jrt's own Java providers (§4.1). Since java.text (amendments TL2, TL5, TL7,
  accepted 2026-10-11) `Locale` and `DecimalFormatSymbols` are jdk26u's, the default locale comes
  from the system properties `user.language=en`, `user.country=US` (jrt's, overridable with
  `JAVA_TOOL_OPTIONS`), the locale data are java.base's and the selected jdk.localedata locales'
  (§4.1), and `String`'s Locale overloads apply Turkish and Azerbaijani's i (still no Lithuanian
  rules).
- **Charsets** (amendment R18, accepted 2026-10-08; V9): three only, UTF-8, ISO-8859-1 and
  US-ASCII, with JDK 26's names and aliases; `Charset.forName` throws
  `UnsupportedCharsetException` for any other legal name (`UTF-16` included, and
  `StandardCharsets.UTF_16*` are left out), and the `String` constructors and `getBytes` taking
  a name throw `UnsupportedEncodingException`. Encoders and decoders (`java.nio.charset`'s
  coders) are cut; `java.nio`'s heap buffers are in the world since amendments RD3, RD4 (§4.1).
  **Six since amendment S6** (accepted 2026-10-09): `UTF-16`, `UTF-16BE` and `UTF-16LE`
  are added (`sun.nio.cs.UTF_16`, `UTF_16BE`, `UTF_16LE`, extending `Unicode`, with JDK 26's
  names and aliases, and `StandardCharsets.UTF_16*`), coded as jdk26u's
  `UnicodeDecoder`/`UnicodeEncoder` with `String`'s REPLACE (a byte-order mark read by `UTF-16`
  at the start, big-endian without one, and written by its encoder before a non-empty string;
  unpaired surrogates and a trailing odd byte as U+FFFD). The stream adapters of jrt's own Java
  (`InputStreamReader`, `OutputStreamWriter`, §9.4) still code the first three only and throw
  `UnsupportedOperationException` for the others.

## 13. Performance

Measured on this machine (AMD EPYC 7763, linux/amd64, go1.27.1 from `/root/tamago-go`,
`go test -bench -cpu 1`, `GOAMD64=v1`), with the experiments in `.tmp/j2g-exp/` (scratch, not
tracked; the programs are described with each number). The numbers are per operation and
include the benchmark loop.

### 13.1 Dispatch and type tests

| operation | ns | experiment |
|---|---:|---|
| direct call of a non-inlined function | 1.9 | `dispatch`, `CallDirectNoinline` |
| Go interface call, one receiver type | 3.5 | `CallIfaceMono` |
| Go interface call, two types alternating | 4.1 | `CallIfacePoly` |
| Go interface call, three types in a pseudo-random order | 10.2 | `HashViaObjIface` (branch misprediction, as for any indirect call) |
| explicit vtable call (class pointer → table → function) | 1.9 | `VtableCall` (the table loads hoisted out of the loop by gc: a lower bound; §13.2 compares the two models on real work) |
| `any` → interface assertion, then call, two types | 4.4 | `CallAnyAssertIfacePoly` |
| the same, three types random | 14.7 | `HashViaAnyAssert` |
| `instanceof` interface (comma-ok assertion), two types | 1.9 | `InstanceofIfacePoly` |
| `instanceof` leaf class (pointer type assertion) | 1.3 | `InstanceofConcretePoly` |
| up-cast interface → interface (`convI2I`) | 2.2 | `UpcastIfaceToIfacePoly` |
| up-cast interface → `any` | 1.1 | `UpcastIfaceToAnyPoly` |
| up-cast pointer → interface | 0.6 | `UpcastConcreteToIface` |
| nil-preserving up-cast pointer → `any`: per-type method / generic / plain | 0.97 / 1.43 / 0.95 | `UpPerType`, `UpGeneric`, `UpRaw` |
| field read on a pointer | 0.65 | `FieldConcrete` |
| field read through a class interface's accessor, one type | 1.95 | `FieldViaAccessorMono` |

Choices: Go interfaces for dispatch (an indirect call either way, §13.2; they give type tests
and the itab cache for free); `any` for `Object` (up-casts to `Object` are the most frequent
conversion and the cheapest); pointers for leaf classes (direct, inlinable calls and field
reads, the largest win, §5.3); nil-preserving conversions as generated methods, not generics.

### 13.2 References: interface values or thin pointers

The alternative object model makes every reference a one-word pointer to a header holding a
class pointer, with explicit vtables and interface tables and `unsafe` casts. A model of both
(`model`: a 1M-element cons list of boxed longs, built and walked through an `ISeq` interface; a
32-way trie of depth 3 indexed at random):

| | interface values (chosen) | thin pointers |
|---|---:|---:|
| build 1M conses with boxed longs | 100 ms, 64 MiB | 100 ms, 56 MiB |
| walk the list | 4.6 ms | 4.9 ms |
| trie lookup (`nth`) | 57 ns | 54 ns |
| `Object[]` slot | 16 bytes | 8 bytes |

Speed is the same; thin pointers save memory where references dominate (an `Object[32]` vector
node is 512 bytes against 256) and make every reference CAS-able and tear-free (§8.3, §9.2), but
need `unsafe` in all translated code, an interface dispatch of jrt's own and the loss of Go's
type tests. §16 Q1.

### 13.3 Exceptions and threads

| operation | ns | experiment |
|---|---:|---|
| a call | 2.0 | `exc`, `PlainCall` |
| the same call inside a `try` (function literal, `defer`, `recover`), not throwing | 9.0 | `TryNoThrow` |
| inside `try`/`finally`, not throwing | 6.0 | `TryFinallyNoThrow` |
| throw and catch, one frame deep | 305 | `TryThrowCatch` |
| throw and catch, 20 frames deep | 795 | `TryThrowCatchDepth20` |
| capture a stack trace (`runtime.Callers`) | 240 | `CallersCapture` |
| goroutine id from `runtime.Stack` (the stopgap) | 2,970 | `GoidRuntimeStack` |
| `ThreadLocal` through that id and a `sync.Map` | 3,110 | `ThreadLocalViaGoidSyncMap` |
| `currentThread()` through the runtime slot | 3.7 | `gls`, `CurrentThread`, with the runtime patch as an overlay |

A JVM throw with a stack trace costs about a microsecond too; Clojure's runtime does not use
exceptions for ordinary control flow, so the 9 ns of an entered `try` matters more than the
throw. The slot is 800 times faster than the stopgap, which would cost about 3 µs on every
dynamic var access while bindings exist.

### 13.4 Statics, locks, allocation

| operation | ns | experiment |
|---|---:|---|
| static field read, no guard / with an inlined `C_Init()` guard | 0.32 / 0.39 | `exc`, `StaticGetNoGuard`, `StaticGetGuardInline` |
| non-inlined static method, without / with guard at entry | 1.9 / 2.2 | `StaticGetUnguardedCall`, `StaticGetGuardedCall` |
| `sync.Mutex` lock and unlock | 5.5 | `SyncMutexLockUnlock` |
| thin lock in the header (CAS), lock and unlock | 5.0 | `ThinLockUnlock` |
| allocate a 16-byte object (a boxed `Long`) | 20 | `alloc`, `AllocLong16` |
| allocate a 64-byte object (a `Cons`: header and three references) | 31 | `AllocCons56` |
| build 1M conses with a large live heap, `GOGC=100` / `GOGC=400` | 100 / 53 ms | `model`, `FatBuildList` |

Allocation is the main expected cost against the JVM (whose TLAB allocation is a pointer bump):
Clojure allocates freely (seqs, boxed numbers, persistent updates). Remedies, in order: `GOGC`
(and `GOMEMLIMIT`) tuned by jrt at start (halved the build time above), fewer allocations in
hot paths (the evaluator's environments, plan step 7), and Go's profile-guided optimization
(all three done in step 7: O1, O2, EC4, O5, below). Boxing follows Java (`Long.valueOf` caches
-128 to 127); a larger cache is allowed
by Java's specification and would be a jrt choice, not j2g's.

**The entry guard, measured** (amendment W3, accepted 2026-10-09). On Go benchmarks of
translated functions, the guard at a static method's entry cost more than the 0.3 ns above: it
kept gc from inlining small static methods (`Integer.rotateLeft` into `Murmur3`), so
`Murmur3.hashLong` took 9.4 ns with it and 3.7 without, `hashUnencodedChars` 36.5 and 26.3.
§6.2's benign initialization removes it where that cannot be observed.

**The collector, decided by step 7a** (amendment O1, accepted 2026-10-10, closing D7;
SPEED-NOTES.md, "Step 7a"). With Go's defaults the mark workers took about 60% of all CPU (64
processors), and a program with a small live heap collected hundreds of times a second (Go's 4
MiB minimum heap). jrt's package initialization sets `GOGC=200` unless `GOGC` is set, and a
64 MiB minimum heap unless `ARBACE_MIN_HEAP_MB` sets another (0: none): a ballast, a byte slice
never written and without pointers, so neither scanned nor resident, raising the collector's
goal as a JVM's initial heap does (Go has no minimum-heap setting; `GOMEMLIMIT` only lowers the
goal). **The start's collector** (amendment U4, accepted 2026-10-09, EXEC-NOTES.md): while the
program starts, until `Main.main` has loaded `arbace.main`, the main package runs the collector
at `GOGC=400` unless `GOGC` is set, then restores jrt's setting. **The first
collection** (quick-start-0101, a decision, not ruled) comes only at 256 MiB of heap, the ballast's 64 in it, and those settings hold
from its end; a `GOGC` in the environment holds from the start (SPEED-NOTES.md, "The first collection"). Arrays of references and
strings are one allocation (O2, §5.9, §7.5); the 16-byte slots stay (§13.2's thin pointers not
taken). `bin/j2g-perf`'s workloads went from 3.7-49 times the JVM's time to 2.3-32 times.

**Profiles and profile-guided builds** (amendments O7 and O5, accepted 2026-10-10).
`ARBACE_CPUPROFILE=FILE` and `ARBACE_MEMPROFILE=FILE` write Go's CPU and heap profiles of any
program run under `jrt.RunMain`; allocation sampling is off otherwise (its stack walks cost
about 2% on the evaluator's deep stacks). `bin/arbace-go --build --pgo` runs the host's
executable on `test/arbace-go-pgo.ae` with a CPU profile and builds every executable again
with `go build -pgo` (`bin/build-go --pgo FILE` for other programs): gc devirtualizes and
inlines the hot interface calls, 5-15% on the executable. Opt-in for ordinary builds; the
freeze's executables are built with it.

### 13.5 Floating point

gc fuses `x*y + z` into a fused multiply-add on arm64 (`FMADDD`, `FMADDS`) and on amd64 with
`GOAMD64=v3` (`VFMADD231SD`), and not with `GOAMD64=v1`; `float64(x*y) + z` is never fused
(checked with `go build -gcflags=-S`, experiment `fma`). Java forbids fusion, so j2g converts
every floating-point product explicitly (§7.4). The conversion costs nothing where no fusion
would happen.

Every product, not only one written as an addition's operand (queue 674, 2026-12-16): Go may fuse
"possibly across statements", and its specification's own example fuses `t = x*y; r = t + z`. gc's
arm64 rules (`cmd/compile/internal/ssa/_gen/ARM64.rules`, the `useFMA` lines) fuse a product, or
its negation (`FNMULD`: `-(x*y)`, `(-x)*y`), that is either operand of an addition or subtraction:
`FMADD`, `FMSUB`, `FNMADD`, `FNMSUB`. Measured on arm64 with go1.27.1: gc fuses the product through
a local, a compound assignment, a field store read back, an array element and an inlined call as
well. So only a product that is itself the operand of a product or a quotient could go unconverted;
j2g converts those too, at no cost. The fixture `test/j2g/fixtures/FxFma.ae` holds each shape, its
inputs in static fields so that gc cannot fold them, and its results recorded on the frozen JVM:
every shape gives 0.0, where fused it gives 2^-54 (2^-26 in `float`). `test-fma` (bin/j2g-unit)
checks that each of its 18 products is converted. Built for arm64 from j2g's printed Go, the
fixture's methods give the JVM's results; with the conversions removed they differ in all 22
values, with 11 fused instructions. A scan of stage 0 (arm64) finds fused instructions in jrt and
lang only where `Math.fma` is inlined (`Math_Fma_D_D_D__D`'s `math.FMA`; `RandomSupport`'s
Gaussian and exponential samplers call `Math.fma`, as the JDK's code does).

### 13.6 Code size and compile time

A synthetic package shaped like j2g's output (`big`: 1,200 classes in random single-inheritance
hierarchies, 30 methods each, implementation methods, forwarders for every inherited method,
class interfaces with markers, 117,181 functions, 451,498 lines of Go) compiles as one package in
34 s with 6 GB of peak memory, and links to a 60 MB executable when reflection keeps every
method (4.5 MB when only reachable code is kept). The real closure was smaller when this was
measured (422 JDK classes and 774 runtime classes, most with far fewer methods, most of them
leaves; it has grown since, to 835 JDK files on 2026-10-11, §4.1): jrt as one package is within
gc's means. Member tables keep every method they list reachable, which is why §5.11 lists
public members only.

### 13.7 Choices and alternatives

| choice | cost | alternative considered |
|---|---|---|
| Go interfaces for dispatch, forwarders | code size (forwarders), 2 words per reference | explicit vtables over thin pointers (§13.2, Q1) |
| leaf classes as pointers | a closed-world analysis, recomputed as a whole | interfaces for every class: an interface call per field access of another object (§13.1) |
| `any` for `Object` | an assertion for `Object`'s methods on `Object`-typed values | `jrt.Object_I`: direct `hashCode`/`equals`, but 2.2 ns instead of 1.1 for every up-cast |
| lazy class initialization with guards | about 0.07-0.3 ns per guarded access | Go's eager package initialization: cannot express `RT`'s cycles (§6.2) |
| exceptions as panics | 9 ns per entered `try` | Go-style error results on every call: the normal path pays everywhere |
| monitors in the header word | 8 bytes per object (shared with the identity hash) | a `sync.Mutex` per object (8 bytes more); an external table (a map operation per lock) |

## 14. Coverage

These tables check the spec against the Java forms spec and the analyzer's output.

### 14.1 Declarations (classes/SPEC.md §4)

| Java forms | j2g |
|---|---|
| `defclass` (class, `^:interface`, `^:enum`, `^:record`, `^:annotation`) | §4.5, §5.2-§5.5, §7.13 |
| record components | fields, accessors, canonical constructor from the analyzer; §7.13 |
| `:extends`, `:implements`, `:permits`, `:type-params`, `:package` | struct embedding and class interface; markers; nothing (sealing is checked by the analyzer; a class a permits clause does not name refused as the JVM refuses it, `checks/sealed-violations`, doc/classes/SPEC.md §4.13); erased; the Go package by §4.2 |
| modifiers `public` `protected` `private` (package access) | checked by the analyzer; `Modifiers` in the member tables; private methods non-virtual (§5.4); package-private pairs across packages (§4.4) |
| `static` | package members (§4.4, §6.1) |
| `final` | classes: leaves (§5.3); fields: nothing beyond §8.3; methods: dispatch as others; locals, parameters: nothing |
| `abstract` | no Go method, no allocation function (§5.2, §5.4) |
| `synchronized` | §8.1 |
| `native` | jrt natives (§9.1) |
| `transient` | nothing (serialization cut) |
| `volatile` | atomic field types (§8.2) |
| `default`, `sealed`, `non-sealed`, `strictfp`, `deprecated`, `synthetic`, `bridge` | default methods (§5.5); nothing; nothing; nothing (Java has no other floating point mode, nor has this spec, §7.4); `Modifiers`; as members; bridges (§5.4) |
| annotations | dropped (§12) |
| `field`, initializer | §5.2, §6.1, §7.13 |
| `method`, overloads, untyped methods, `:throws` | §4.4 names from the analyzer's descriptor; checked exceptions are not analyzed (as javac's don't run) |
| `constructor`, `(super. ...)`, `(this. ...)`, `(.super o ...)` | §5.2, §7.12 |
| `initializer`, `static-initializer` | folded by the analyzer (§5.2, §6.2) |
| member classes, `anon`, `letclass` | §7.12 |
| `constants` | §7.13 |
| `defmodule`, `defpackage` | nothing (§4.5) |
| member macros | expanded by the analyzer |

### 14.2 Code (classes/SPEC.md §5)

Every row of classes/SPEC.md §5.1's table is in §7.1. Further:

| Java forms | j2g |
|---|---|
| names in class bodies (§5.2) | resolved by the analyzer; Go names §4.4 |
| `^:mutable`, `^:const`, exact primitive types, reference tags (§5.3) | §7.3; tags that were checkcasts are `C_Cast` |
| literals, constant expressions (§5.4) | §7.4, §6.1 |
| conversions, erasure casts, conditions, branch types (§5.5) | §7.4, §5.7, §5.10; branches typed by the analyzer |
| qualifying types, accessibility, overloads, constants, array `clone`, null checks (§5.6) | the analyzer's; §7.6, §5.9, §5.6 |
| control flow, `for-each`, forms that do not complete (§5.7) | §7.7 |
| `switch`, patterns (§5.8) | §7.8 |
| exceptions, `with-resources`, `locking`, `java-assert` (§5.9) | §7.9, §8.1, §7.13 |
| `java-str` (§5.10) | §7.5 |
| arrays (§5.11) | §5.9 |
| `lambda`, `method-ref` (§5.12) | §7.11 |
| Clojure inside class bodies (§5.13) | §7.14 |

### 14.3 The analyzer's nodes

The node kinds `arbace.classes.analyze` produces (the `:op`s of `emit` and `emit-extra`; checked against the analyzer's
source for queue 709, 2026-12-17: these 52 kinds and no others, `:truth`, `:deser-indy` and `:param0` no longer among them):

| `:op` | Go forms |
|---|---|
| `:const` | a literal, a pooled string, a jrt float variable (§7.4, §7.5) |
| `:local`, `:set-local` | the variable; `set!` |
| `:this-path`, `:outer-param-path` | `t`/`this`; a chain of `F_this_0` reads (§7.12) |
| `:class-lit` | `C_class`, jrt's primitive and array classes |
| `:get-field`, `:set-field` | field access, atomic for volatile (§7.6, §8.2) |
| `:get-static`, `:set-static` | `C_f`, guarded (§6.2) |
| `:invoke` (`:static`, `:virtual`, `:interface`, `:special`) | a package function call; a method call; a `super`/private call on the struct (§5.4) |
| `:new`, `:ctor-call` | `C_New_...`; the constructor body's superclass or `this.` call (§5.2) |
| `:new-array`, `:array-init`, `:aget`, `:aset`, `:alength` | §5.9 |
| `:arith`, `:compare`, `:convert` | §7.4 |
| `:cast`, `:instance?`, `:null-checked` | §5.7; `Objects.requireNonNull` as called |
| `:not`, `:and`, `:or`, `:nil?`, `:identical?`, `:bool=` | `not`, `and`, `or`, `(== x nil)`, §5.8's identity, `==` (a test of a non-boolean, Clojure's truth, is the condition's: code.ae's `cond-expr`, nil and `Boolean` tests) |
| `:if`, `:do`, `:let`, `:loop`, `:recur`, `:label`, `:break`, `:return` | §7.2, §7.3, §7.7 |
| `:try`, `:throw`, `:monitor` | §7.9, §8.1 |
| `:switch`, `:if-instance` | §7.8 |
| `:for-each` | §7.7 |
| `:java-str` | §7.5 |
| `:assert` | §7.13 |
| `:lambda`, `:method-ref`, `:fi-adapter` | §7.11 (`:fi-adapter`, Clojure's conversion of a `fn` to a functional interface, is `F_Fn` around the `FnInvokers` invoker the analyzer chose, amendment E5); a serializable one is the same node with `:serializable` (its class implements `java.io.Serializable`, registered with `SerialLambdas` as javac's `$deserializeLambda$` would find it when that class is translated: code.ae's serial lambdas, JCS169) |
| `:var-deref`, `:var-invoke` | calls of `Var`'s methods on the class's synthetic var fields (§7.14) |
| `:none` | nothing (a form that does not complete) |

### 14.4 Class file attributes and flags

None of classes/SPEC.md §8.2-§8.3's attributes and flags exist in Go. What they meant is kept
as: access flags in `Modifiers` (§5.11); `ConstantValue` as Go constants (§6.1); `Code` as the
translation of §7; `Signature`, annotations, `MethodParameters`, `Deprecated` dropped (generic
reflection, annotations and parameter names are cut, §12); `InnerClasses`, `EnclosingMethod`,
`NestHost` in `Declaring` and the modifiers of nested classes; `PermittedSubclasses`, `Record`
in `Kind` and the record's members; `BootstrapMethods` unnecessary (§12); `Exceptions` dropped
(`getExceptionTypes` is not used by the closure).

## 15. Worked examples

Written by hand from the current `arbace/lang` sources, as j2g should produce them. Only the
interesting members are shown; every class also has its `Ref`, `GetClass__Class`,
`ToString__String` and markers (§2), its member table (§5.11), and its file's `in-ns` and
`go/file` forms. Forms in `arbace/lang` qualify jrt's names with `jrt/`.

**Checked.** A prototype (`.tmp/j2g-proto/`, scratch) holds §15.1's `Murmur3` forms and §15.4's
`Delay.realize` and `deref` as written here (and `LazySeq.sval`'s control code, on a `Delay`),
the `Reduced` of §2, `Util`'s class initialization, a three-class
hierarchy with implementations, forwarders and a `super` call (§5.4), and a minimal hand-written
jrt (header, `String` over UTF-16, `Throwable`, `Catch` with the run-time error mapping of
§7.9.5, `ClassInit`, `Volatile`, `RefArray`). `bin/build-go` prints and builds it for
linux/amd64 and linux/arm64; both executables print the same, and `hashInt`, `hashLong` and
`hashCombine` give the JVM Arbace's values (`(Murmur3/hashInt 42)` is -1134849565,
`(Murmur3/hashLong 1234567890123)` 1740798302, `(Util/hashCombine 17 99)` -1640530319). The
inherited `describe` of the hierarchy's leaf calls the leaf's `area` through `this`; `Util`'s
initializer runs once; a `nil` receiver, an index out of bounds and a division by zero arrive in
Java's `catch` as `NullPointerException`, `ArrayIndexOutOfBoundsException` and
`ArithmeticException("/ by zero")`; the `return` from inside `try`/`finally` runs the `finally`
code first.

### 15.1 `Murmur3`: statics, constants, arithmetic

```clojure
(defclass ^:public ^:final Murmur3
  (field ^:private ^:static ^:final ^int seed 0)
  (field ^:private ^:static ^:final ^int C1 (unchecked-int 0xcc9e2d51))
  (field ^:private ^:static ^:final ^int C2 0x1b873593)
  (method ^:public ^:static hashInt ^int [^int input]
    (if (== input 0)
        0
        (let [k1 (Murmur3/mixK1 input) h1 (Murmur3/mixH1 seed k1)] (Murmur3/fmix h1 4))))
  (method ^:public ^:static hashLong ^int [^long input]
    (if (== input 0)
        0
        (let [low (unchecked-int input)
              high (unchecked-int (unsigned-bit-shift-right input 32))
              ^:mutable k1 (Murmur3/mixK1 low)
              ^:mutable h1 (Murmur3/mixH1 seed k1)]
          (set! k1 (Murmur3/mixK1 high))
          (set! h1 (Murmur3/mixH1 h1 k1))
          (Murmur3/fmix h1 8))))
  (method ^:public ^:static hashOrdered ^int [^Iterable xs]
    (let [^:mutable ^int n 0
          ^:mutable ^int hash 1]
      (for-each [x xs]
        (set! hash (unchecked-add-int (unchecked-multiply-int 31 hash) (Util/hasheq x)))
        (set! n (unchecked-inc-int n)))
      (Murmur3/mixCollHash hash n)))
  (method ^:private ^:static mixK1 ^int [^:mutable ^int k1]
    (set! k1 (unchecked-multiply-int k1 C1))
    (set! k1 (Integer/rotateLeft k1 15))
    (set! k1 (unchecked-multiply-int k1 C2))
    k1)
  (method ^:private ^:static fmix ^int [^:mutable ^int h1 ^int length]
    (set! h1 (bit-xor-int h1 length))
    (set! h1 (bit-xor-int h1 (unsigned-bit-shift-right-int h1 16)))
    (set! h1 (unchecked-multiply-int h1 (unchecked-int 0x85ebca6b)))
    (set! h1 (bit-xor-int h1 (unsigned-bit-shift-right-int h1 13)))
    (set! h1 (unchecked-multiply-int h1 (unchecked-int 0xc2b2ae35)))
    (set! h1 (bit-xor-int h1 (unsigned-bit-shift-right-int h1 16)))
    h1)
  ;; mixH1, mixCollHash, hashUnordered, hashUnencodedChars alike
  )
```

```clojure
(go/type Murmur3 (struct jrt/Object))

(go/const ^{:tag int32 :val 0} Murmur3_seed 0)
(go/const ^{:tag int32 :val -862048943} Murmur3_C1 -862048943)
(go/const ^{:tag int32 :val 461845907} Murmur3_C2 461845907)

(go/func Murmur3_HashInt_I__I ^int32 [^int32 input]
  (if (== input 0)
    (return 0)
    (let [k1 (Murmur3_MixK1_I__I input)
          h1 (Murmur3_MixH1_I_I__I 0 k1)]            ; seed: a constant, inlined
      (return (Murmur3_Fmix_I_I__I h1 4)))))

(go/func Murmur3_HashLong_J__I ^int32 [^int64 input]
  (if (== input 0)
    (return 0)
    (let [low (conv int32 input)
          high (conv int32 (conv int64 (>> (conv uint64 input) 32)))
          k1 (Murmur3_MixK1_I__I low)
          h1 (Murmur3_MixH1_I_I__I 0 k1)]
      (set! k1 (Murmur3_MixK1_I__I high))
      (set! h1 (Murmur3_MixH1_I_I__I h1 k1))
      (return (Murmur3_Fmix_I_I__I h1 8)))))

(go/func Murmur3_HashOrdered_Iterable__I ^int32 [^jrt/Iterable xs]
  (let [^int32 n 0
        ^int32 hash 1]
    (do
      (let [it (.Iterator__Iterator xs)]
        (while (.HasNext__Z it)
          (let [x (.Next__O it)]
            (set! hash (+ (* 31 hash) (Util_Hasheq_O__I x)))
            (set! n (+ n 1))))))
    (Murmur3_MixCollHash_I_I__I hash n)))

(go/func Murmur3_MixK1_I__I ^int32 [^int32 k1]
  (set! k1 (* k1 -862048943))
  (set! k1 (jrt/Integer_RotateLeft_I_I__I k1 15))
  (set! k1 (* k1 461845907))
  k1)

(go/func Murmur3_Fmix_I_I__I ^int32 [^int32 h1 ^int32 length]
  (set! h1 (bit-xor h1 length))
  (set! h1 (bit-xor h1 (conv int32 (>> (conv uint32 h1) 16))))
  (set! h1 (* h1 -2048144789))
  (set! h1 (bit-xor h1 (conv int32 (>> (conv uint32 h1) 13))))
  (set! h1 (* h1 -1028477387))
  (set! h1 (bit-xor h1 (conv int32 (>> (conv uint32 h1) 16))))
  h1)
```

- `Murmur3` has only constants: its initialization is trivial (§6.2), so there is no
  `Murmur3_Init` and no guard. `Util` and `Integer` have non-trivial initialization: their
  static methods begin with their guards, and callers do nothing.
- The constants are `go/const`s; their uses are the analyzer's inlined values (`0` for `seed`,
  the folded `-862048943` for `(unchecked-int 0xcc9e2d51)`), never a Go expression gc would fold
  and reject.
- `int` multiplication wraps in Go as in Java; `>>>` is a shift of the `uint32` (`uint64`)
  conversion; constant shift counts are already masked.
- The `for-each` over an `Iterable` is the iterator loop in a block of its own (`do`), so that
  `it` does not collide with a later declaration; `x` is declared inside the loop body. Reads of
  the locals `hash` and `n` need no temporaries around the call `Util_Hasheq_O__I` (a callee
  cannot change a Java local, §7.2).
- A `NullPointerException` for a `nil` `xs` comes from Go's call on a nil interface.

### 15.2 `Util`: an interface, anonymous classes, class initialization

```clojure
(defclass ^:public Util
  (method ^:public ^:static equiv ^boolean [k1 k2]
    (cond
      (identical? k1 k2) true
      (some? k1)
        (cond
          (and (instance? Number k1) (instance? Number k2))
            (Numbers/equal (cast Number k1) (cast Number k2))
          (or (instance? IPersistentCollection k1) (instance? IPersistentCollection k2))
            (Util/pcequiv k1 k2)
          :else (.equals k1 k2))
      :else false))

  (defclass ^:public ^:interface EquivPred
    (method equiv ^boolean [this k1 k2]))

  (field ^:static ^EquivPred equivNull
    (anon EquivPred []
      (method ^:public equiv ^boolean [this k1 k2] (nil? k2))))
  ;; equivEquals, equivNumber, equivColl alike

  (method ^:public ^:static hashCombine ^int [^:mutable ^int seed ^int hash]
    (set! seed
          (bit-xor-int seed
                       (unchecked-add-int
                         (unchecked-add-int (unchecked-add-int hash (unchecked-int 0x9e3779b9))
                                            (bit-shift-left-int seed 6))
                         (bit-shift-right-int seed 2))))
    seed))
```

```clojure
(go/type Util (struct jrt/Object))

(go/type Util_EquivPred
  (interface jrt/Object_I
    (Is_Util_EquivPred [])
    (Equiv_O_O__Z ^bool [^any k1 ^any k2])))

(go/var ^Util_EquivPred Util_equivNull)
;; Util_equivEquals, Util_equivNumber, Util_equivColl alike

(go/var ^jrt/ClassInit Util_init)

(go/func Util_Init []
  (when (not (.Done Util_init))
    (.Run Util_init Util_clinit)))

(go/func Util_clinit []
  (set! Util_equivNull (Util_1_New))
  (set! Util_equivEquals (Util_2_New))
  (set! Util_equivNumber (Util_3_New))
  (set! Util_equivColl (Util_4_New)))

(go/func Util_Equiv_O_O__Z ^bool [^any k1 ^any k2]
  (Util_Init)
  (cond
    (== k1 k2) (return true)
    (!= k1 nil) (cond
                  (and (jrt/Number_InstanceOf k1) (jrt/Number_InstanceOf k2))
                  (return (Numbers_Equal_Number_Number__Z (jrt/Number_Cast k1) (jrt/Number_Cast k2)))
                  (or (IPersistentCollection_InstanceOf k1) (IPersistentCollection_InstanceOf k2))
                  (return (Util_Pcequiv_O_O__Z k1 k2))
                  :else (return (jrt/Equals k1 k2)))
    :else (return false)))

(go/func Util_HashCombine_I_I__I ^int32 [^int32 seed ^int32 hash]
  (Util_Init)
  (set! seed (bit-xor seed (+ hash -1640531527 (<< seed 6) (>> seed 2))))
  seed)

;; Util$1, the anonymous EquivPred of equivNull: a leaf class without outer instance
(go/type Util_1 (struct jrt/Object))

(go/func Util_1_New ^{:tag (* Util_1)} [] (addr (lit Util_1)))

(go/method Equiv_O_O__Z ^bool [^{:tag (* Util_1)} t ^any k1 ^any k2] (== k2 nil))

(go/method Is_Util_EquivPred [^{:tag (* Util_1)} t])
```

- `Util`'s static field initializers make its initialization non-trivial: `Util_clinit` runs
  them in textual order, `Util_Init` guards every static method of `Util`. Inside them, `Util`'s
  own statics need no guard.
- `identical?` of two `any` values is Go's `==`; both are interface values holding pointers.
- `Number` has subclasses, so it is an interface type (`jrt.Number_I`); `instance?` and `cast`
  are its generated functions. `(.equals k1 k2)` on an `Object`-typed receiver is jrt's
  `Equals`, which asserts `jrt.Object_I` (§5.8).
- The `cond` arms in return context return; Go's `else if` chain is the `cond`.
- The anonymous classes are created in a static context: no `F_this_0`. Their constructor
  (`Object`'s) is empty.
- `hashCombine`'s left-nested additions are one n-ary Go form, Java's association kept.

### 15.3 `PersistentVector`: a leaf class, a nested class, an inner anonymous class

```clojure
(defclass ^:public PersistentVector
  :extends APersistentVector
  :implements [IObj IEditableCollection IReduce IKVReduce IDrop]
  (defclass ^:public ^:static Node
    :implements [Serializable]
    (field ^:public ^:final ^:transient ^{:tag (AtomicReference Thread)} edit)
    (field ^:public ^:final ^Object/1 array)
    (constructor ^:public [this ^{:tag (AtomicReference Thread)} edit ^Object/1 array]
      (set! (.-edit this) edit)
      (set! (.-array this) array)))
  (field ^:static ^:final ^{:tag (AtomicReference Thread)} NOEDIT (AtomicReference. nil))
  (field ^:public ^:static ^:final ^Node EMPTY_NODE (Node. NOEDIT (new Object/1 32)))
  (field ^:final ^int cnt)
  (field ^:public ^:final ^int shift)
  (field ^:public ^:final ^Node root)
  (field ^:public ^:final ^Object/1 tail)
  (field ^:final ^IPersistentMap _meta)
  (field ^:public ^:static ^:final ^PersistentVector EMPTY
    (PersistentVector. 0 5 EMPTY_NODE (new Object/1 [])))
  (field ^:private ^:static ^:final ^IFn TRANSIENT_VECTOR_CONJ
    (anon AFn [] ...))                                    ; PersistentVector$1
  (constructor [this ^int cnt ^int shift ^Node root ^Object/1 tail]
    (set! (.-_meta this) nil)
    (set! (.-cnt this) cnt)
    (set! (.-shift this) shift)
    (set! (.-root this) root)
    (set! (.-tail this) tail))
  (method ^:final tailoff ^int [this]
    (if (< cnt 32)
        0
        (bit-shift-left-int (unsigned-bit-shift-right-int (unchecked-subtract-int cnt 1) 5) 5)))
  (method ^:public arrayFor ^Object/1 [this ^int i]
    (if (and (>= i 0) (< i cnt))
        (if (>= i (.tailoff this))
            tail
            (let [^:mutable node root]
              (loop [^int level shift]
                (when (> level 0)
                  (set! node
                        (cast Node
                              (aget (.-array node)
                                    (bit-and-int (unsigned-bit-shift-right-int i level) 0x01f))))
                  (recur (unchecked-subtract-int level 5))))
              (.-array node)))
        (throw (IndexOutOfBoundsException.))))
  (method rangedIterator ^Iterator [this ^:final ^int start ^:final ^int end]
    (anon Iterator []
      (field ^int i start)
      (field ^int base (unchecked-subtract-int i (unchecked-remainder-int i 32)))
      (field ^Object/1 array
        (when (< start (.count PersistentVector/this)) (.arrayFor PersistentVector/this i)))
      (method ^:public hasNext ^boolean [this] (< i end))
      (method ^:public next [this]
        (if (< i end)
            (do
              (when (== (unchecked-subtract-int i base) 32)
                (set! array (.arrayFor PersistentVector/this i))
                (set! base (unchecked-add-int base 32)))
              (let [i-1 i] (set! i (unchecked-inc-int i)) (aget array (bit-and-int i-1 0x01f))))
            (throw (NoSuchElementException.))))
      (method ^:public remove ^void [this]
        (throw (UnsupportedOperationException.)))))
  ;; ...
  )
```

```clojure
(go/type PersistentVector
  (struct APersistentVector
          ^int32 F_cnt
          ^int32 F_shift
          ^{:tag (* PersistentVector_Node)} F_root
          ^{:tag (* jrt/RefArray)} F_tail
          ^IPersistentMap F__meta))

(go/type PersistentVector_Node
  (struct jrt/Object
          ^{:tag (* jrt/AtomicReference)} F_edit
          ^{:tag (* jrt/RefArray)} F_array))

(go/var ^{:tag (* jrt/AtomicReference)} PersistentVector_NOEDIT)
(go/var ^{:tag (* PersistentVector_Node)} PersistentVector_EMPTY_NODE)
(go/var ^{:tag (* PersistentVector)} PersistentVector_EMPTY)
(go/var ^IFn PersistentVector_TRANSIENT_VECTOR_CONJ)
(go/const ^{:tag int64 :val -7896022351281214157} PersistentVector_serialVersionUID -7896022351281214157)
(go/var ^jrt/ClassInit PersistentVector_init)

(go/func PersistentVector_Init []
  (when (not (.Done PersistentVector_init))
    (.Run PersistentVector_init PersistentVector_clinit)))

(go/func PersistentVector_clinit []
  (set! PersistentVector_NOEDIT (jrt/AtomicReference_New_O nil))
  (set! PersistentVector_EMPTY_NODE
        (PersistentVector_Node_New_AtomicReference_O1 PersistentVector_NOEDIT
                                                      (jrt/NewRefArray jrt/Object_class 32)))
  (set! PersistentVector_EMPTY
        (PersistentVector_New_I_I_PersistentVector_Node_O1 0 5 PersistentVector_EMPTY_NODE
                                                          (jrt/RefArrayOf jrt/Object_class)))
  (set! PersistentVector_TRANSIENT_VECTOR_CONJ (PersistentVector_1_New)))

(go/func PersistentVector_New_I_I_PersistentVector_Node_O1 ^{:tag (* PersistentVector)}
  [^int32 cnt ^int32 shift ^{:tag (* PersistentVector_Node)} root ^{:tag (* jrt/RefArray)} tail]
  (PersistentVector_Init)
  (let [t (addr (lit PersistentVector))]
    (.Ctor_I_I_PersistentVector_Node_O1 t cnt shift root tail)
    t))

(go/method Ctor_I_I_PersistentVector_Node_O1
  [^{:tag (* PersistentVector)} t ^int32 cnt ^int32 shift ^{:tag (* PersistentVector_Node)} root
   ^{:tag (* jrt/RefArray)} tail]
  (.Ctor (.-APersistentVector t) t)       ; super(): APersistentVector's body, this = the object
  (set! (.-F__meta t) nil)
  (set! (.-F_cnt t) cnt)
  (set! (.-F_shift t) shift)
  (set! (.-F_root t) root)
  (set! (.-F_tail t) tail))

(go/method Tailoff__I ^int32 [^{:tag (* PersistentVector)} t]
  (if (< (.-F_cnt t) 32)
    (return 0)
    (return (<< (conv int32 (>> (conv uint32 (- (.-F_cnt t) 1)) 5)) 5))))

(go/method ArrayFor_I__O1 ^{:tag (* jrt/RefArray)} [^{:tag (* PersistentVector)} t ^int32 i]
  (if (and (>= i 0) (< i (.-F_cnt t)))
    (if (>= i (.Tailoff__I t))
      (return (.-F_tail t))
      (let [node (.-F_root t)]
        (do
          (let [^int32 level (.-F_shift t)]
            (label :L1
              (while true
                (when (> level 0)
                  (set! node (PersistentVector_Node_Cast
                               (aget (.-A (.-F_array node))
                                     (bit-and (conv int32 (>> (conv uint32 i) (bit-and level 31))) 31))))
                  (set! level (- level 5))
                  (continue :L1))
                (break :L1)))))
        (return (.-F_array node))))
    (panic (jrt/Thrown (jrt/IndexOutOfBoundsException_New)))))

(go/method RangedIterator_I_I__Iterator ^jrt/Iterator [^{:tag (* PersistentVector)} t ^int32 start ^int32 end]
  (PersistentVector_2_New_PersistentVector_I_I t start end))

;; PersistentVector$2, the anonymous Iterator of rangedIterator: an inner class capturing two locals
(go/type PersistentVector_2
  (struct jrt/Object
          ^int32 F_i
          ^int32 F_base
          ^{:tag (* jrt/RefArray)} F_array
          ^{:tag (* PersistentVector)} F_this_0
          ^int32 F_val_start
          ^int32 F_val_end))

(go/func PersistentVector_2_New_PersistentVector_I_I ^{:tag (* PersistentVector_2)}
  [^{:tag (* PersistentVector)} this_0 ^int32 start ^int32 end]
  (let [t (addr (lit PersistentVector_2))]
    (.Ctor_PersistentVector_I_I t this_0 start end)
    t))

(go/method Ctor_PersistentVector_I_I
  [^{:tag (* PersistentVector_2)} t ^{:tag (* PersistentVector)} this_0 ^int32 start ^int32 end]
  (set! (.-F_val_start t) start)                        ; captures and outer instance first,
  (set! (.-F_val_end t) end)                            ; before the superclass constructor
  (jrt/Objects_RequireNonNull_O__O (.Ref this_0))
  (set! (.-F_this_0 t) this_0)
  (set! (.-F_i t) (.-F_val_start t))                    ; then the field initializers
  (set! (.-F_base t) (- (.-F_i t) (% (.-F_i t) 32)))
  (if (< (.-F_val_start t) (.Count__I (.-F_this_0 t)))
    (set! (.-F_array t) (.ArrayFor_I__O1 (.-F_this_0 t) (.-F_i t)))
    (set! (.-F_array t) nil)))

(go/method HasNext__Z ^bool [^{:tag (* PersistentVector_2)} t]
  (< (.-F_i t) (.-F_val_end t)))

(go/method Next__O ^any [^{:tag (* PersistentVector_2)} t]
  (if (< (.-F_i t) (.-F_val_end t))
    (do
      (when (== (- (.-F_i t) (.-F_base t)) 32)
        (set! (.-F_array t) (.ArrayFor_I__O1 (.-F_this_0 t) (.-F_i t)))
        (set! (.-F_base t) (+ (.-F_base t) 32)))
      (let [i_1 (.-F_i t)]
        (set! (.-F_i t) (+ (.-F_i t) 1))
        (return (aget (.-A (.-F_array t)) (bit-and i_1 31)))))
    (panic (jrt/Thrown (jrt/NoSuchElementException_New)))))

(go/method Remove__V [^{:tag (* PersistentVector_2)} t]
  (panic (jrt/Thrown (jrt/UnsupportedOperationException_New))))

(go/method ForEachRemaining_Consumer__V [^{:tag (* PersistentVector_2)} t ^jrt/Consumer action]
  (jrt/Iterator_ForEachRemaining_Consumer__V t action))   ; Iterator's default method

(go/method Is_Iterator [^{:tag (* PersistentVector_2)} t])
```

- `PersistentVector` is not final, but nothing extends it: a leaf, so `*PersistentVector`
  everywhere, `tailoff` a direct (inlined) call, `cnt` a direct field read. `APersistentVector`
  has subclasses (`PersistentVector`, `AMapEntry`, `SubVector`): it is a struct embedded here
  and an interface type elsewhere. `PersistentVector`'s own forwarders for the methods it
  inherits from `APersistentVector` and `AFn` (about forty) are not shown.
- `Node` is a static nested class and a leaf; `AtomicReference` (a jrt shim) too.
- The class initialization runs the four static initializers in order. `EMPTY`'s allocation
  calls `PersistentVector_Init` again from inside the initialization: the same thread, so it
  returns at once and the half-initialized class is used, as on the JVM.
- `arrayFor`'s `loop` is a labeled `while true`, `recur` an assignment and `continue`, its
  bindings in a block of their own. The checked `cast` to `Node` is `PersistentVector_Node_Cast`,
  the read of `Object[]` an element of `[]any`. `(throw ...)` is a `panic`, which is also what
  Go requires to end a function with results.
- The anonymous `Iterator` stores its captures (`val$start`, `val$end`) and the outer instance
  (`this$0`, null-checked as the analyzer emits it) before the superclass constructor, then runs
  its field initializers; `PersistentVector/this` is `F_this_0`. Its `i-1` local is munged to
  `i_1`. It inherits `forEachRemaining` from `Iterator` as a default method, hence the forwarder.
- In the constructor, `(< (.-F_val_start t) (.Count__I ...))` needs no temporary although a call
  follows the field read: `val$start` is final and already assigned (§7.2).

### 15.4 `Delay` and `LazySeq`: exceptions and `finally`

```clojure
(defclass ^:public Delay
  :implements [IDeref IPending]
  (field val)
  (field ^Throwable exception)
  (field ^IFn fn)
  (field ^:volatile ^Lock lock)
  (method ^:private realize ^void [this]
    (let [l lock]
      (when (some? l)
        (.lock l)
        (try
          (when (some? fn)
            (try (set! val (.invoke fn)) (catch Throwable t (set! exception t)))
            (set! fn nil)
            (set! lock nil))
          (finally (.unlock l))))))
  (method ^:public deref [this]
    (when (some? lock) (.realize this))
    (when (some? exception) (throw (Util/sneakyThrow exception)))
    val))
```

```clojure
(go/type Delay
  (struct jrt/Object
          ^any F_val
          ^jrt/Throwable_I F_exception
          ^IFn F_fn
          ^{:tag (jrt/Volatile jrt/Lock)} F_lock))

(go/method Realize__V [^{:tag (* Delay)} t]
  (let [l (.Load (.-F_lock t))]
    (when (!= l nil)
      (.Lock__V l)
      (let [exc ((fn [] :results [^jrt/Throwable_I exc]
                   (defer (jrt/Catch (addr exc)))
                   (when (!= (.-F_fn t) nil)
                     (let [exc2 ((fn [] :results [^jrt/Throwable_I exc]
                                   (defer (jrt/Catch (addr exc)))
                                   (set! (.-F_val t) (.Invoke__O (.-F_fn t)))
                                   (return)))]
                       (when (!= exc2 nil)                ; catch Throwable: every exception
                         (set! (.-F_exception t) exc2))
                       (set! (.-F_fn t) nil)
                       (.Store (.-F_lock t) nil)))
                   (return)))]
        (.Unlock__V l)                                    ; the finally code
        (when (!= exc nil)
          (panic exc))))))

(go/method Deref__O ^any [^{:tag (* Delay)} t]
  (when (!= (.Load (.-F_lock t)) nil)
    (.Realize__V t))
  (when (!= (.-F_exception t) nil)
    (panic (jrt/Thrown (Util_SneakyThrow_Throwable__RuntimeException (.-F_exception t)))))
  (.-F_val t))
```

`LazySeq.sval` returns from inside a `try` with a `finally`, which needs a control code:

```clojure
(method ^:private ^:final sval [this]
  (let [l lock]
    (when (some? l)
      (.lock l)
      (try (when (some? lock) (.force this) (return sv)) (finally (.unlock l))))
    s))
```

```clojure
(go/method Sval__O ^any [^{:tag (* LazySeq)} t]
  (let [l (.Load (.-F_lock t))]
    (when (!= l nil)
      (.Lock__V l)
      (let [(values ctl rv exc) ((fn [] :results [^int32 ctl ^any rv ^jrt/Throwable_I exc]
                                   (defer (jrt/Catch (addr exc)))
                                   (when (!= (.Load (.-F_lock t)) nil)
                                     (.Force__V t)
                                     (return 1 (.-F_sv t) nil))   ; ctl 1: the method returns rv
                                   (return 0 nil nil)))]
        (.Unlock__V l)
        (when (!= exc nil)
          (panic exc))
        (when (== ctl 1)
          (return rv))))
    (.-F_s t)))
```

- The `volatile` `Lock` field is an interface type, so a `jrt.Volatile`: atomic loads, and a
  store of `nil` that allocates nothing (a nil box).
- Each `try` body is a function literal called in place, with `jrt.Catch` deferred; the
  handlers and the `finally` code run after it, in the method. The inner `catch Throwable`
  catches everything, so it needs no test.
- `finally` runs on every path: after normal completion, after the `return` (control code 1,
  performed only after `unlock`), and before rethrowing an exception with `panic`.
- `(throw (Util/sneakyThrow ...))`: `sneakyThrow` throws itself (its generic `sneakyThrow0`
  rethrows the `Throwable`); the `panic` after it is never reached but keeps Go's termination
  rules and Java's meaning.

### 15.5 A lambda and an enum switch

From `Compiler$QualifiedMethodExpr.methodOverloads`, whose static method has the parameters
`methodName` and `kind` (an enum `MethodKind` with the constants `CTOR`, `INSTANCE`, `STATIC`):

```clojure
(lambda Predicate ^boolean [^Executable m]
  (.equals (.getName m) methodName))
(lambda Predicate ^boolean [^Executable m]
  (switch kind
    STATIC (arbace.lang.Compiler/isStaticMethod m)
    INSTANCE (arbace.lang.Compiler/isInstanceMethod m)
    false))
```

```clojure
(addr (lit jrt/Predicate_Fn
        :Fn (fn ^bool [^any m0]
              (let [m (jrt/Executable_Cast m0)]
                (.Equals_O__Z (jrt/NN (.GetName__String m)) (.Ref methodName))))))

(addr (lit jrt/Predicate_Fn
        :Fn (fn ^bool [^any m0]
              (let [m (jrt/Executable_Cast m0)]
                (switch (.-F_ordinal kind)
                  (case [2] (return (Compiler_IsStaticMethod_Executable__Z m)))
                  (case [1] (return (Compiler_IsInstanceMethod_Executable__Z m)))
                  (default (return false)))))))
```

and, generated once in jrt for `java.util.function.Predicate`:

```clojure
(go/type Predicate_Fn (struct Object ^{:tag (func [any] [bool])} Fn))

(go/method Test_O__Z ^bool [^{:tag (* Predicate_Fn)} t ^any x] ((.-Fn t) x))
(go/method And_Predicate__Predicate ^Predicate [^{:tag (* Predicate_Fn)} t ^Predicate other]
  (Predicate_And_Predicate__Predicate t other))
;; Negate__Predicate, Or_Predicate__Predicate alike; Is_Predicate; GetClass__Class (Predicate$$Lambda) ...
```

- The lambda's instantiated parameter type `Executable` is cast from the erased `Object`, as
  `LambdaMetafactory`'s adaptation does; `Executable` has subclasses (`Method`,
  `Constructor`), hence the interface type `jrt.Executable_I` its `Cast` returns.
- The function literal captures `methodName` and `kind`, parameters that Java requires to be
  effectively final.
- `getName` returns a `String` (a pointer), the receiver of `equals`: `jrt.NN` checks it
  (§5.6; the argument has no side effect, so checking before it is evaluated is the same).
- `MethodKind` is an enum without constant bodies, so final, a leaf: `kind` is a pointer and
  `F_ordinal` a field promoted from `jrt.Enum`; the switch is on the ordinals of the closed
  world (`STATIC` is 2), and a `nil` `kind` is a `NullPointerException` from the field read.

## 16. Open questions

**Settled (2026-10-08):** the user accepted all 23 recommendations; they are part of the spec.

**Amendments (2026-10-08).** Implementing jrt (B1a step 3) raised 25 proposed amendments to
this spec, in [JRT-NOTES.md](JRT-NOTES.md), whose three phases numbered them independently
(phase 1 A1-A10; phase 2b A11-A19; phase 2a A11-A16). This spec renames them by phase:
**J1-J10** (jrt's core, phase 1's A1-A10), **R11-R19** (reflection and the shims, phase 2b's
A11-A19) and **T11-T16** (threads, concurrency and the host, phase 2a's A11-A16), keeping each
number. The user accepted all of them on 2026-10-08, with the deviations V11-V13 (§3.2) and the
reduced scope of §12, and BUILD.md's B6 (`--print-only`, `--tests`, `--module`). They are
folded into the text above, marked "(amendment Xn, accepted 2026-10-08)" where they apply:

- **Phase 1 (J):** J1 `ClassInfo.Go`, function and table fields set in an `init` function:
  §5.11. J2 a non-leaf class's constructor bodies take `this C_I`: §5.2, §5.4. J3 the array
  API (`NewMultiArray` with the array class, `Copy`, `IndexOutOfBounds`, `Arraycopy`,
  `Array_NewInstance_Class_I__O`): §5.9, §11. J4 the frame table and the demangler: §7.9.6. J5
  the API additions: §11. J6 implicit `NullPointerException`s with a null message: §7.9.5,
  §9.1, V11. J7 the header and lock word layout: §8.1. J8 `Object_New`, `ClearHeader`: §5.8.
  J9 the stand-in files: §4.3. J10 `Enum`'s promotable methods and `clone`: §5.4, §7.13, §9.1.
- **Phase 2b (R):** R11 the tables' value convention, boxing in jrt: §5.11, §10.1. R12 the
  member tables' format: §5.11. R13 no `Proxy.newProxyInstance`, `AdaptFn` and `FromFn` on
  every `@FunctionalInterface` interface: §5.11, §7.11, §10.1, §12. R14 the API additions: §11.
  R15 j2g's list of classes with declared members (`java.util.Random`): §5.11, Q13. R16 no
  annotations but `FunctionalInterface`, generic reflection as plain `Class` objects, no
  exception types: §5.10, §12 (declaration annotations kept since F14's first slice, 2026-11-08:
  §12's note). R17 the default locale `en_US` with root data: §12. R18 three
  charsets: §12, V9. R19 `standin_reflect.ae` among the stand-ins: §4.3.
- **Phase 2a (T):** T11 `RegisterGoType` and `Unsafe`'s offsets: §5.11, §9.2. T12
  `AtomicInteger` and `AtomicLong` embed `Object` until `Number` is translated: §5.3. T13 the
  threads API (`CurrentThread`, `RunMain`, `Go`, `RunnableOf`, `WaitNonDaemon`, the interrupt
  token, `Thread_defaultHandler`): §7.9.6, §8.4, §10.6, §11. T14 the host interface as
  implemented: §9.4, §11. T15 the runtime patch's forms in `overlay/go/runtime/`: §9.3, Q19.
  T16 monitors take a Java object's header by address; about 14 ns uncontended: §8.1, V13.
- **Deviations and scope** (accepted with them): V11 (J6), V12 (`SoftReference` strong, from
  phase 2a's notes), V13 (T16); §12's `Proxy` (R13), annotations and generic reflection (R16),
  locales (R17), charsets (R18).

Where amendments meet each other or the text they amend, this is what holds:

- J10 wins over §9.1's "`Enum`'s final methods" as the promotable set: `Enum.clone` is final
  but forwarded to, not promoted.
- R11 replaces §5.11's original invokers, which boxed and unboxed themselves: boxing and
  widening are jrt's (`Box`, `Unbox`), the invokers take Go representations.
- R13 extends §7.11: adapters are generated for every `@FunctionalInterface` interface, not
  only those a lambda targets, since `AdaptFn` needs their `FromFn`.
- T11 proposed `RegisterGoType` or, alternatively, a `reflect.Type` field of `ClassInfo`; phase
  2b added no such field, so `RegisterGoType`, as implemented, holds (§9.2).
- T13 and T16 supersede phase 1's stopgap (thread numbers from `runtime.Stack`'s goroutine id,
  §8.4) and its cost (8,900 ns per uncontended monitor): the slot gives 3.6 ns per thread
  number, and V13's 14 ns replaces both that and §8.1's and Q8's estimate of about 5 to 10 ns.
  J7's inflation of a thread number beyond 22 bits stays, unreached with T13's recycling.
- T16 wins over phase 1's `MonitorEnter`, which asserted `jrt.Object_I` and rejected non-Java
  values: a monitor requires a Java object, as j2g's output guarantees.
- R18 (three charsets) is a scope cut under V9, which phase 2b's notes cite for it; V9 is
  widened to name it.
- The two lists' shared numbers A11-A16 are kept apart by the prefixes alone: R11-R16 and
  T11-T16 are unrelated amendments.
- J5, R14 and T11, T13, T14 all add to §11's table, which now lists the API as implemented.

**Amendments (2026-10-09).** Implementing j2g (B1a step 4) raised 20 more, in
[J2G-NOTES.md](J2G-NOTES.md), whose sections numbered them independently: the core (phase 1)
A1-A8, phase 2A P2A-1..4, phase 2B B1-B8. This spec renames them by source: **C1-C8** (the
core's A1-A8; renamed so as not to clash with JRT-NOTES's A1-A19 above), **P1-P4** (phase 2A's
P2A-1..4) and **E1-E8** (phase 2B's B1-B8, the evaluator boundary; renamed so as not to clash
with BUILD.md's amendments B5, B6), keeping each number. The user accepted all of them on
2026-10-09, together with [EVAL-PLAN.md](EVAL-PLAN.md)'s Q1-Q7 as recommended, which are cited
as "EVAL-PLAN Qn" to keep them apart from this section's questions. They are folded into the
text above, marked "(amendment Xn, accepted 2026-10-09)" or "(EVAL-PLAN Qn, decided
2026-10-09)":

- **The core (C), from J2G-NOTES "j2g, phase 1":** C1 indexed static initializers in variants:
  §4.6. C2 slices restrict code, not the world, and operation-level `J2g_Missing` stubs: §4.1,
  §4.3, §11. C3 replaced stand-ins with non-trivial initialization initialized eagerly: §4.3,
  §6.3. C4 cut classes and reflected marker interfaces: §4.1, §5.7. C5 `String.format` generated
  by j2g: §11. C6 the rename table's entry `Jdk_ByteArray`: §4.4. C7 records' object methods in
  Go, with j2g's helpers: §7.13, §11. C8 the second hoisting rule: §7.2.
- **Phase 2A (P), from J2G-NOTES "j2g, phase 2A":** P1 variants' `^:native` methods and member
  classes: §4.6, §9.1, §11. P2 reflective roots (reachability does not follow reflection):
  §4.1, §5.11, §10.6. P3 dropped fields and their constant-`null` stores: §4.1. P4 `RT`'s
  stream vars over the host and its class lookup with one loader: §9.4, §10.3.
- **Phase 2B (E), from J2G-NOTES "j2g, phase 2B":** E1 variants of nested classes by binary
  name: §4.6. E2 erased packages (`j2g/erase`): §4.6, §10.1. E3 the evaluator's classes, one
  `EvalFn` over `RestFn`: §10.2. E4 `Dyn` as built (`DynClass`, the nominal check as an
  interface assertion, jrt's `Dynamic`, `DefineDynamic`, `Class.Descriptor`, `Compiler$Dyn`'s
  natives): §5.12, §10.4, §11, V9. E5 `FromFn` written in `arbace/lang`, `:fi-adapter`: §5.11,
  §7.11, §14.3. E6 natives in their class's package: §9.1. E7 the root spec `CLASS$*`: §4.1. E8
  the analyzer's `clj-fi-method` asks the declaration of a class from source: §4.1.
- **EVAL-PLAN's decisions on the boundary (§10):** Q1 primitive fns boxed (`primInterface` nil
  in the Go build): §10.2. Q2 the REPL's world roots every public member of every built-in
  class: §10.6. Q3 one `EvalFn` over `RestFn`: §10.2. Q4 a per-thread depth counter,
  `StackOverflowError` at about 10,000 frames: §10.5. Q5 run-time interfaces by `defineClass` of
  an interface kind: §10.4, §12. Q6 the Clojure fn and line per frame in stack traces: §10.7,
  §7.9.6. Q7 ASM erased by package: §10.1 (as E2).

Where they meet each other or the text they amend, this is what holds:

- C2 refines §4.1's "a reference to any other class is an error": it is reported per method and
  becomes an operation-level stub, failing only if reached at run time; a slice does not remove
  classes from the world.
- C3 is the one exception to §6.3 (no Java code before `main`): the replaced stand-ins with
  non-trivial initialization run their initializers from jrt's `init()`.
- C6 replaces §4.4's "empty for B1a" rename table.
- P1 and E6 differ on where a native of `arbace.lang` lives (P1: jrt's hand-written
  `natives.ae`; E6: the class's own package). Both hold, split by who writes the function:
  j2g-written natives (`Compiler$Dyn`'s) are in the class's package, hand-written ones in jrt,
  called qualified; j2g calls jrt's function when jrt defines one of that name, else the class's
  package's (§9.1).
- P4 and phase 2B's small `RT` and `Reflector` variants overlapped; as merged, P4's variants hold
  and phase 2B adds `makeClassLoader` returning nil (§10.3).
- E2 replaces §10.1's "cut by variants" for ASM: erasure by package, with only the class-loading
  and class-writing paths replaced by name (EVAL-PLAN Q7).
- E3 (EVAL-PLAN Q3) wins over §10.2's example of an `EvalFn`/`EvalRestFn` pair.
- E4 wins over §5.12's nominal check by a compare of Go's type word: it is an assertion to
  `jrt.Dynamic` and `DynImplements`, since jrt's functions cannot name `arbace/lang`'s `Dyn`.
- E5 extends R13: `FromFn` is set by `arbace/lang`'s `j2g_fromfn.go`, not by jrt, for jrt's
  functional interfaces too.
- P2 and EVAL-PLAN Q2 concern reachability (what is translated), not §5.11's member tables
  (what reflection lists): the tables stay "public plus listed" (§16 Q13).
- EVAL-PLAN Q4 fixes §16 Q15's limit at about 10,000 frames. EVAL-PLAN Q5 narrows §12's
  `gen-interface` and V9's "nothing can be defined at run time": interfaces and `Dyn` classes
  are defined through `Compiler$Dyn`, class files never.
- Parts C (the rest of the JDK closure) and D (j2g's quality) of phase 2 may propose more
  amendments; they will be added here under their own prefixes. (They were: K and W, below.)

**Amendments (2026-10-09, phase 2 parts C and D).** Parts C and D of j2g's phase 2 raised 10
more, in [J2G-NOTES.md](J2G-NOTES.md): phase 2C's P2C-1..3 and phase 2D's D1-D7. This spec
renames them **K1-K3** (phase 2C's P2C-1..3) and **W1-W6** (phase 2D's D1-D6), keeping each
number; the letters avoid the prefixes already in use here (C, P, E; EVAL-PLAN's Q and this
section's questions; J, R, T; the deviations V; BUILD.md's B) and, for W, the decisions D1-D6
this spec builds on. The user accepted K1-K3 and W1-W6 on 2026-10-09. D7 (performance: `GOGC`
set at start, arrays of references as one allocation) the user deferred to plan step 7: it is
recorded in §13.4 as planned work, not normative, and has no W number. They are folded into the
text above, marked "(amendment Xn, accepted 2026-10-09)":

- **Phase 2C (K), from J2G-NOTES "j2g, phase 2C":** K1 jrt's own Java under
  `overlay/jdk/java.base`, the JDK's Go-build variants under `overlay/jdk/variants`, and the
  `java-names` table: §4.1, §4.3, §4.6, §9.1, §11. K2 the jrt members j2g writes (`System`'s
  streams and setters, `String.CASE_INSENSITIVE_ORDER`, `String`'s regex methods;
  `printStackTrace()` and uncaught exceptions through `System.err`): §7.9.6, §9.1, §9.4, §11.
  K3 all 64 stand-ins translated in an j2g program, the stand-in files only for jrt's own
  build: §4.3.
- **Phase 2D (W), from J2G-NOTES "Phase 2D":** W1 line positions in the forms and `--line-file`
  builds: §4.3, §7.9.6. W2 pattern switches as a labeled `if` chain, with `MatchException`
  wrapping: §7.8. W3 benign-initialization guard elision: §6.2, §13.4. W4 the name checks,
  across Java packages, as errors: §4.4. W5 the race report and `bin/j2g-race`: §8.3. W6
  `--program`: §10.6.

Where they meet each other or the text they amend, this is what holds:

- K2 supersedes P4's interim streams (`RT$HostWriter`, `RT$HostReader` and their natives, §9.4,
  §9.1, §11): `*out*`, `*err*`, `*in*` are `RT`'s own, over `System`'s translated streams. P4's
  class lookup with one loader (§10.3) stays. §4.6's example of a member class with natives
  keeps `RT$HostWriter` as the form's illustration only.
- K2 makes T14's "`System.in`, `out` and `err` are defined with `InputStream` and
  `PrintStream`" precise: j2g writes them into jrt's package, and jrt's own build has none.
- K2 extends C5: `String.format` is no longer the only jrt member j2g writes; the same rule
  (`j2g_support.go`, only when the classes are translated) covers K2's.
- K1 replaces §4.6's location of the JDK's variants (`go/arbace/jrt/variants/`, never used) with
  `overlay/jdk/variants/`, and widens §4.1's JDK input beyond JAVA-SURFACE.md's measured
  closure (184 files) to `bin/jrt-convert`'s 223.
- K3 replaces J9's "the stand-in files are deleted": they are kept for jrt's own build, and C3's
  replacement removes all of them from an j2g program.
- W4 replaces §4.4's renaming of package-private pairs (`_pp_`) with an error, and compares Java
  packages, not Go packages; the rename table stays one entry (C6; later sets add entries:
  S1, FS4, RD5, TM7, SC2, §4.4).
- W1 keeps J4's frame table as it is: lines come from gc's line tables, not from the table.
- W3 refines §6.2's "at the start of every static method of `C`": not where `C`'s
  initialization is benign and the method reads none of its class's or superclasses' statics.
- W6 replaces §10.6's hand-written `main`: j2g writes the main package, which calls
  `arbace.lang.Main.main`.

**Amendments (2026-10-09, B1a step 5: the evaluator).** Step 5 raised 20 more, in
[EVAL-NOTES.md](EVAL-NOTES.md), whose phases numbered them independently: phase 1 (the core,
loading `arbace.core`) V1-V8, phase 2A (types made at run time) A1-A4, phase 2B (jrt's surface
for the REPL) B1-B8. They are renamed **M1-M8** (phase 1's V1-V8), **X1-X4** (phase 2A's A1-A4)
and **S1-S8** (phase 2B's B1-B8), keeping each number: V collides with this spec's deviations
(§3.2, V1-V13), A with JRT-NOTES's A1-A19, B with BUILD.md's and J2G-NOTES's B; M, S and X were
used by no spec (nor U, Y, Z). The user accepted V1-V8, then A1-A4 and B1-B8, on 2026-10-09,
B7 by keeping the code transcribed from jdk26u under its license (LICENSE.md). Those of this
spec are folded into the text above, marked "(amendment Xn, accepted 2026-10-09)"; the others
went to their own documents:

- **Phase 1 (M), from EVAL-NOTES "Amendments", phase 1:** M1 namespace variants: §10.3. M2
  `getClass` by a field `j2g$class`, a run-time class per fn: §5.11, §10.2. M3 the REPL's cut
  classes and absent members: §4.1. M4 overloads in the JVM's order: §5.11. M5 embedded sources:
  §10.3 (and BUILD.md, "The program's layout": `.build-go-data`). M6 evaluated frames: §10.7, §11. M7
  the JDK variants for `VarHandle` and `SecureRandom`: §4.6, §11. M8 j2g's fixes from the whole
  world: §4.1, §5.11 (and §5.8's identity, which already compares as `any` when the Go types
  differ).
- **Phase 2A (X), from EVAL-NOTES "Phase 2A":** X1 proxies of a class, `DynSub_C`: §5.12, §5.3,
  V9. X2 `proxy` over `Dyn`: §10.4, §12 (and B1-PLAN.md D6, EVAL-PLAN.md §2.5). X3 a duplicate
  method is `ClassFormatError`: §5.12. X4 the oracle covers `proxy`: ORACLE.md.
- **Phase 2B (S), from EVAL-NOTES "Phase 2B":** S1 the rename table's `Sql_Date` and
  `Stream_Tripwire`: §4.4. S2 `bin/jrt-convert`'s other-module files, `REPR_JAVA_PATCH_ALL` and
  `known-differences`: JRT-SOURCES.md (and §4.1's count). S3 `Date` and `ForkJoinTask`
  non-leaf, T12 done, `String`'s `Constable` and `ConstantDesc`: §5.3, §5.4, §9.1. S4 jrt
  members naming translated classes, default-method forwarders: §5.4, §11. S5 the fork-join
  pool: §8.4. S6 six charsets: §12, V9. S7 the code transcribed from jdk26u kept, under its
  license: LICENSE.md. S8 the Java forms compiler's bridges under a subclass's bounds:
  classes/SPEC.md §6 (COMPILER-NOTES.md, amendment 15).

Where they meet each other or the text they amend, this is what holds:

- X1 narrows §5.3's "nothing can subclass a class at run time": nothing but a proxy of a class
  of `proxy-supers`, whose Go type j2g writes ahead of time; leafness stays a property of the
  closed world.
- X1 and X2 reverse D6 and §12 for `proxy` (the user's decision of 2026-10-09);
  `java.lang.reflect.Proxy` and `gen-class` stay out.
- S5 reverses the cut of `ForkJoinPool` (JAVA-SURFACE.md, "What the cut leaves out", under D6).
- S3 completes T12: `AtomicInteger` and `AtomicLong` embed the translated `Number`.
- S4 extends C5 and K2: the members j2g writes into jrt's package now include table entries
  without a Go function (`Date.toInstant`, `from`), which translated code cannot call.
- S6 widens R18 and V9 from three charsets to six; the stream adapters of K2 keep three.
- M5's `ARBACE_PATH` and the embedded sources refine §10.3's "from the file system through the
  host": a namespace not embedded is found only in `ARBACE_PATH`'s directories.
- M6 settles §10.7's open "how they join the translated frames": jrt's frame mapping (§7.9.6)
  replaces the evaluator's Go frames by the evaluated ones.

**Step 5's follow-up** (EVAL-NOTES.md, "Phase 2B follow-up"; accepted by the user 2026-10-09):
Y1 j2g names a jrt-provided class by jrt's registered Go name: §4.4. Y2 `Dyn` implements jrt's
hand-written interfaces with a cast function, with the nominal check: §5.12. Y3 `Semaphore`
hand-written in jrt: §8.4, JAVA-SURFACE.md decision 4. Y4 the harvest keeps `java_interop`'s
proxy assertions: ORACLE.md. Y2 narrows E4's "hand-written jrt interfaces are not covered".

**Step 6** (EXEC-NOTES.md, the executable; accepted by the user 2026-10-09): U1 the image of
prepared namespaces, replayed by `RT.load`: §10.3. U2 a class's identity hash is its name's:
§5.8. U3 the main package's files and `jrt.ImageHooks`: §10.6. U4 the start's collector:
§13.4's step 7 plan (D7). U5 the executable's smoke test in the essential `bin/gate`, on an
executable cached by a hash of its inputs: B1-PLAN.md, "Checks". U1 refines M5's `RT.load`
(an embedded source is replayed when the image holds it); U2 refines §5.8's identity hash for
`Class` objects.

**Proxies of BufferedWriter** (EVAL-NOTES.md, "Proxies of BufferedWriter"; accepted by the user
2026-10-10): Z1 a translated, non-final class of `proxy-supers` is not a leaf, and the list moves
to `arbace.j2g.model` and gains `java.io.BufferedWriter`: §5.3, §5.12. Z1 refines X1 (leafness
is a property of the closed world and of the proxy types j2g adds to it).

**Files** (JRT-NOTES.md, "Files"; accepted by the user 2026-10-10): FS1 files of
`src/java.base/unix/classes` in the closure, KIND `unix`: JRT-SOURCES.md. FS2 `java.nio.file` as
jrt's own `Path`, `Files` and `HostPath`, and no `RandomAccessFile`: JRT-NOTES.md, "Files",
Decisions. FS3 the optional `HostFS`: §9.4. FS4 the rename table's entries for the URL classes
and `java.net.Proxy`: §4.4. FS5 shutdown hooks at the end of `RunMain`: §8.4. FS6 `File`, `URL`
and the `java.nio.file` subset in the closed world, with their variants and the namespace
variants' changes: §4.1, §10.3. FS7 the code transcribed from jdk26u in `HostPath.java` and
`filesystem.ae`: LICENSE.md.

**Sockets** (JRT-NOTES.md, "Sockets (go-net)"; accepted by the user 2026-10-10): NT1
`RT.doInit` loads `arbace.core.server` and starts the servers of the `arbace.server.*`
properties, as the JVM's: §10.6. NT2 `JAVA_TOOL_OPTIONS`' `-D` options as system properties, and
`System.getProperties()`: §9.4, §11. NT3 the code kept from jdk26u in `HostSocketImpl.java` and
the java.net variants: LICENSE.md. NT4 `InetAddress`'s simpler cache: §4.1. NT5 the musl texts of
errors: §9.4. With them the sockets in the closed world, `jrt.NetHost` and `HostNet`'s natives:
§4.1, §9.1, §9.4; B1-PLAN.md D6.

**The JDK's resource data** (JRT-NOTES.md, "The JDK's resource data"; accepted by the user
2026-10-10): RD1 the program embeds the JDK's resource data, and `Class.getResourceAsStream`:
§10.3. RD2 the REPL's world roots no member of a JDK package its module does not export: §10.6.
RD3 jrt's own `InflaterInputStream` over Go's zlib: §4.1. RD4 generated sources beyond the
measured closure's and the resource data, made as the JDK build makes them and compared with its
output: §4.1, JRT-SOURCES.md. RD5 the rename table's `Sun_Normalizer`: §4.4. With them, fixed
(not amended): §6.2's benign initialization counts a static read in a `switch` arm.

**Java forms at the REPL** (CLASSFORMS-REPL.md; accepted by the user 2026-10-10): CF1 a cut
class's constants readable: §4.1. CF2 the Java forms' analysis embedded, with its namespace
variants, loaded without spec checks: §10.3. CF3 Java forms at the REPL interpreted: §10.4,
B1-PLAN.md D6. CF4 `DynClass.CF`, the DynSub types of `class-supers`, the natives of
`Compiler$CFGo`: §5.12. CF5 `generics.edn` embedded: §10.3. CF6 the oracle's `defclass` forms:
ORACLE.md. CF3 reverses D6 for `defclass`; CF4 extends X1 (the classes a proxy may extend gain
`class-supers`).

**The suite's last failures** (EVAL-NOTES.md, "The suite's last failures"; accepted by the user
2026-10-10): SL1 locals clearing in the evaluator and a fn class's fields for its closed-over
locals: EVAL-PLAN §2.1, §10.2. SL2 hinted calls through the member table's invoker:
EVAL-PLAN §2.6. SL3 single tests skipped and per-namespace timeouts in the Go build's suite
reference: EVAL-NOTES.md, "Phase 2C" (the runner). SL6 `arbace.java.api.Clojure` in the program:
§10.6. SL7 library cuts: §4.1. SL1 settles phase 2's "locals clearing" (EVAL-NOTES.md, "A split
for phase 2"); SL2 does part of EVAL-PLAN §2.6's "the invoker directly" ahead of step 7; SL7
extends M3. SL4 (the suite's Java fixtures in a test build) was not taken then, and was
superseded later the same day by FX1; SL5 (D6's namespaces embedded with their classes cut) was
not taken.

**Step 7b** (SPEED-NOTES.md, "The evaluator: closure compilation"; accepted by the user
2026-10-10): EC1 each method of an evaluated fn or deftype compiled at its first call into
`Code` nodes, `long` and `double` locals unboxed in the frame, `recur` by a frame flag:
§10.1, EVAL-PLAN §2, §6. EC2 the direct static calls of `Numbers`, `RT`, `Util` and `Math`
generated into `arbace/lang/go/CompilerOps.ae`: §10.1. EC3 calls of fixed arity without a
seq: EVAL-PLAN §2.2. EC4 frames reused per thread by depth: EVAL-PLAN §2.1. EC5 resolved
members through their invoker (`Evaluator.invokeResolved`, `Compiler_CodeRun_Construct`) and
the `Compiler_Code*` frames in jrt's stack-trace mapping: §10.1, §10.7. EC6 the image stores
the analyzed trees, methods compiled lazily: EXEC-NOTES.md, "The image of prepared
namespaces". EC7 (un-skipping `transducers`' `seq-and-transducer`) not taken. EC1 refines §10.1's
"the evaluator may call one with Go values directly" and EVAL-PLAN Q3's per-arity `invoke`.

**java.util completed** (JAVA-BASE.md, "java.util completed"; accepted by the user 2026-10-10):
JB1 the java.util files of the closure, `util-sources`: JRT-SOURCES.md. JB2 the variants of
`TreeMap`, `BitSet` and `RandomGenerator`, and a replacing member's tags as repr/java writes them:
§4.6. JB3 FromFn's array results: §7.11. JB4 a forked task not yet done runs again: §8.4.
JB5 lambdas with marker interfaces get adapters implementing them: §7.11. JB4 refines S5's "a
task runs once".

**Step 7a** (SPEED-NOTES.md, "Step 7a"; decided by the user 2026-10-10): O1 the collector's
settings, closing D7: §13.4. O2 reference arrays and strings in one allocation: §5.9, §7.5. O4
the dynamic flag: §5.7. O5 profile-guided builds, opt-in, the freeze's executables built with
them: §13.4. O6 a `try` with nothing to catch has no literal: §7.9.2. O7 the profiles: §13.4.
O3 (one shared array from `getParameterTypes`, a deviation) was not taken: jrt keeps Java's
contract, a fresh copy per call. O4 refines §5.8's header (the identity hash is 31 bits beside
the flag).

**Concurrency** (JRT-NOTES.md, "Concurrency"; accepted by the user 2026-10-10): JC1
`VarHandle`s compiled statically to atomic operations, the fields they name volatile in Go:
§8.5. JC2 a `switch` over an enum outside the closed world: §7.8. JC3 the concurrent classes in
the closure: JRT-SOURCES.md. JC4 `ThreadLocalRandom` translated over the Thread's fields
(`Unsafe`): §8.4, §9.2. JC5 the executors translated, `ExecutorService` over a stand-in,
`ForkJoinPool`'s collection methods through jrt's Java: §8.4, §11. JC6
`AbstractQueuedSynchronizer` translated, its waiter and owner volatile: §8.3, §8.4. JC7 jrt's
`ForkJoinPool` an `ExecutorService`, `CompletableFuture`'s delays on threads: §8.4. JC8 the
additions to jrt's hand-written classes (`Thread.State`, `Thread.Builder`, `Future.State`,
`LockSupport`'s blockers, `Unsafe`): §11. JC9 no Go deadlock crash at main's end: §8.4. JC10
`bin/arbace-go`'s gate key covers `test/jrt/jrt_sources.ae`.

**Time** (JRT-NOTES.md, "Time"; accepted by the user 2026-10-10): TM1 java.time in the world,
the ISO chronology alone, its variants: §4.1. TM2 `lib/tzdb.dat` as resource data, an image
file: §10.3. TM3 java.base's CLDR data as generated sources: §4.1, JRT-SOURCES.md. TM4 the
locale providers and `ResourceBundle` as jrt's own Java, the root and English locale data (a
deviation for other locales), `Locale`'s extension queries and constants: §4.1, §9.1. TM5
jdk26u's `TimeZone` family, jrt's `GregorianCalendar` over `ZoneInfo`'s offsets, `Date` in the
default zone: §4.1. TM6 the host's zone (`TimeZone_md.c`'s rules, the optional `HostLinks`) and
clock: §9.4. TM7 the rename table's `Calendar_Era` and the first package-private pair resolved
by a variant: §4.4. TM8 root instance methods as virtual calls, reachability indexed: §10.6. TM9
`bin/jrt-convert`'s shape check takes jrt's own replacing classes from source: JRT-SOURCES.md.
TM4 replaces the hand-written locale shims of R17 with Java (§12); TM8 refines P2 and RD2.

**Size** (JRT-NOTES.md, "Size"; accepted by the user 2026-10-10): SZ1 the executables linked
with `-ldflags=-s -w` (`ARBACE_GO_SYMBOLS=1` keeps the symbols; Go's function table stays, so
panics and Java stack traces are unchanged): `bin/arbace-go`. SZ2 embedded resources
zlib-compressed (`P.z`) when a quarter smaller: §10.3. SZ3 a class's reflective members as a
data table (`MemberTable`) decoded at first use (`EnsureMembers`): §5.11. SZ4
`Dyn` and the `DynSub_C` types embed one `dynCore` with the world's interface methods: §5.12.
Together 107.1 → 61.9 MB on amd64.

**rlwrap** (EXEC-NOTES.md, "Line editing: rlwrap"; accepted by the user 2026-10-10): RL1 the
interactive REPL under rlwrap, `ARBACE_RLWRAP`: §10.6. RL2 the main package's
`rlwrap_linux.go` and `rlwrap_other.go`: §10.6 (U3's files). RL3 the smoke test's
pseudo-terminal check: B1-PLAN.md, "Checks".

**Processes** (JRT-NOTES.md, "Processes"; accepted by the user 2026-10-10): PR1 processes in the
closed world, D6 reversed for them, `arbace.java.shell` and `arbace.java.process` embedded: §4.1,
§10.3, B1-PLAN.md D6. PR2 the optional `HostProc`: §9.4. PR3 jrt's process natives, the pipes in
jrt's file table, `FileDescriptor`'s access for `HostFiles`: §4.1, §9.1. PR4 `Runtime.exec` in
`Runtime`'s member table through `RuntimeExec`: §4.1, §11. PR5 the JVM's texts, search and
status: §9.4. PR6 the jdk26u-derived code: LICENSE.md, §4.1. PR7 bound references to private
methods of non-leaf classes: §7.11.

**Security** (JRT-NOTES.md, "Security"; accepted by the user 2026-10-10): SC1 byte-array view
`VarHandle`s compiled to jrt's `VhView*`: §8.5. SC2 the rename table's `Sun_SecureRandom`: §4.4.
SC3 `com.sun.*` in jrt's Go package: §4.2. SC4 java.security's basics in the closed world, the
SUN and SunJCE providers alone (a deviation), their variants and jrt's own Java, `UUID`'s variant
gone: §4.1, §4.6, JRT-SOURCES.md. SC5 `conf/security/java.security` as resource data, an image
file: §10.3, JRT-SOURCES.md. SC6 `OSHost.RandomBytes` in a Linux-tagged file, `HostRandom`:
§9.4. SC7 (the user's request of 2026-10-10, done on the same branch) the digests' blocks by Go's
`crypto`, as the JVM's intrinsics: §4.1, §4.6. SC4 ends M7's `UUID` variant.

**The suite's Java fixtures** (EVAL-NOTES.md, "The suite's Java fixtures"; JRT-NOTES.md,
"Resources by URL"; accepted by the user 2026-10-10): FX1 the test build, `arbace-tests`, with
the suite's Java fixtures, for `bin/clojure-tests` and `bin/gate --full`: §10.6, B1-PLAN.md D6.
FX2 skipped tests not compiled, and a stand-in `arbace.inspector` for the suite's Go runs:
EVAL-NOTES.md, "Phase 2C" (the runner). FX3 functional interfaces of `let` and `loop` locals:
§10.2, EVAL-PLAN §2.6. FX4 the JVM's errors of `new` of an abstract class and of a stub's
illegal name, `InstantiationError` in the closure: §10.2, EVAL-PLAN §2.5. FX5 the namespace
variant `reflect/java.subst.ae`: §10.3. FX6 resources by URL (`ClassPathResources`, the loaders'
`getResource` and `getResources`, `URLClassLoader` in the world and out of the library cuts,
`VM.isSystemDomainLoader`, the optional `HostExecutable`): §4.1, §9.4, §10.3, §11. FX7
`Files.newDirectoryStream` in jrt's `Files` (entries listed when the stream is opened, a
deviation): JRT-NOTES.md, "Files" and "Resources by URL". FX1 supersedes SL4; FX6 refines M5,
RD1 and SL7.

**Text and locales** (JRT-NOTES.md, "Text and locales"; accepted by the user 2026-10-11): TL1
constant array initializers as data, `jrt.ConstRefArray`: §5.9. TL2 jdk26u's `Locale`, jrt's a
stand-in, `lazy-standins`: §4.3, §12 (R17). TL3 members the support code provides
(`System.getProperties()`, `String.chars`/`codePoints`): §9.1. TL4 java.text, `Locale` and their
closure in the world, jdk.localedata's bundles and the index as inputs, `JRT_LOCALES`: §4.1,
JRT-SOURCES.md. TL5 the providers over the selected locales, the default selection `none` (the
user's decision of 2026-10-11): §4.1. TL6 `BreakIteratorResourceBundle`'s variant: §4.6. TL7
jrt's locale properties, the Turkish and Azerbaijani i, `SoftReference`'s subclass
constructors: §12 (R17), JRT-NOTES.md. TL8 the shape check's known difference in
`Locale.ae`: JRT-SOURCES.md. TL5 revises TM4.

**The box** (BOX-NOTES.md, S1; accepted 2026-10-11): BX1 the program's host
`jrt.ProgramHost` and the box's host: §9.4. BX2 `OSHost`'s network Linux's (`net_linux.ae`):
§9.4. BX3 j2g's view of jrt without other systems' files: §9.4. BX4 the main package's host by
`ProgramHost`, the box's program built from j2g's with `GOOS=tamago`: §10.6. BX5 the
evaluator's yield: `Compiler$CodeRun.tick`, a native counted at every method run and `recur`,
`runtime.Gosched` every 65,536 on TamaGo, which does not preempt (BOX-SURVEY R2), an empty
function on Linux (`boxYield`): SPEED-NOTES.md's closure compiler, jrt's `natives.ae`.

**Reproducibility** (byte-identical builds, B1b S6; accepted 2026-10-11): RP1 a name's
overloads in a member table in the JVM's order only for the classes of the JDK's CDS archive,
by descriptor otherwise (the JVM's order of the others varies run to run): §5.11; the cut
classes' tables ordered by return type too after name and parameters (a bridge's pair): §4.1.
The oracle met it once: `(.schedule sched ^Callable f ...)` on an unhinted `sched`, a
`ScheduledThreadPoolExecutor` (outside the archive), chose `schedule(Callable)` by the order of
the JVM running j2g and `schedule(Runnable)` by descriptor; `test/oracle/forms/concurrency.ae`
now hints `sched`, so that both resolve the call when compiling it.

The 23 questions, each with its recommendation, which the user accepted on 2026-10-08 and the
text above follows:

1. **References.** Go interface values for every non-leaf static type (two words; Go's dispatch,
   type tests and itab caches; no `unsafe`), or one-word pointers to a header with a class
   pointer, explicit vtables and interface tables, and `unsafe` casts (half the memory per
   reference, every reference CAS-able and tear-free, but `unsafe` in all translated code and a
   dispatch of jrt's own)? Measured equal in speed (§13.2). *Recommendation: interface values;
   revisit if memory per reference turns out to matter (vector nodes, maps).*
2. **The Go type of `Object`.** `any` (free up-casts, an assertion for `Object`'s methods), or
   `jrt.Object_I` (direct `hashCode`/`equals`, 2.2 ns instead of 1.1 per up-cast)?
   *Recommendation: `any`.*
3. **Leaf classes as pointers.** Use the closed world's class hierarchy to type every class
   without subclasses as a pointer (direct calls, field reads, inlining), or only declared-final
   classes (stable under additions, but `PersistentVector`, its `Node`, `Delay` and most of
   `arbace.lang` would be interfaces)? *Recommendation: the closed world's leaves; the
   analysis is recomputed by every j2g run.*
4. **Go packages.** One Go package per component of Java packages, grouped as `arbace/jrt` (the
   JDK) and `arbace/lang` (Arbace), or everything in one package (no package boundary, one
   larger compilation), or finer (impossible: `java.lang` and `java.util` form one cycle)?
   *Recommendation: the two packages of §4.2.*
5. **Method names.** Always mangled with the erased descriptor (`Equiv_O_O__Z`: stable, Java's
   dispatch for free, bridges distinct), or bare names where a name has one descriptor in the
   closed world (more readable, but adding an overload anywhere renames methods everywhere,
   hand-written jrt included)? *Recommendation: always mangled.*
6. **Fields as `F_name`.** A prefix keeps Java's spelling and makes fields unable to collide
   with methods, embedded structs and generated members; capitalized names (`Cnt`) read better
   but collide (a field `init`, a field named like a superclass). *Recommendation: `F_`.*
7. **Class initialization.** Lazy per class with JVMS 5.5's protocol and guards (exact, as
   `RT`'s cycles need; 0.07-0.3 ns per guarded access), or eager at start in an order computed
   once (cheaper, but the JVM's order is not a static property and the cycles of `RT`,
   `Compiler` and `Var` need the half-initialized states)? *Recommendation: lazy, with the
   elisions of §6.2 (callee-side guards, none in instance code, none for trivial classes).*
8. **Monitors.** In the header word, a thin lock inflating to a jrt monitor (8 bytes per object,
   shared with the identity hash; 5 ns uncontended), a `sync.Mutex` per object (16 bytes), or
   an external table (no memory per object, a map operation per lock: too slow for the locks of
   `LazySeq` and `Delay`)? *Recommendation: the header word.* (Measured with the slot: about
   14 ns uncontended, §8.1, amendment T16, V13.)
9. **Exceptions.** Panics carrying the Java exception, `try` bodies as function literals with
   control codes (9 ns per entered `try`, 300-800 ns per throw), or Go-style error results on
   every call (no `recover`, but every call pays and every signature changes)?
   *Recommendation: panics.*
10. **Two-word races.** Accept the risk for non-volatile interface fields (§8.3) with j2g's
    report and the race detector, or make every non-final interface field a `jrt.Volatile`
    (safe, but an allocation per store and atomic loads everywhere)? *Recommendation: accept,
    report and test; make a racing field volatile by a variant when one is found.*
11. **CAS on references** (`Unsafe` for `ConcurrentHashMap`, atomics): striped locks in jrt's
    `Unsafe` (CHM translated as decided), or a hand-written CHM over a locked Go map?
    *Recommendation: striped locks, as decision 4 of JAVA-SURFACE.md implies.*
12. **Dynamic objects.** One generated `Dyn` type implementing every interface, with a nominal
    check added to `instance?` and `cast` (0.3 ns), or per-combination types generated ahead of
    time (impossible for `reify` at the REPL)? *Recommendation: `Dyn`.*
13. **Member tables.** Public members of all classes plus declared members of listed classes
    (what Clojure sees; keeps the executable small), or every member of every class (complete
    `getDeclared*`, much larger)? *Recommendation: public plus listed.* (The list so far:
    `java.util.Random`, §5.11, amendment R15.)
14. **Go-build variants.** Variant files with replaced, cut and added members, read only by
    j2g (one source, explicit differences), or edits in `arbace/lang` that work on both
    platforms (no second file, but JVM code paths for Go's sake), or a fork of the runtime for
    Go? *Recommendation: variant files.*
15. **Stack overflow.** The evaluator counts its depth and throws `StackOverflowError` at a limit
    (Clojure's tests and REPL users rely on it), translated code does not count (cost on every
    call); or count everywhere? *Recommendation: the evaluator only, with a limit set so that
    Go's 1 GB stack is never reached by the evaluator's frames.*
16. **Fused multiply-add.** Convert every floating-point product (exact, as Java), or allow
    fusion (faster on arm64, results differing from the JVM in the last bit)?
    *Recommendation: convert, as Java's semantics and the differential tests require.*
17. **String concatenation.** `jrt.Concat` over per-operand conversions (one allocation per
    converted number), or a builder with typed appends (fewer allocations, more forms)?
    *Recommendation: `Concat` first; a builder if profiles show it.*
18. **Lambdas.** One adapter class per functional interface (V4: a lambda's class differs from
    Java's per-site class), or a class per lambda site (javac's naming, much more code)?
    *Recommendation: per interface.*
19. **Where jrt's forms live, and the runtime patch.** jrt's hand-written Go forms as a forms
    root `go/` at the repository's top (`go/arbace/jrt/*.ae`, the layout of BUILD.md), merged
    with j2g's generated tree for the build; the patched runtime files given to the build by an
    overlay option added to `bin/build-go` (an amendment of BUILD.md), the patch held as Go
    forms (the runtime's converted files with the three changes of §9.3). Alternatives:
    hand-written jrt under `arbace/` (which holds Arbace's Clojure namespaces, not Go forms);
    a copy of the whole runtime in the tree. *Recommendation: as described.* (The overlay
    option is BUILD.md's `--overlay`, amendment B5; the patch's forms are in
    `overlay/go/runtime/`, §9.3, amendment T15.)
20. **The module path.** `arbace` (short, no network meaning; Go accepts a dot-less module
    path for a main module, checked), or `github.com/arbace/arbace/...`? *Recommendation:
    `arbace`.*
21. **Stack traces.** Map Go frames to Java frames with a generated table and the forms' lines
    (`--line-file` builds), or show Go's frames as they are? *Recommendation: mapped, as
    Clojure's error reporting reads class and method names from them.*
22. **Receivers that are pointers.** Check them for `nil` at each call unless provably non-null
    (exact `NullPointerException`s), or rely on the callee's first field access (fewer checks,
    but a method that touches no field runs on `nil`)? *Recommendation: check; gc removes
    redundant checks.*
23. **Temporaries for Go's order of evaluation.** Hoist an operand into a temporary whenever a
    later one may have a side effect and it reads mutable state (exact, conservative), or only
    where a static analysis shows the side effect can change that state (fewer temporaries,
    harder to get right)? *Recommendation: the conservative rule of §7.2; gc's register
    allocation makes temporaries free.*

## 17. Sources

- Arbace: `doc/classes/SPEC.md` (the source language; its §5.1 table and §6 derivations),
  `doc/go/SPEC.md` (the target forms), `doc/go/B1-PLAN.md`, `doc/go/JAVA-SURFACE.md` and
  `doc/go/java-surface.edn` (the closure: 422 translated classes with no simple-name collision
  under §4.4's rule, checked with the edn's `:closure`; five native methods; the boundary),
  `doc/go/BUILD.md`; `doc/go/JRT-NOTES.md` (jrt's three phases: the amendments J1-J10, R11-R19,
  T11-T16, the deviations V11-V13 and §12's reduced scope, with their own sources);
  `doc/go/J2G-NOTES.md` (j2g's core and phase 2's parts A to D: the amendments C1-C8, P1-P4,
  E1-E8, K1-K3, W1-W6, and D7's measurements) and `doc/go/EVAL-PLAN.md` (the evaluator's design, its questions Q1-Q7); the variants
  `arbace/lang/go/Compiler.ae`, `RT.ae`, `Reflector.ae` (merged into their bases since SA150) and jrt's `dyn.ae`, `natives.ae`;
  jrt's own Java `overlay/jdk/java.base/` and the JDK's variants `overlay/jdk/variants/`,
  `go/arbace/jrt/files.ae`, `arbace/j2g/out.ae` (`string-regex-methods`, `java-names`,
  `support-forms`), `arbace/j2g/checks.ae`, `arbace/j2g/model.ae` (`benign-init?`);
  `doc/go/JRT-NOTES.md`, "Phase 2C" (the closure grown, the 26 stand-ins).
- The notes whose amendments §16 folds: `doc/go/EVAL-NOTES.md` (the evaluator: M, X, S, Y, Z,
  SL, FX), `doc/go/EXEC-NOTES.md` (the executable: U, RL), `doc/go/SPEED-NOTES.md` (step 7: EC,
  O), `doc/go/CLASSFORMS-REPL.md` (CF), `doc/go/JAVA-BASE.md` (JB), `doc/go/JRT-NOTES.md`'s later
  parts (FS, NT, RD, JC, TM, SZ, PR, SC, TL) and `doc/go/JRT-SOURCES.md` (the closure as grown).
- The Java forms compiler, `arbace/classes/`: `analyze.ae` (the node kinds, `invoke-node`'s
  kinds, `analyze-with-resources`' desugaring into `try` with `:normal-finally`,
  `analyze-lambda`'s instantiated types and captures), `emit.ae` (the contexts `:stmt`,
  `:expr`, `:return`, `children`, the `emit-extra` node kinds), `compiler.ae` (the
  enter-analyze sequence j2g reuses).
- Arbace's runtime: `arbace/lang/Reduced.ae`, `Murmur3.ae`, `Util.ae`,
  `PersistentVector.ae`, `Delay.ae`, `LazySeq.ae`, `RT.ae` (the static initializer that
  loads `arbace/core`), `Var.ae` (`dvals`), `Compiler.ae` (`Expr`, `QualifiedMethodExpr`'s
  lambdas and `MethodKind`); `target/stage2`'s `PersistentVector$2.class` (`javap`: the
  captures `val$start`, `val$end`, `this$0`, the constructor descriptor
  `(Larbace/lang/PersistentVector;II)V`).
- Go, go1.27.1 at `/root/tamago-go`: the language specification (`doc/go_spec.html`: "Order of
  evaluation", "Floating-point operators", "Integer overflow", "Conversions between numeric
  types", "Constant expressions", "Handling panics", "Defer statements", "Type assertions",
  "Comparison operators", "Size and alignment guarantees" on zero-size variables); the memory
  model (`doc/go_mem.html`: atomics sequentially consistent, races on multiword values);
  `src/runtime/runtime2.go` (`type g struct`), `src/runtime/proc.go` (`gdestroy`),
  `src/cmd/compile/doc.go` and the go1.23 linkname rules (push and pull).
- Experiments in `.tmp/j2g-exp/` (scratch): `dispatch` (calls, assertions, conversions),
  `model` (interface values against thin pointers), `exc` (exceptions, goroutine ids, guards,
  locks), `gls` (the runtime patch through `go build -overlay`, on amd64 and arm64 under
  `qemu-aarch64`), `fma` (fusion per architecture), `alloc` (allocation), `big` (a synthetic
  package of j2g's shape), `modpath` (a main module named `arbace`), `leaves.ae` (the leaf
  classes of stage 2's `arbace.lang`); `.tmp/j2g-proto/` (the
  prototype of §15, built with `bin/build-go` for both architectures and compared with
  the JVM Arbace, then `bin/arbace`, later `bin/arbace-j`, on `arbace-for-java-26` since S4).
- JDK: jdk26u (`/root/jdk26u`): `java/util/function/Predicate.java` (default and static
  methods), `java/lang/runtime/ObjectMethods.java` (records' methods), JDK-8273914 (string
  concatenation's order of conversion, fixed in JDK 19). The JVM specification 5.4.3.3 (default
  method selection), 5.4.5 (overriding and package access), 5.5 (initialization); the JLS 5.1.11
  (string conversion), 15.7 (evaluation order), 15.12.4 (method invocation), 15.26
  (assignment), 17.5 (final field semantics).
