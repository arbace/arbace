# jrt: notes

> Names: since 2026-10-17 g2a is repr/go and j2a repr/java (doc/NAMING-SURVEY.md, "Decided"):
> `arbace.g2a.*` is `arbace.repr.go(.*)`, its build `arbace.g2a.build` is `arbace.build.go`;
> `bin/g2a convert` is `bin/repr-go read` (`bin/g2a read`: `read --dump`), `bin/g2a build`
> `bin/build-go`, `bin/g2a-print` `bin/repr-go print`, `bin/g2a-check` `bin/repr-go check`,
> `bin/g2a-convert-tests` and `-print-tests` `bin/repr-go test read` and `test print`,
> `bin/g2a-build-tests` `bin/build-go test`; `G2A_GOROOT` is `ARBACE_GOROOT`, the other `G2A_*`
> `REPR_GO_*`, `J2A_*` `REPR_JAVA_*`; `bin/j2a-check` is `bin/repr-java check`. a2g is j2g
> (`arbace.a2g.*`, `bin/a2g*`, `A2G-SPEC.md`, `A2G_*`, the printed `a2g_*`, `A2g_*`, `a2g/*`: `j2g`
> likewise), and class forms are Java forms (the front end keeps `arbace.classes.*`). This document
> uses the current names throughout, its dated passages included; branch names keep theirs.

jrt is the Go build's Java runtime: hand-written Go forms in `go/arbace/jrt/` (the package
`arbace/jrt`), jrt's own Java and the Go-build variants of JDK classes in `overlay/jdk/`, and
jdk26u's sources that `bin/jrt-convert` converts ([JRT-SOURCES.md](JRT-SOURCES.md)), all
translated by j2g ([J2G-SPEC.md](J2G-SPEC.md)). This file is its record, one part per phase or
branch, in the order the work was done. A later part revises what an earlier one describes;
the earlier text is kept as written then, so read a part with the table below.

## Reading guide and state (2026-10-11)

**State on main** (B1a, before the `arbace-for-golang` freeze): `bin/jrt-convert` translates 835
files (838 as of 2026-10-15; JRT-SOURCES.md, "The closure as grown"); the Go build provides 9,807 of java.base's 17,546
API members (55.9%; [JAVA-BASE.md](JAVA-BASE.md)); `bin/jrt test` passes on amd64 and arm64
(under `qemu-aarch64`). jrt's phases 1, 2a and 2b are B1a step 3's; phase 2C is step 4's (j2g's
parts, J2G-NOTES.md) and phase 2B step 5's (the evaluator's parts, EVAL-NOTES.md): a letter's
case alone does not tell them apart, the step does.

| part | branch, date | revised later by |
|---|---|---|
| Phase 1 (step 3): the core | `jrt-core`, 2026-10-08 | phases 2a and 2b; the stand-ins mostly replaced by translated classes (phase 2C) |
| Phase 2b (step 3): reflection and the remaining shims | `jrt-reflect`, 2026-10-08 | charsets: six since phase 2B (step 5); locales: "Time" (TM4), then jdk26u's `Locale` ("Text and locales", TL5); `Date`'s default zone the host's ("Time", TM5); the `Calendar` and `Timestamp` readers: phase 2B, "Dates"; `UUID`'s MD5 and `SecureRandom`: "Security" (SC4) |
| Phase 2a (step 3): threads, concurrency, `Unsafe`, `System` and the host | `jrt-threads`, 2026-10-08 | the executors and `FutureTask` translated ("Concurrency", JC5), `ThreadLocalRandom` too (JC4); `Semaphore` ("Semaphore"); `CyclicBarrier` translated (phase 2B); `Runtime.exec` ("Processes", PR4); `System.getProperties()` ("Sockets") |
| Phase 2C (step 4): the rest of the JDK closure | `a2g-2c`, 2026-10-09 | its "Not done": "The JDK's resource data" (`Normalizer`, `CharacterName`), "Files" (`File`) |
| Phase 2B (step 5): jrt's surface for the REPL | `eval-2b`, 2026-10-09 | `Instant` and the dates: "Time" |
| Semaphore (step 5 follow-up) | `smalls`, 2026-10-09 | |
| Sockets (go-net) | `go-net`, 2026-10-09 | |
| Files | `go-file`, 2026-10-09 | its "Not done": "Sockets", "Resources by URL" (`URLClassLoader`), FX7 (`Files.newDirectoryStream`) |
| The JDK's resource data | `regex-res`, 2026-10-09 | |
| Monitors: the late deflation | `monfix`, 2026-10-10 | |
| Time | `go-time`, 2026-10-10 | the locale providers: "Text and locales" (TL5) |
| Concurrency | `go-juc`, 2026-10-10 | |
| Size | `gosize`, 2026-10-10 | |
| Processes | `goproc`, 2026-10-10 | |
| Resources by URL | `gofix`, 2026-10-10 | |
| Security | `gosec`, 2026-10-10 | |
| Text and locales | `gotext`, 2026-10-10 and 11 | |
| Modules | `jrt-module-rps55`, 2026-10-25 | |
| java.io, zip and jar | `java-check-jc6b`, 2026-10-26 | |

Each part's amendments were accepted by the user (J2G-SPEC §16 names them by series); the
measurements in each part are its branch's, before merging main unless it says otherwise.

**jrt's files now** (`go/arbace/jrt/`; the tests are `*_test.ae`, the generated files say so):

| files | what | described in |
|---|---|---|
| `object.ae`, `class.ae`, `array.ae`, `enum.ae`, `volatile.ae`, `throwable.ae`, `numconv.ae`, `math.ae`, `fdlibm.ae`, `string.ae`, `stringbuilder.ae`, `codec.ae` | the object model, classes, arrays, exceptions, numbers, strings | phase 1 |
| `monitor.ae`, `threadid.ae`, `thread.ae`, `threadlocal.ae`, `atomic.ae`, `locks.ae`, `executor.ae`, `forkjoin.ae`, `reference.ae`, `unsafe.ae`, `varhandle.ae`, `standin_timeunit.ae`, `standin_executor.ae` | threads and concurrency | phase 2a; "Semaphore"; "Concurrency" |
| `host.ae`, `system.ae`, `tooloptions.ae` | the host interface, `System`, `Runtime`, `JAVA_TOOL_OPTIONS` | phase 2a; "Sockets" |
| `reflect.ae`, `reflect_array.ae`, `reflect_tables.ae`, `members.ae`, `classloader.ae`, `module.ae`, `standin_reflect.ae` | reflection over the member tables, the class loaders, `Module` | phase 2b; "Size" (SZ3); "Modules" |
| `charset.ae`, `locale.ae`, `date.ae`, `text.ae`, `standin_locale.ae` | charsets, `String`'s locale overloads, `Date`, `CDS`' natives | phase 2b; "Text and locales" |
| `access.ae`, `vm.ae`, `natives.ae`, `dyn.ae`, `image.ae`, `tuning.ae` | `SharedSecrets`, `VM`, the translated classes' natives; the evaluator's `Dyn`, the image, the Go runtime's settings | J2G-NOTES.md; EVAL-PLAN.md, EVAL-NOTES.md; EXEC-NOTES.md; SPEED-NOTES.md |
| `files.ae`, `filesystem.ae`, `hostfs.ae`, `hostfs_linux.ae` | the standard streams' and files' natives, `java.io.File` over the host | phase 2C; "Files" |
| `net.ae` | sockets and the name service | "Sockets" |
| `timezone.ae`, `constarray.ae` | `TimeZone`'s and `CRC32`'s natives; constant arrays as data | "Time"; "Text and locales" (TL1) |
| `process.ae`, `hostproc.ae`, `hostproc_linux.ae` | processes | "Processes" |
| `resources.ae`, `resources_linux.ae` | the class path's resources by URL, `HostExecutable` | "Resources by URL" |
| `digests.ae`, `hostrand_linux.ae` | the digests' block functions over Go's crypto, the host's random source | "Security" |
| `standin_lang.ae`, `standin_character.ae`, `manifest.edn`, `manifest_test.ae` | generated: stand-ins, the manifest | phase 1, "Stand-ins", "The manifest" |
| `programhost.ae`, `hostbox_tamago.ae` | (since the box) the program's host: `OSHost` natively, the box's host under TamaGo | BOX-NOTES.md, S1 |
| `net_linux.ae`, `netbox_tamago.ae` | (since the box) the network: natively over Go's `net`, in the box over the monitor's calls | "Sockets"; BOX-NOTES.md, S5 |
| `store.ae`, `store_linux.ae` | (since S3) the store of blobs and refs: the box's over the monitor, natively a directory | BOX-NOTES.md, S3 |
| `spawn.ae`, `spawn_linux.ae`, `spawn_tamago.ae` | (since S7) tool guests, `SpawnHost` | BOX-NOTES.md, S7 |
| `tls.ae` | (since the box) TLS over Go's `crypto/tls`, `jdk.internal.jrt.HostNet`'s natives | BOX-NOTES.md, "TLS (option 2)" |
| `checksum.ae` | (since JC6b) `Adler32`'s and `CRC32C`'s natives | "java.io, zip and jar" |

`overlay/jdk/java.base/` holds jrt's own Java (40 files; 43 as of 2026-10-15),
`overlay/jdk/variants/` the Go-build variants of jdk26u's classes (69); each part names those it added.

# Phase 1 (step 3): the core

B1a step 3 ([B1-PLAN.md](B1-PLAN.md)), first phase: the hand-written core of **jrt**, the Java
runtime under the classes j2g translates ([J2G-SPEC.md](J2G-SPEC.md)), as Go forms
([SPEC.md](SPEC.md)). Phase 1 is the object model, strings, `Math`, exceptions and their
tests; phase 2 adds concurrency (threads, the goroutine-local slot, atomics, locks, `Unsafe`),
`System` and the host, and reflection, on top of the API below.

State (2026-10-08, branch `jrt-core`): the package `arbace/jrt` builds and passes `go vet` for
linux/amd64 and linux/arm64. Its 28 Go tests pass on both architectures: amd64 natively and
arm64 under `qemu-aarch64`, and also under Go's race detector (amd64). About 295,000 cases, and the case
mapping of every code point, are checked against values the JVM computed. The edge's members of the classes phase 1 owns are
implemented except 13, all of them phase 2's or waiting for translated classes (Coverage).

## Structure

| path | what |
|---|---|
| `go/arbace/jrt.ae` | the package file: `ns go.arbace.jrt`, `go/package jrt :path "arbace/jrt"`, `:files`, `:test-files`, one `load` per file (SPEC §4.1) |
| `go/arbace/jrt/object.ae` | the header `Object`, `Object_I`, the identity hash, `Equals`/`HashCode`/`ToString`/`GetClass`, `Object_toString`, `Object_New`, `NN`, `NPE`, `CloneNotSupported` |
| `class.ae` | `Class`, `ClassInfo` and the member table types, `Define`, the registry and `ForName`, primitive and array classes, `ClassCast`, `ClassInit` |
| `array.ae` | the nine array types, their constructors, `RefArray.Store`, `NewMultiArray`, `Array.newInstance`, `Arraycopy` |
| `monitor.ae`, `threadid.ae` | monitors (thin lock, inflation, wait/notify); the current thread's number (phase 1's stopgap) |
| `string.ae`, `stringbuilder.ae`, `codec.ae` | `String`, `StringBuilder`, `StringBuffer`; interning, `Concat`, the `StrOf...` conversions; UTF-8, Latin-1 and ASCII |
| `numconv.ae`, `math.ae` | d2i and the other conversions, the float constants, `Double.toString`/`Float.toString`; `Math`, `StrictMath` (FdLibm's log, pow, cbrt ported) |
| `throwable.ae` | `Throwable`, `Thrown`, `Catch`, the run-time error mapping, stack traces (`FrameInfo`), `StackTraceElement`, `printStackTrace`'s text |
| `enum.ae`, `volatile.ae` | `Enum` and `Record`, the superclasses of j2g's enums and records; `Volatile[T]` |
| `standin_lang.ae`, `standin_character.ae` | **generated** stand-ins for JDK classes j2g will translate (below) |
| `manifest.edn`, `manifest_test.ae` | **generated**: the manifest (J2G-SPEC §9.1) and a test file naming every manifest member by its Go name |
| `*_test.ae` | the tests, Go forms printed as `_test.go` files (SPEC §15 Q14) |
| `bin/jrt` | `build`, `test`, `testdata`, `standins`, `manifest`, `print` (below), and since phase 2a `overlay` |
| `test/jrt/*.ae` | the generators, run on the JVM Arbace: `testdata.ae` (with `testdata_numbers.ae`, `testdata_util.ae`), `standins.ae`, `manifest.ae` |

Hand-written forms are about 4,700 lines (the core) and 1,600 (the tests); with the generated
files the package prints as 13,600 lines of Go.

**Where the forms live** (J2G-SPEC §4.3, §16 Q19, the user's decision): a forms root `go/` at
the repository's top. j2g will write its output into `target/j2g/go/` and the build will merge
the two trees. The module is `arbace` (§4.2, Q20). Hand-written files never begin with
`java_`, `jdk_`, `sun_` or `j2g_`.

**`bin/jrt`** runs the printer through `bin/build-go --print-only --tests --module arbace` (BUILD.md,
amendment B6), which prints the module into `.tmp/jrt-go/mod`. Then:

- `bin/jrt build [--arch amd64|arm64|all]` runs `go build ./...` and `go vet ./...` with BUILD.md's
  environment.
- `bin/jrt test [--arch ...] [--race] [go test flags]` runs `go test`: amd64 natively, arm64 with
  `-exec qemu-aarch64`; `--race` adds the race detector on amd64.
- `bin/jrt testdata [--check]` makes the differential tests' expected values (below).
- `bin/jrt standins` and `bin/jrt manifest` regenerate the generated forms.

**The overlay option** of `bin/build-go` (J2G-SPEC §9.3, Q19) is in, documented as BUILD.md
amendment B5 and checked with the runtime patch of the J2G-SPEC experiments. The patch itself,
as Go forms, is phase 2's.

## The API (J2G-SPEC §11, as implemented)

All in package `arbace/jrt`. Names in **bold** are additions to §11's table (amendment A5, J5
in J2G-SPEC, accepted 2026-10-08).

| group | names |
|---|---|
| object model | `Object` (header; methods `Self_Object`, `HashCode__I`, `Equals_O__Z`, **`ClearHeader`**), `Object_I`, `Object_New`, `Object_class`, `Object_toString`, `Equals`, `HashCode`, `ToString`, `GetClass`, `IdentityHash`, **`CloneNotSupported`** |
| classes | `Class` (Java methods `GetName__String`, `IsInstance_O__Z`, `IsAssignableFrom_Class__Z`, `Cast_O__O`, `GetSuperclass__Class`, `GetInterfaces__Class1`, `GetComponentType__Class`, `GetModifiers__I`, `GetSimpleName__String`, `IsArray__Z` ...; Go methods **`Info`**, **`GoName`**, **`ArrayClass`**), `ClassInfo`, `FieldInfo`, `MethodInfo`, `CtorInfo`, `Define`, **`ForName`**, **`Kind`** (`KindClass` ... `KindPrimitive`), **`Acc...`** (modifier bits), **`Prim_boolean` ... `Prim_void`**, `Class_ForName_String__Class`, `Class_GetPrimitiveClass_String__Class` |
| arrays | `BooleanArray` ... `DoubleArray`, `RefArray` (field `A`, `Comp`; methods `Store`, **`Copy`**), `New...Array`, `NewRefArray`, `NewMultiArray`, `...ArrayOf`, `RefArrayOf`, **`Arraycopy`**, **`IndexOutOfBounds`**, `System_Arraycopy_O_I_O_I_I__V`, `System_IdentityHashCode_O__I`, `Array_NewInstance_Class_I__O` |
| class initialization | `ClassInit` (`Done`, `Run`) |
| exceptions | `Throwable_I`, `Throwable`, `Thrown`, `Catch`, **`FromRuntimeError`**, `NN`, `NPE`, `ClassCast`, **`StackTraceString`**, **`PrintTrace`**, **`Uncaught`**, **`StderrPrint`**, **`PrintStackTraceErr`**, **`FrameInfo`**, **`FrameElide`**, **`RegisterFrames`**, `StackTraceElement` |
| conversions | `D2I`, `D2L`, `F2I`, `F2L`, `NaN32`, `NaN64`, `PosInf32`, `NegInf32`, `PosInf64`, `NegInf64`, `NegZero32`, `NegZero64`, **`FormatDouble`**, **`FormatFloat`**, the natives `Double_DoubleToRawLongBits_D__J_native` and the other three (§9.1) |
| strings | `String` (Go methods **`String`**, **`UTF16`**), `Intern`, **`InternUTF16`**, **`Str`**, **`NewStringUTF16`**, `Concat`, `StrOfInt`, `StrOfLong`, `StrOfChar`, `StrOfBool`, `StrOfFloat`, `StrOfDouble`, `StrOfObj`, **`DecodeUTF8`**, **`EncodeUTF8`**, **`DecodeBytes`**, **`EncodeBytes`**, `StringBuilder`, `StringBuffer` |
| monitors, memory | `MonitorEnter`, `MonitorExit`, `Wait`, **`WaitTimeout`**, `Notify`, `NotifyAll`, **`HoldsLock`**, `Volatile` (`Load`, `Store`), **`Inflated`** (a counter) |
| threads | phase 2: `CurrentThread`, `Thread` |
| Java classes | `String`, `StringBuilder`, `StringBuffer`, `Class`, `Throwable`, `StackTraceElement`, `Enum`, `Record`, `Math`, `StrictMath`, `StringLatin1`/`StringUTF16` (one or two members each), `ThrowableTracer`, by their §4.4 names; the manifest lists them |

## Decisions where the spec was silent

**The header.** `Object` is `struct { hdr uint64 }`, read and written with `sync/atomic`
functions. It is a plain `uint64`, not `atomic.Uint64`, so that j2g's `Clone__O` can copy a
struct without `go vet`'s copylocks complaint; `ClearHeader` then resets the copy's header.
The low 32 bits hold the identity hash and the high 32 bits the lock word.

- **The identity hash** is 31 bits, never 0, as HotSpot's. It is assigned on first use by a
  CAS from a global atomic sequence mixed by a 32-bit finalizer, not HotSpot's per-thread
  xorshift (V3 allows any values).

**Monitors: implemented fully in phase 1.** The lock word holds:

- **thin**: state 1, an 8-bit recursion count, a 22-bit owner thread number;
- **inflated**: state 2, a 30-bit index into jrt's monitor table.

Inflation happens on contention, on recursion beyond 255 and on `wait`, or when the owner's
number does not fit 22 bits. A monitor holds a `sync.Mutex`, an entry condition, the owner, the
count, a reference count of threads entering or waiting, and a waiter queue (one channel per
waiter). It deflates when it is free with no refs and no waiters, under the table's lock, and
the identity hash is kept throughout. `Wait` releases and restores the recursion count; `notify`
wakes waiters first in, first out. `IllegalMonitorStateException` carries the JVM's message.

- **Thread identity** is phase 2's. Phase 1 uses J2G-SPEC §8.4's stopgap, the goroutine id
  from `runtime.Stack` (about 2.9 µs). Phase 2 replaces `currentThreadID` (`threadid.ae`) with
  the current `Thread`'s number from the slot.
- **Interruption**: `Wait` selects on `interruptChan()`, which is nil until phase 2's
  `Thread` sets it, and throws `InterruptedException` after reacquiring.

**Non-leaf hand-written classes** (`Throwable`, `Enum`, `Record`) follow §5.4:

- `Impl_` methods take `this C_I` after the receiver.
- The dispatch methods exist on the concrete class (`Throwable`), and stand-ins and j2g's
  subclasses write forwarders to them.
- Constructor bodies are `Ctor...` methods taking `this C_I` after the receiver, which §15.3's
  `(.Ctor (.-APersistentVector t) t)` implies (amendment A2).
- The promotable methods are `Object`'s `hashCode` and `equals`, and `Enum`'s `name`,
  `ordinal`, `hashCode` and `equals`.

**`new Object()`** is `Object_New() any`: a pointer to an unexported struct whose class is
`Object_class` (A8). Lock objects and sentinels use it.

**`ClassInfo`** has the fields of §5.11 and **`Go`**, the qualified name of the Go type, which
stack traces use. Go rejects initialization cycles that Java's classes have: class A's member
table names class B, B's names A, and a function literal's body counts as a reference.
Therefore `Define` registers only the hierarchy at variable initialization. The function and
table fields (`IsInstance`, `Init`, `Enum`, `FromFn`, `Fields`, `Methods`, `Ctors`) are set in
an `init` function through `C_class.Info()` (A1). jrt does this for its own classes and its
stand-ins.

- `ForName` resolves registered binary names and JVM array names (`[I`, `[[Ljava.lang.String;`).
- Array classes are created on first use and cached in their component class.
- The primitive classes are `Prim_int` and its kin. `Class.forName("int")` fails, as on the JVM.
- Modifiers of arrays and primitives are the JVM's (1041 for `int[]`, `String[]`, `int`).

**Class initialization.** `ClassInit.Run` follows JVMS 5.5 with the current thread's number:

- An exception gives `ExceptionInInitializerError`; an `Error` passes through unwrapped.
- Later uses throw `NoClassDefFoundError: Could not initialize class X`, its cause the error the
  failure left, as HotSpot keeps it (jdk26u's `add_initialization_error`; jrt-init-cause-1223,
  `initError`): an `ExceptionInInitializerError` "Exception C: M [in thread "T"]" (": M" only when
  the failure's detail message is not null) carrying the failure's stack trace. A superclass's
  failure (`C_clinit` runs its superclass's `C_Init` first) fails the class as much, its error
  "Exception java.lang.ExceptionInInitializerError [in thread "T"]".
- The class name comes from the Go name of `C_clinit` through the frame table (or the Go name
  itself), so `Run(clinit)` keeps §6.2's signature.
- Concurrent first uses wait for the initializing thread (tested with 32 goroutines).

**Classes initialized at boot** (queue 491, 2026-11-24). `RunMain` initializes the classes of
`bootClasses` that the closed world has, before main (`BootInit`, `class.ae`): now one,
`java.lang.constant.ConstantDescs`. It and `jdk.internal.constant.PrimitiveClassDescImpl` initialize
each other (jdk26u at baf63fbe, `src/java.base/share/classes`: ConstantDescs.java:250 `CD_int =
PrimitiveClassDescImpl.CD_int`; PrimitiveClassDescImpl.java:47 `CD_int = new PrimitiveClassDescImpl("I")`, whose
constructor, :87, reads ConstantDescs' `BSM_PRIMITIVE_CLASS` and `CD_Class`): by JLS 12.4.2 (JVMS 5.5) the cycle
completes only when ConstantDescs is entered first. Entered from PrimitiveClassDescImpl (a program's first
use of java.lang.constant `MethodTypeDesc.ofDescriptor("(I)V")`: MethodTypeDescImpl.java:126,
ConstantUtils.java:381's `forPrimitiveType`), PrimitiveClassDescImpl is in progress, the recursive request
returns (step 3), ConstantDescs' `CD_int` is null, and its initializer's `BSM_CLASS_DATA_AT` (ConstantDescs.java:288-290,
`ofConstantBootstrap(..., CD_Object, CD_int)`, :385, `MethodTypeDescImpl.ofTrusted`, MethodTypeDescImpl.java:87's
`requireNonNull`) throws: `ExceptionInInitializerError` (step 11), on a JDK too by the same rule. A JDK
program rarely sees it: its first invokedynamic, a lambda (LambdaMetafactory.java:347's
`new InnerClassLambdaMetafactory`), spins its class with java.lang.classfile over ConstantDescs' statics
(InnerClassLambdaMetafactory.java:53 `import static java.lang.constant.ConstantDescs.*`, :310 `ClassFile.of().build`,
:395 `invokespecial(CD_Object, INIT_NAME, MTD_void)`), which enters ConstantDescs from its own side; the Go build has no
run-time invokedynamic, so jrt enters it at boot instead. The difference left: a program whose first use of
java.lang.constant precedes its first invokedynamic succeeds where the JDK fails. This is reasoning from the rule
and the sources, to be confirmed on the host's JDK 26 (queue 491's report). An exception of a boot initialization is
not thrown (the class stays failed: a first use throws `NoClassDefFoundError` with it as the cause). Tests
`TestInitCycleFromPrimitiveClassDescImpl` (the control: the cycle without boot fails) and
`TestBootInitConstantDescs` (`object_test.ae`).

**Arrays.**

- `Store` checks the index first and the store second, as `aastore` does. It skips the check
  when the component is `Object`.
- `NewMultiArray(cls, dims...)` takes the array class (`int[][]`'s), checks every size before
  allocating, and returns a `*RefArray` (A3).
- `Copy()` is clone at the array's own type.
- `Arraycopy` reproduces HotSpot's order of checks and its messages, from
  `objArrayKlass.cpp` and `typeArrayKlass.cpp`. That includes copying elements up to the first
  one that fails a store check.
- `System.arraycopy` and `System.identityHashCode` are defined here, though `System` is
  phase 2's.

**Strings.**

- **Representation.** `String` is `struct { Object; value []uint16; hash int32 }`; the hash is
  cached through atomics, so the race detector stays quiet.
- **`COMPACT_STRINGS` is true**, so translated code builds Latin-1 byte arrays where Java's
  would. `StringUTF16`'s byte arrays are little-endian, as `putChar` and `newString` agree.
- **Interning**: one table, keyed by the UTF-8 text when the code units are valid UTF-16, else
  by the raw units behind a 0xFF byte. Literals (`Intern`, `InternUTF16`) and `String.intern`
  share it. `String.valueOf(boolean)` returns the interned literals, as Java's does.
- **Algorithms that depend on Java's internal coder.** Java keeps a string as Latin-1 when every
  unit is at most 0xFF, and some results depend on it: `compareToIgnoreCase` compares code
  units when either string is Latin-1, and by code points otherwise. jrt reproduces this through
  `isLatin1` (verified against the JVM).
- **Case mapping** follows `StringUTF16.toLowerCase`/`toUpperCase` for the root locale.
  `Character` is not translated yet, so a stand-in maps over Go's `unicode`, which is Unicode
  17.0.0 like JDK 26's `Character`, plus the 102 special uppercase mappings of jdk26u's
  `SpecialCasing.txt` (generated). Every code point's `toUpperCase` and `toLowerCase` equal the
  JVM's (tested, all 1,112,064).
- **Final sigma.** Java finds the word with `java.text.BreakIterator` (cut); jrt takes letters,
  marks, digits, connectors and apostrophes as the word: an approximation, exact on the tests.
- **Charsets**: UTF-8 decoding replaces malformed input exactly as JDK 26's
  `String.decodeUTF8_UTF16` does (21 malformed sequences tested), and encoding writes `?` for
  an unpaired surrogate. ISO-8859-1 and US-ASCII and their aliases are supported; any other
  name throws `UnsupportedEncodingException`.
- **Go's side.** `Str` and `String()` convert Go's UTF-8 to and from Java's UTF-16, with U+FFFD
  for invalid bytes and unpaired surrogates. `String()` makes `*String` a `fmt.Stringer`.
- `StringBuilder` and `StringBuffer` share `AbstractStringBuilder`'s behaviour, an embedded
  `sbuf` whose capacity grows as Java's does (max(min, 2·old+2)). `StringBuffer` synchronizes on
  its own monitor. Their exceptions are Java's, including the mix of `IndexOutOfBounds` and
  `StringIndexOutOfBounds` across methods.

**Exceptions.**

- **Helpful `NullPointerException` messages are not reproduced.** An implicit NPE has a null
  message, as the JVM's with `-XX:-ShowCodeDetailsInExceptionMessages`; the native
  `getExtendedNPEMessage` returns null. The oracle's cases that record helpful messages
  (ORACLE.md) are accepted mismatches (A6).
- **`ClassCastException`'s message** emulates the JVM's, module and loader included: `module
  java.base of loader 'bootstrap'` for `java.`, `javax.`, `jdk.` and `sun.` classes, arrays
  included; `unnamed module of loader 'app'` otherwise. The JVM's messages for classes defined
  by `DynamicClassLoader` include an identity hash and never match.
- **Go's run-time errors** map to Java's exceptions:

  | Go run-time error | Java exception |
  |---|---|
  | nil dereference, `PanicNilError` | `NullPointerException` |
  | index out of range | `ArrayIndexOutOfBoundsException("Index i out of bounds for length n")`, the length read from `runtime.boundsError`'s fields by reflection because Go's message omits it for negative indexes |
  | slice bounds | `IndexOutOfBoundsException` with Go's message (jrt-internal only) |
  | integer divide by zero | `ArithmeticException("/ by zero")` |
  | type assertion | `ClassCastException` with Go's message (j2g never asserts without comma-ok) |
  | `makeslice` | `OutOfMemoryError("Java heap space")` |

  Anything else panics again.
- **`printStackTrace()`** writes through `StderrPrint`, which phase 2 points at `System.err`; since java-throwable-1225 it is
  `PrintStackTraceErr`, `e.printStackTrace(System.err)`, which j2g's support sets (J2G-SPEC §7.9.6), over `PrintTrace`.
  `StackTraceString` is the text, Java's format: suppressed exceptions, causes, `... n more`,
  `[CIRCULAR REFERENCE: ...]`. `Uncaught` prints `Exception in thread "NAME" ...`.

**Stack traces** (§7.9.6, A4).

- **Capture.** The constructor captures up to 1,024 program counters through
  `fillInStackTrace` (64 first). `getStackTrace` maps them on first use, one array for every thread (`traceMu`).
- **`ElideTop`** (exinfo-lazy-1224): the trace leaves out its leading frames of one class when it is mapped: `ex-info`'s, asked for
  by `ExceptionInfo`'s constructor (doc/VENDOR-NOTES.md, hand change 43). `setStackTrace` and `fillInStackTrace` go past it.
- **The frame table.** j2g's `j2g_frames.go` calls `RegisterFrames([]FrameInfo{{Go, Class,
  Method, Flags}})`, where `Go` is `runtime.Frame.Function`'s name and `FrameElide` hides a
  frame.
- **Frames j2g did not register** get a demangler that reads §4.4's names: `(*T).M_..._R`,
  `T_m...`, `Impl_`, `Ctor` (shown as `<init>`), `_New` (an allocation function, elided) and
  `_clinit` (`<clinit>`). jrt's own methods are therefore named as Java's
  (`java.lang.String.charAt`).
- **Elided frames**: runtime, testing and reflect frames, and jrt's helpers.
- **Rules applied to the mapped frames:**
  - Frames before the last `runtime.gopanic` are dropped: an exception built in `Catch` for a
    run-time error starts at the failing frame.
  - At the top, the frames of `fillInStackTrace` and of the constructors of `Throwable`
    classes are dropped, as HotSpot drops them.
  - A forwarder, recognized because its callee is `Impl_` of its own name, is dropped.
  - A function literal stands for its function (a `try` body), and the function's own frame
    below it is dropped.
- **File names and lines** are Go's: the forms' files and lines in a `--line-file` build.
- **`StackTraceElement.toString`** writes `java.base/` before JDK classes, as the JVM does.

**`Enum`**:

- `F_name` and `F_ordinal` are fields, which enum switches read (§7.8).
- `Impl_Clone__O` throws `CloneNotSupportedException` without a message, as `Enum.clone` does
  (j2g forwards to it; A10).
- `Enum.valueOf` searches `ClassInfo.Enum`. A missing name throws `No enum constant X.NAME`,
  where X is the binary name with `$` as `.`.

**`Volatile[T]`** has `Load` and `Store`; a nil store allocates nothing. Compare-and-set on
references is phase 2's (`Unsafe`, `AtomicReference`, with striped locks, §9.2).

**Math** (on the branch `jrt-math`, merged):

- All 34 edge members, and Arbace's: `decrementExact`, `incrementExact`, `multiplyExact(JJ)`,
  `negateExact`, `random`, `subtractExact`, `toIntExact`.
- Beyond the edge: every `*Exact`, `floorDiv`, `floorMod`, `ceilDiv` and `ceilMod` overload,
  `signum`, `copySign`, `rint`, `ulp`, `nextDown`, `nextAfter`, `fma` (D and F), `round(F)`.
- `StrictMath`: `log`, `sqrt`, `cbrt`, `pow`, `rint`.

How they are computed:

- **`log`, `pow`, `cbrt`** are ports of jdk26u's `java.lang.FdLibm`, to which Java's source
  delegates them. Go's `math.Log` has amd64 assembly and `math.Pow` is a different algorithm,
  so neither can be used.
- **Fusion.** Every fusable product goes through `fmul`, an explicit `float64` conversion.
- **Results.** jrt equals `StrictMath` bit for bit. HotSpot's `Math.log`, `pow` and `cbrt`
  intrinsics differ from `StrictMath` by one ulp in 34, 92 and 226 of the tested cases; the
  tests accept that and fail on a larger difference. `exp` differs so too (`Math.exp(1)` is
  2.718281828459045 on HotSpot, `StrictMath`'s and jrt's 2.7182818284590455).
- **Decided (the user, 2026-12-03):** jrt keeps `StrictMath` for `Math`. HotSpot's amd64 stubs
  (Intel LIBM's, `src/hotspot/cpu/x86/stubGenerator_x86_64_log.cpp` and the rest) are GPLv2
  only, without the Classpath Exception, and arm64's HotSpot computes other bits again. A
  program whose output depends on the last bit is a recorded divergence. It is judged against
  the JDK run with `-XX:+UnlockDiagnosticVMOptions -XX:-UseLibmIntrinsic`, which computes as
  `StrictMath` does. The first such program is the Ghidra demo's SleighCompile, whose
  ARM8_le and ARM8m_le `.sla` files are its GJ2.
- **NaN** results are canonical.
- **`Math.random`** draws from Go's `math/rand/v2`, not `java.util.Random`'s sequence.
- **Float `fma`** rounds once, as Java's does.
- **Messages** are jdk26u's: `integer overflow`, `long overflow`, `Overflow to represent
  absolute value of Integer.MIN_VALUE`, and the `clamp` messages.

**Fusion on arm64.** With x = 1+2^-27 and z = −(1+2^-26):

| expression | amd64 | arm64 |
|---|---|---|
| `fmul(x, x) + z` (the idiom) | 0 | 0 |
| plain Go `x*x + z` | 0 | 2^-54 (gc fused it) |

0 is Java's result. A test asserts the idiom on both architectures.

**`Double.toString` and `Float.toString`** take strconv's shortest digits, use two digits when
the shortest has one (JDK 19+'s rule), and format with Java's thresholds (10^-3 ≤ |d| < 10^7).
They equal the JVM in 60,228 cases: the special values, powers of 2 and 10, and 30,000 random
values of each type.

## Stand-ins

jrt's core throws, catches and implements JDK classes that j2g will translate from jdk26u: the
exceptions (`NullPointerException` ... `UnsupportedEncodingException`, 32 classes) and the
interfaces `Serializable`, `Cloneable`, `Comparable`, `CharSequence` and `Appendable`.

**`standin_lang.ae`** is generated by `test/jrt/standins.ae` in the exact shapes J2G-SPEC
gives translated classes:

- §4.4 names;
- class interfaces `C_I` with `Self_C` for the non-leaf classes;
- constructors `C_New_...` and `Ctor_...`;
- forwarders for `Throwable`'s twelve virtual methods;
- `Ref`, `GetClass__Class`, `Clone__O`;
- `C_InstanceOf` and `C_Cast` with the JVM's `ClassCastException`;
- `C_class` registrations.

jrt and translated code therefore meet at the final names now. When j2g's output joins the
build, **the stand-in files are deleted**, and the translated classes define the same names.
Their leafness may change in the bigger closed world; jrt's core uses only the constructors and
the interfaces, so it is not affected.

Since n-java-net (2026-11-17, doc/classes/JAVA-DEFERRED-TRIAGE.md, "As built: n-java-net") the stand-ins include
java.util.function's `IntUnaryOperator`, `IntBinaryOperator`, `LongUnaryOperator` and `LongBinaryOperator`, the functions of
`AtomicInteger`'s and `AtomicLong`'s `getAndUpdate`, `updateAndGet`, `getAndAccumulate` and `accumulateAndGet` (java.net.http's
`Demand` and `SSLFlowDelegate` call them): a hand-written method's parameter of a translated interface is a stand-in, so that the
member tables and the manifest name its class, as `ThreadLocal.withInitial`'s `Supplier`.

**`standin_character.ae`** gives `String` the parts of `Character` it needs, as unexported
functions over Go's `unicode`: `charToUpper`, `charToLower`, `charToUpperEx`,
`charToUpperArray`, `charIsWhitespace` and `isCased`. They are later rewritten to call the
translated `Character_...`.

A translated `CharSequence` will list its default methods `chars()` and `codePoints()`. `String`
and `StringBuilder` will then need forwarders to them; they return `IntStream`, which is cut, so
the forwarders will be stubs.

## The manifest

`go/arbace/jrt/manifest.edn` (§9.1) is **derived**, not hand-kept. `test/jrt/manifest.ae`
reads each hand-written class of JDK 26 and computes every member's §4.4 Go name. Its source
of classes is one of two (JBS56, JAVA-BASE-SURVEY.md, "As built: JB5"):

- the running JDK by reflection, on the frozen JVM (`bin/jrt manifest`, `test/jrt/manifest_jvm.ae`);
  this also records HotSpot's `getMethods` order of the overloads, `test/jrt/manifest-order.edn`;
- java.base's class files in `jdk/platform/java.base.decls` with that recorded order, on the
  tools' host (`bin/jrt manifest --api`, `test/jrt/manifest_api.ae`).

Both give the same files. A member is in the manifest when jrt's forms define that name, or `Impl_` of it, or the
member is promotable. The manifest records:

- the class's flags and superclass;
- the interfaces jrt's implementation has (not the JDK's full list: `Constable` and
  `ConstantDesc` are cut);
- the members with their descriptors and modifiers (`:native` removed: jrt implements them in
  Go);
- the promotable set.

Public methods inherited from non-public superclasses (`AbstractStringBuilder`'s) are listed on
the subclass, as jrt defines them there. The generated `manifest_test.ae` names every member by
its Go name, so the test build fails when forms and manifest drift. `Object`'s members are §5.8's
and are not listed by name.

| class | in the manifest / the JDK class's members |
|---|---:|
| `String` | 77 / 182 |
| `StringBuilder` | 53 / 94 |
| `StringBuffer` | 53 / 97 |
| `Class` | 19 / 170 |
| `Throwable` | 18 / 35 |
| `StackTraceElement` | 9 / 29 |
| `Enum` | 10 / 14 |
| `Record` | 1 / 4 |
| `Math` | 71 / 119 |
| `StrictMath` | 5 / 111 |
| `System` | 2 / 51 |
| `reflect.Array` | 1 / 24 |
| `StringLatin1` | 1 / 51 |
| `StringUTF16` | 2 / 91 |
| `ThrowableTracer` | 1 / 5 |

## Coverage of the edge (JRT-SOURCES.md, `.tmp/jrt/edge.edn`)

The members the translated JDK classes call, for the classes phase 1 owns:

| class | edge | done | not done, and why |
|---|---:|---:|---|
| `String` | 49 | 43 | `<init>([BIILCharset;)`, `getBytes(Charset)` (phase 2: `Charset`); `toLowerCase(Locale)`, `toUpperCase(Locale)` (phase 2: `Locale`; the root-locale bodies are here); `format` (after j2g: `Formatter` is translated); `lines()` (`Stream`: cut) |
| `StringBuilder` | 31 | 31 | |
| `StringBuffer` | 9 | 9 | |
| `Math` | 34 | 34 | |
| `StrictMath` | 2 | 2 | |
| `Throwable` | 13 | 13 | |
| `Object` | 7 | 7 | §5.8's mechanisms (`Object_New`, `Clone__O` per class, `Equals`, `GetClass`, `HashCode`, `ToString`, `WaitTimeout`) |
| `Class` | 9 | 6 | `getDeclaredField`, `getGenericInterfaces` (phase 2: reflection), `getResourceAsStream` (phase 2: the host's resources) |
| `Enum`, `Record` | 5, 1 | 5, 1 | |
| `System` | 6 | 2 | `err`, `getProperty`, `lineSeparator`, `nanoTime` (phase 2: `System`, the host) |
| `reflect.Array`, `StringLatin1`, `StringUTF16`, `ThrowableTracer` | 1, 1, 2, 1 | all | |
| `JavaLangAccess` | 6 | 0 | phase 2, with `SharedSecrets` and `System`: its methods are a few lines over `String`'s internals |

Arbace's own runtime also uses some `String` members (JAVA-SURFACE.md's `:arbace` uses):

- **Done:** `concat`, `contains`, `endsWith`, `intern`, `join`, every `lastIndexOf`,
  `replace(CharSequence, CharSequence)`, `toLowerCase()`, `toUpperCase()`.
- **Waiting for the `java.util.regex` port:** `split`, `replaceAll`, `replaceFirst`.
- **Waiting for j2g:** `format`.

Its `StringBuilder` uses (`reverse`, `<init>(CharSequence)`) are done, as are its `Throwable`
ones (`getLocalizedMessage`, `getStackTrace`, `setStackTrace`, `printStackTrace()`). The
`PrintWriter` overload of `printStackTrace` is phase 2's. Of its `Class` uses, the reflection
members are phase 2's.

## Tests

Go tests written as Go forms (`*_test.ae`, printed as `_test.go`, in package `jrt`):

| test | what |
|---|---|
| `TestStringCases` | 11,861 cases of `strings.txt` (below) |
| `TestChars` | `toUpperCase`/`toLowerCase` of all 1,112,064 code points against the JVM's (`chars.txt` lists the 3,037 that change) |
| `TestExceptionCases` | 107 cases (103 run, 4 have no Go counterpart) of `exceptions.txt`: `String`'s, `StringBuilder`'s, arrays', `arraycopy`'s, `Throwable`'s and monitors' exceptions and messages, the run-time errors' mapping, `StackTraceElement`, class names and modifiers |
| `TestStringBasics`, `TestStringBuilder` | interning, Go conversions, `Concat`, `hashCode`, builders |
| `TestTryCatch`, `TestFinally`, `TestControlCodes` | `try`/`catch`/`finally` and control codes written as §7.9 says j2g writes them |
| `TestRuntimeErrorMessages` | the run-time errors' Java messages |
| `TestThrowableAPI`, `TestStackTraces`, `TestPrintStackTrace` | `Throwable`'s API, stack traces through the frame table and the demangler, `printStackTrace`'s text |
| `TestIdentity`, `TestArrays`, `TestClasses` | the object model, arrays, `Class` |
| `TestClassInit`, `TestClassInitConcurrent` | JVMS 5.5 |
| `TestMonitorReentrant`, `TestMonitorExclusion`, `TestWaitNotify` | monitors |
| `TestEnum`, `TestVolatile` | an enum written as j2g would write it, `Volatile` |
| `TestToString`, `TestDoubles`, `TestFloats`, `TestInts`, `TestNoFusion`, `TestMathExceptions` | 60,228 + 110,312 + 65,072 + 47,754 cases of the numbers files; the FMA idiom |

**Differential test data** comes from the JVM. `test/jrt/testdata.ae` (ns `jrt.testdata`) runs
on `bin/arbace-j`, the JDK 26 Arbace runs on (since S4 on the frozen JVM Arbace,
`bin/lib/frozen.bash`), and writes `strings.txt`, `chars.txt`,
`exceptions.txt`, `tostring.txt`, `doubles.txt`, `floats.txt` and `ints.txt`.

- **Format:** one case per line with tab-separated fields: the operation, its arguments, the
  result. Strings use Java escapes (`\uXXXX` outside printable ASCII), doubles and floats are
  raw bits in hex, and an exception is `!CLASS: MESSAGE`.
- **Inputs:** fixed, plus seeded `java.util.Random`. Two runs give the same bytes
  (`bin/jrt testdata --check`).
- **Storage:** the data is about 12 MB and is **regenerated, not tracked**: `.tmp/jrt-go/
  testdata`, made by `bin/jrt test` when missing or older than its generator (4 s), and copied
  into the printed package's `testdata/`.
- **Exceptions to the differential method:** float32 arithmetic and shift masking are tested by
  their Go idioms, not against the JVM, where Clojure would round through double or restate the
  rule.

Results (2026-10-08):

| architecture | result | time |
|---|---|---:|
| linux/amd64 | all pass | 1.7 s |
| linux/arm64 (qemu-aarch64) | all pass | 17 s |
| linux/amd64 with `-race` | all pass | 20 s |

## Measurements

`bin/jrt test --arch amd64 -run X -bench . -cpu 1 -benchmem` (`bench_test.ae`), AMD EPYC
7763, go1.27.1, `GOAMD64=v1`:

| operation | ns/op | allocs |
|---|---:|---:|
| `Concat` of a literal, `StrOfInt`, a literal | 131 | 4 |
| `StrOfDouble` | 275 | 5 |
| `hashCode` of a new 16-unit `String` | 11.2 | 0 |
| `equals`, 16 units | 8.4 | 0 |
| `String.intern` of an interned value | 101 | 1 |
| `toUpperCase`, 12 ASCII units | 221 | 2 |
| `new StringBuilder().append(s).append(i).append(c).toString()` | 154 | 5 |
| identity hash, assigned / read | 16.8 / 6.9 | 1 / 0 |
| the current thread's number (phase 1's stopgap) | 2,900 | 1 |
| `MonitorEnter` + `MonitorExit`, uncontended (twice the stopgap) | 8,900 | 2 |
| `C_Init()`'s fast path | 0.63 | 0 |
| checked store into a `String[]` | 5.7 | 0 |
| an entered `try` that does not throw | 8.8 | 0 |
| new exception, throw, catch | 1,740 | 2 |
| a nil dereference caught as `NullPointerException` | 5,700 | 3 |
| `getStackTrace` of a fresh trace | 6,200 | 14 |
| `Math.pow` (FdLibm port) / `Math.log` | 54 / 9.3 | 0 |

The monitor and thread numbers are the stopgap's: with the slot of §9.3, `currentThread()` is
3.7 ns (§13.3), and an uncontended monitor should cost about 10 ns. Throwing is costlier than
the prototype's 305 ns (§13.3), because jrt captures up to 64 frames and the constructor runs
through the class chain's forwarders; it can be tuned (the first capture smaller, or deferred)
when profiles show exceptions on hot paths.

## What phase 2 must add

- **Threads.**
  - `Thread` and `CurrentThread` over the goroutine-local slot. The runtime patch is Go forms
    given to the build by `--overlay`.
  - Replace `currentThreadID`'s body (`threadid.ae`) with the current `Thread`'s number,
    keeping it small, at most 2^22 for thin locks.
  - Set `interruptChan` so that `Wait` throws `InterruptedException`.
  - `ThreadLocal`, `ThreadLocalRandom`'s probes, the uncaught handler (with `Uncaught`), and
    the thread entry that prints and exits 1 for `main`.
- **Concurrency.** `Unsafe` (39 members, striped locks for references, §9.2), `AtomicInteger`,
  `AtomicLong`, `AtomicReference`, `ReentrantLock`, `Condition`, `LockSupport`, executors,
  `CountDownLatch`, `Reference`, `SoftReference` and `WeakReference`.
- **`System` and the host.**
  - `System`: `err`, `out`, `in`, `getProperty`, `lineSeparator`, `nanoTime`,
    `currentTimeMillis`, `exit`; point `StderrPrint` at `System.err`.
  - `Runtime`, `VM`, `CDS`, `SharedSecrets` and `JavaLangAccess` (6 members, over `String`'s
    internals: `countPositives`, `inflateBytesToChars`, ...).
  - The host interface (§9.4), `File` and the streams, `PrintStream`, `OutputStreamWriter`.
  - `Charset`, `UTF_8` and `ISO_8859_1`, over `DecodeBytes`/`EncodeBytes`, and with them
    `String`'s `Charset` overloads.
  - `Locale` (with `String`'s `Locale` overloads: Turkish, Azerbaijani and Lithuanian rules),
    `DecimalFormatSymbols`, `SecureRandom`, `Date`.
- **Reflection** over the member tables:
  - `Class.getMethods`, `getFields`, `getConstructors`, `getDeclared*`, `getField`,
    `getMethod`, `getDeclaredConstructor`;
  - `Method.invoke`, `Field.get`/`set`, `Constructor.newInstance`;
  - `Class.forName(name, init, loader)`, `getResourceAsStream`, `getDeclaringClass`, `cast`'s
    use by `Reflector`.
- **`printStackTrace(PrintStream)` and `(PrintWriter)`**, over `StackTraceString`.
- **Later, with j2g:**
  - delete the stand-ins;
  - have `String` call the translated `Character` (its stand-in functions are unexported, in
    one file);
  - `String.format` over the translated `Formatter`, and `split`/`replaceAll`/`replaceFirst`/
    `matches` over the regex port;
  - forwarders for `CharSequence`'s default methods;
  - the `Dyn` check in j2g's `InstanceOf` for interfaces (§5.12).

## Amendments to J2G-SPEC (accepted 2026-10-08)

All accepted 2026-10-08; J2G-SPEC names them J1-J10 (§16).

- **A1** (§5.11): `ClassInfo` gains `Go`, the Go type's qualified name, used by stack traces.
  Its function and table fields are set in an `init` function through `C_class.Info()`, not in
  the `Define` call: Go rejects the initialization cycles that Java's mutually referring classes
  make, and a function literal's body counts as a reference. `C_InstanceOf` must not refer to
  `C_class` if it is given at `Define`. *(J1; accepted 2026-10-08, folded into J2G-SPEC §5.11.)*
- **A2** (§5.2, §5.4): a non-leaf class's constructor bodies are `Ctor...(t *C, this C_I,
  args...)`, as §15.3's super call implies. A leaf class's take no `this`. *(J2; accepted
  2026-10-08, folded into J2G-SPEC §5.2, §5.4.)*
- **A3** (§5.9, §11): the array API as implemented:
  - `NewMultiArray(cls *Class, dims ...int32) *RefArray`, with `cls` the array class;
  - `Copy()` for a clone at the array's type;
  - `IndexOutOfBounds(i, n int)`;
  - `Arraycopy` (with `System_Arraycopy_O_I_O_I_I__V` calling it);
  - `Array_NewInstance_Class_I__O`. *(J3; accepted 2026-10-08, folded into J2G-SPEC §5.9,
    §11.)*
- **A4** (§7.9.6): the frame table:
  - `FrameInfo{Go, Class, Method, Flags}` and `RegisterFrames`, j2g writing `j2g_frames.go`;
  - jrt's demangler as the fallback, so j2g registers what it cannot express by names:
    lambdas (`lambda$m$0`), methods whose Java name contains `_`, frames to elide;
  - a function literal without an entry stands for its function. *(J4; accepted 2026-10-08,
    folded into J2G-SPEC §7.9.6.)*
- **A5** (§11): the additions in bold in the API table above. *(J5; accepted 2026-10-08,
  folded into J2G-SPEC §11.)*
- **A6** (§7.9.5): implicit `NullPointerException`s have a null message (the JVM's helpful
  messages are not reproduced), and the oracle's cases that record them are accepted
  mismatches. Reproducing them would need j2g to pass the expression's text to each check. *(J6;
  accepted 2026-10-08, folded into J2G-SPEC §7.9.5, §9.1 and §3.2 as V11.)*
- **A7** (§8.1): the lock word's layout as implemented. A thread number that does not fit 22
  bits inflates. *(J7; accepted 2026-10-08, folded into J2G-SPEC §8.1.)*
- **A8** (§5.8): `new Object()` is `jrt.Object_New() any`, of an unexported type; a clone's
  header is reset with `ClearHeader`. *(J8; accepted 2026-10-08, folded into J2G-SPEC §5.8.)*
- **A9** (§4.3): stand-in files `standin_*` (generated, tracked) hold jrt's stand-ins for
  translated classes until j2g's output joins, and are deleted then. *(J9; accepted 2026-10-08,
  folded into J2G-SPEC §4.3.)*
- **A10** (§7.13, §9.1): `Enum`'s promotable methods are `name`, `ordinal`, `hashCode` and
  `equals`. `clone` is `Impl_Clone__O` (final, throwing `CloneNotSupportedException`), to which
  enum classes forward. *(J10; accepted 2026-10-08, folded into J2G-SPEC §5.4, §7.13, §9.1.)*
- **BUILD.md B6**: `--print-only`, `--tests`, `--module` (BUILD.md, "Libraries and tests").
  *(Accepted 2026-10-08, marked in BUILD.md.)*

## Sources

- jdk26u (`/root/jdk26u`, openjdk/jdk26u at `baf63fb`), all under
  `src/java.base/share/classes/`:
  - `java/lang/String.java` (bounds checks, `indexOf`, `repeat`, `decodeUTF8_UTF16`,
    `CaseInsensitiveComparator`, `regionMatches`);
  - `java/lang/StringUTF16.java` (`toLowerCaseEx`, `toUpperCaseEx`, `compareToCIImpl`,
    `codePointIncluding`) and `java/lang/StringLatin1.java` (`compareToCI`,
    `compareToCI_UTF16`);
  - `java/lang/AbstractStringBuilder.java` (checks, growth, `setLength`, `repeat`);
  - `java/lang/ConditionalSpecialCasing.java` (`isFinalCased`, `isCased`);
  - `jdk/internal/util/Preconditions.java` (`outOfBoundsMessage`);
  - `java/lang/Throwable.java` (`printStackTrace`, `printEnclosedStackTrace`, `initCause`,
    `addSuppressed`), `java/lang/StackTraceElement.java`, `java/lang/Enum.java`;
  - `java/lang/FdLibm.java` (Log, Pow, Cbrt), `java/lang/Math.java`;
  - the exception classes' constructors.
- Other jdk26u files:
  - `src/java.base/share/data/unicodedata/SpecialCasing.txt`;
  - `src/hotspot/share/oops/objArrayKlass.cpp` and `typeArrayKlass.cpp` (arraycopy's checks
    and messages).
- Go go1.27.1 (`/root/tamago-go`):
  - `src/runtime/error.go` (`boundsError`'s fields and messages);
  - `src/unicode/tables.go` (Unicode 17.0.0);
  - the overlay format of `go help build`.
- The JVM oracle's notes ([ORACLE.md](ORACLE.md), "What the Go side should know"); the edge
  ([JRT-SOURCES.md](JRT-SOURCES.md)); the prototype `.tmp/j2g-proto/` (its `jrt.ae`, whose
  header, `Lit`, `Catch` and `ClassInit` this generalizes).

# Phase 2b (step 3): reflection and the remaining shims

B1a step 3, phase 2b (branch `jrt-reflect`, 2026-10-08; phase 2a, threads, concurrency,
`Unsafe`, `System` and the host, is a parallel branch): reflection over the member tables, the
member-table format j2g generates, and the edge's remaining shims (charsets, locales, `Date`,
`ClassLoader`), as hand-written Go forms in new files of `go/arbace/jrt/`.

State: the package builds and passes `go vet` for linux/amd64 and linux/arm64; all its tests
pass on amd64, on arm64 under `qemu-aarch64` and under the race detector. Phase 2b adds 6 Go
tests and 1,423 differential cases computed by the JVM. Every edge member of the classes it owns
is implemented; what the edge still lacks is phase 2a's or j2g's (Coverage).

## Structure (phase 2b)

| path | what |
|---|---|
| `reflect.ae` | the tables' value convention (`As`, `Box`, `Unbox`); `AccessibleObject`, `Executable`, `Method`, `Constructor`, `Field`, `Member`, `InvocationHandler`, `Proxy`; `Class`'s reflective methods (`getMethods` ... `forName(name, init, loader)`); `AdaptFn`; the `Class` objects of `Math`, `StrictMath`, `StringLatin1`, `StringUTF16`, `ThrowableTracer`, `foreign.Utils`; `Math.PI`, `E`, `TAU` |
| `reflect_array.ae` | `java.lang.reflect.Array` (phase 1 had `newInstance(Class, int)`) |
| `reflect_tables.ae` | **generated** (`test/jrt/tables.ae`): the member tables of jrt's hand-written classes, as j2g writes tables |
| `classloader.ae` | `ClassLoader` (minimal), the application and platform loaders; `jdk.internal.foreign.Utils.checkNonNegativeArgument` |
| `charset.ae` | `Charset`, `sun.nio.cs.Unicode`, `UTF_8`, `ISO_8859_1`, `US_ASCII`, `StandardCharsets`, `String`'s `Charset` overloads |
| `locale.ae` | `Locale`, `Locale.Category`, `DecimalFormatSymbols`, `LocaleProviderAdapter`, `LocaleResources`, `ResourceBundleBasedAdapter`, `String`'s `Locale` overloads |
| `date.ae` | `java.util.Date` |
| `standin_reflect.ae` | **generated** (`test/jrt/standins_reflect.ae`): stand-ins for the wrapper classes (`Number`, `Boolean`, `Character`, `Byte`, `Short`, `Integer`, `Long`, `Float`, `Double`, `Void`), `java.lang.reflect.Type` and `InvocationTargetException` |
| `reflect_test.ae`, `shims_test.ae` | the tests |
| `test/jrt/testdata_reflect.ae` | the differential data: `reflect.txt`, `charsets.txt`, `locales.txt`, `dates.txt` (made by `jrt.testdata` with the others) |

Hand-written forms: about 2,000 lines, tests 950; generated 1,700 (`reflect_tables.go` prints
as 1,200 lines of Go: 487 methods, 38 constructors, 18 fields).

Changes to phase 1's files, each small:

- `codec.ae`: `charsetOf` looks names up through `lookupCharset` (JDK 26's names and aliases;
  phase 1's list had `DEFAULT`, `US_ASCII` and `ISO-LATIN-1`, which JDK 26 rejects, and lacked
  some aliases).
- `test/jrt/standins.ae`: six more exceptions (`NoSuchMethodException`,
  `NoSuchFieldException`, `IllegalAccessException`, `InstantiationException`,
  `UnsupportedCharsetException`, `IllegalCharsetNameException`).
- `test/jrt/manifest.ae`: the new classes; interfaces' methods count as defined; a method a
  hand-written class inherits from the hand-written superclass its struct embeds counts as
  defined (Go promotes it: `Method.getParameterTypes` is `Executable`'s); an interface's
  member is referred to as `(method-expr J M)`; `Class` implements `java.lang.reflect.Type`.
- `test/jrt/testdata.ae` calls `jrt.testdata-reflect`; `bin/jrt standins` and `bin/jrt
  manifest` run the two new generators; `jrt.ae` lists the new files.

## The member tables (normative for j2g)

Per class, j2g's `j2g_classes.go` sets `C_class.Info()`'s `Methods`, `Ctors` and `Fields` in an
`init` function (A1), with the types of `class.ae`, unchanged from phase 1:

```clojure
(go/type MethodInfo (struct ^string Name ^{:tag (slice (* Class))} Params ^{:tag (* Class)} Return
                            ^int32 Modifiers ^{:tag (func [any (slice any)] [any])} Invoke))
(go/type CtorInfo (struct ^{:tag (slice (* Class))} Params ^int32 Modifiers
                          ^{:tag (func [(slice any)] [any])} New))
(go/type FieldInfo (struct ^string Name ^{:tag (* Class)} Type ^int32 Modifiers
                           ^{:tag (func [any] [any])} Get ^{:tag (func [any any])} Set))
```

**Which members.** Every public member the class declares (methods, constructors, fields,
static or not), bridges and synthetic methods included; and, for the classes in j2g's list of
declared members (J2G-SPEC §16 Q13), every member it declares. A member appears once, in the
table of the class that declares it; jrt computes inheritance (`getMethods` merges as
`java.lang.PublicMethods` does). The order is the table's (the JVM's is unspecified); jrt's
own tables sort by name and descriptor. Interfaces list their abstract, default and static
methods and their constants. An enum's `values`, `valueOf` and constants are ordinary members.

**Fields of an entry.**

- `Name`: the Java name (`"charAt"`; constructors have none).
- `Params`, `Return`, `Type`: `Class` objects, as expressions valid at `init`: `Prim_int` ...
  `Prim_void`, `C_class`, `(.ArrayClass X)` for arrays. `Params` is nil for no parameters.
- `Modifiers`: the JVM's access flags as `getModifiers` reports them: for methods
  `ACC_BRIDGE` (0x40), `ACC_VARARGS` (0x80) and `ACC_SYNTHETIC` (0x1000) included, which
  `isBridge`, `isVarArgs` and `isSynthetic` read; `native` as the class file has it; for
  fields `ACC_ENUM` and `ACC_SYNTHETIC` too. `toString` masks them as the JDK does.
- `Invoke`, `New`, `Get`, `Set`: Go function literals, **in the tables' value convention**
  (below). `Set` is nil for a final field (`Field.set` throws `IllegalAccessException`). `New`
  is nil for an abstract class (`newInstance` throws `InstantiationException` anyway).
  `Invoke` is never nil as j2g writes it; jrt throws `AbstractMethodError` for a nil one.

**The value convention** (A11). Invokers take and return values in their Go representation
(§5.1), not boxed:

- a primitive as the Go value of its type: `bool`, `int8`, `uint16`, `int16`, `int32`,
  `int64`, `float32`, `float64`; `void` as nil;
- a reference as itself (`any`; nil for null).

jrt converts before calling: it checks the receiver (instance methods: `NullPointerException`
for null, `IllegalArgumentException("object of type X is not an instance of C")`), the argument
count (`"wrong number of arguments: n expected: m"`), and each argument: a primitive parameter
gets `Unbox` (unboxing, then widening, JLS 5.1.2; null or anything else is
`IllegalArgumentException`), a reference parameter an instance check (`"argument type
mismatch"`). It boxes a primitive result with `Box` (the wrappers' `valueOf`, with their
caches). So an invoker is one call:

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
  virtually: `Base.name`'s `Method` invoked on a `Square` runs `Square`'s override.
- A primitive argument is `(assert T (aget args i))`; a reference argument
  `((inst jrt/As T) (aget args i))`, which maps nil to T's zero value; an `Object` argument is
  `(aget args i)` itself.
- A default method's invoker is the interface call; a static method of an interface `J` calls
  `J_M...`; a bridge's invoker calls the bridge's own Go method.
- A static field's `Get`/`Set` read and write the package variable `C_f` (or the constant);
  jrt runs `C_Init` before a static field access and before `newInstance` (`ClassInfo.Init`).

jrt's own tables (`reflect_tables.ae`) are generated exactly so by `test/jrt/tables.ae` from
the manifest; `reflect_test.ae` writes a small hierarchy (an interface with a constant, a
default and a static method, an abstract class with overloads and a protected method, a leaf
with a covariant override and its bridge, a varargs static) as j2g would.

## Reflection: what is implemented

The members Arbace's `Reflector`, `Compiler` (its interop analysis, `FISupport`,
`NewInstanceExpr.gatherMethods`), `RT`, `core` and the translated JDK call
(`java-surface.edn`'s runtime and REPL groups, the edge):

- **`Class`**: `getMethods`, `getMethod` (the most specific return type among same-signature
  methods, as `getMethod` picks over a bridge), `getDeclaredMethods`, `getDeclaredMethod`,
  `getFields` (the class's, then its superinterfaces' recursively, then its superclass's),
  `getField`, `getDeclaredFields`, `getDeclaredField`, `getConstructors`, `getConstructor`,
  `getDeclaredConstructors`, `getDeclaredConstructor`, `getDeclaringClass`, `getEnclosingClass`,
  `isMemberClass`, `getTypeName`, `getCanonicalName`, `getPackageName`, `isSynthetic`,
  `isAnnotationPresent`, `getGenericInterfaces`, `getGenericSuperclass`, `getEnumConstants`,
  `getClassLoader`, `forName(String, boolean, ClassLoader)`; phase 1's `getName`,
  `getSimpleName`, `getSuperclass`, `getInterfaces`, `isInterface`, `isArray`,
  `getComponentType`, `isPrimitive`, `isAssignableFrom`, `isInstance`, `cast`, `getModifiers`,
  `forName(String)`. `NoSuchMethodException` and `NoSuchFieldException` carry the JVM's
  messages (`java.lang.String.nope(int,java.lang.String)`, `C.<init>(int)`, the field's name).
  `getMethods` is computed once per class (a `sync.Map`); each call returns new `Method`
  objects, as the JVM's copies.
- **`Method`**: `invoke` (above; an exception the method throws, Go run-time errors mapped as
  `Catch` maps them, becomes an `InvocationTargetException`), `getName`, `getModifiers`,
  `getDeclaringClass`, `getParameterTypes`, `getParameterCount`, `getReturnType`,
  `getExceptionTypes` (empty), `isBridge`, `isVarArgs`, `isSynthetic`, `isDefault`, `toString`
  (the JVM's text without the throws clause), `toGenericString` (the same), `equals`,
  `hashCode`, and `AccessibleObject`'s `setAccessible`, `trySetAccessible`, `isAccessible`,
  `canAccess` (true), `isAnnotationPresent` (false).
- **`Constructor`**: `newInstance` (`InstantiationException` for an abstract class), the same
  accessors; **`Field`**: `get`, `set` (the JVM's `Can not set [static] [final] T field C.f to
  X` messages, `null value`, `IllegalAccessException` for a final field), `getType`,
  `isEnumConstant`, `toString`.
- **`java.lang.reflect.Array`**: `get`, `set`, the eight `getX` and `setX`, `getLength`,
  `newInstance(Class, int...)`, with HotSpot's order of checks and messages (`Argument is not
  an array`, `Argument is not an array of primitive type`, `argument type mismatch`, `array
  element type mismatch`, an `ArrayIndexOutOfBoundsException` without message).
- **`Modifier`** is plain Java and translated (the closure has `Modifier.java`); jrt keeps its
  `Acc...` constants.
- **`InvocationHandler`** is an interface; **`Proxy.newProxyInstance`** throws
  `UnsupportedOperationException`: classes cannot be made at run time. `Reflector.boxArg`'s
  adaptation of an `IFn` to a functional interface goes through `jrt.AdaptFn(c, f)`, which is
  `ClassInfo.FromFn` (A13).
- **`ClassLoader`**: the application loader (`getSystemClassLoader`, `getClassLoader` of
  Arbace's classes) and the platform loader (its parent); `loadClass` reads the registry
  without initializing. `getResource*` are the host's (phase 2a).

Arbace's `Reflector` itself is tested in Go (`rGetMethods`, `rMatch`: its `getMethods`,
`isCongruent`, `paramArgTypeMatch` and `Compiler.subsumes`, transcribed): arity, staticness,
the bridge set aside, interface methods with `Object`'s added, overloads by argument class
(`over(String)` over `over(Object)` for a String).

## Charsets, locales, dates

**Charsets.** `Charset.forName` (with `Charset.lookup`'s checks: `Null charset name`,
`IllegalCharsetNameException` for an illegal name, `UnsupportedCharsetException` for an unknown
one), `forName(name, fallback)`, `isSupported`, `defaultCharset` (UTF-8, JEP 400), `name`,
`displayName`, `aliases` (as Go strings), `contains`, `canEncode`, `isRegistered`, `equals`,
`hashCode`, `compareTo`, `toString`; the classes `sun.nio.cs.UTF_8` (extending `Unicode`),
`ISO_8859_1`, `US_ASCII` with their `INSTANCE`s; `StandardCharsets.UTF_8`, `ISO_8859_1`,
`US_ASCII`; `new String(byte[], Charset)`, `new String(byte[], int, int, Charset)`,
`getBytes(Charset)` over phase 1's coding. jrt has these three charsets only (V9);
`StandardCharsets.UTF_16*` are left out. Encoders, decoders and buffers (`java.nio`) are cut.
(Since: six charsets, `UTF_16*` added in phase 2B (step 5); the heap buffers translated, "The
JDK's resource data".)

**Locales** (root locale data only, as decided for `Formatter`; superseded: jrt's own locale
providers in "Time" (TM4), then jdk26u's `Locale`, `DecimalFormatSymbols` and java.text in "Text
and locales" (TL5); the hand-written `LocaleProviderAdapter` and `LocaleResources` are gone):

- `Locale`: `ROOT`, `ENGLISH`, `US`, `UK`, `of` and the deprecated constructors (language
  lower case, country upper case), `getLanguage`, `getCountry`, `getVariant`, `toString`,
  `toLanguageTag` (`und`, a malformed variant as `x-lvariant-V`), `equals`, `hashCode`
  (BaseLocale's), `clone`.
- **The default locale is `en_US`** (`getDefault()`, `getDefault(Category)`): `Formatter`
  takes its `Locale.US` path for grouping, which needs no `DecimalFormat` (cut), and a JVM
  started in an English, US environment has the same default.
- `Locale.Category` is an enum (`DISPLAY`, `FORMAT`).
- `DecimalFormatSymbols`: the root locale's symbols (`0 , . - % ‰ # ; ∞ NaN E`), the currency
  `$`/`USD` for the United States and `¤`/`XXX` otherwise.
- `LocaleProviderAdapter.getAdapter`, `getResourceBundleBased`, `getLocaleResources` and
  `LocaleResources.getNumberPatterns` (`#,##0.###`, `¤ #,##0.00`, `#,##0%`) exist for
  `Formatter`'s declarations; the path that uses them needs `DecimalFormat`, which is cut.
- `String.toLowerCase(Locale)` and `toUpperCase(Locale)` apply the root locale's mapping for
  every locale: no Turkish, Azerbaijani or Lithuanian rules (a deviation for those locales,
  which jrt cannot name in the JDK's way anyway).

**`Date`** (the user's decision: `#inst` over a small `Date` on Go's `time`):

- `Date()`, `Date(long)`, the deprecated `Date(y, m, d[, h, mi[, s]])`, `getTime`, `setTime`,
  `before`, `after`, `equals`, `hashCode`, `compareTo`, `clone`, `toString` (`Thu Jan 01
  00:00:00 GMT 1970`), `toGMTString`, the deprecated getters `getYear` ... `getSeconds`,
  `getDay`, `getTimezoneOffset` (0) and `Date.UTC`.
- The default time zone is GMT, so the deprecated getters and `Date.UTC` are UTC. (Since
  "Time", TM5: the host's zone, through jdk26u's `TimeZone`, as on the JVM.)
- The calendar is Java's: Julian before the cutover 1582-10-15, Gregorian from it.
  - `Date.UTC` normalizes as jdk26u's `Date.normalize` does: out-of-range fields count on,
    the year's calendar is chosen first and the other one when the result falls across the
    cutover, the year 1582 as `GregorianCalendar` (Gregorian when the date is on or after
    the cutover, else Julian).
  - Printed years are years of the era (`toString` of 1 BC prints 1).
- **What the `arbace.instant` rework needs** (a Go-build variant, j2g's, later):
  - **Reading** `#inst`: the regex and `validated` as they are, then `Date.UTC(years - 1900,
    months - 1, days, hours, minutes, seconds)`, minus the offset (sign × (hours × 60 +
    minutes) × 60,000), plus nanoseconds ÷ 10^6. This equals the JVM's
    `GregorianCalendar` construction (tested on 15 timestamps, the cutover's included).
  - **Printing** (`print-method`, `print-dup` of `Date`): `#inst "yyyy-MM-ddTHH:mm:ss.SSS-00:00"`
    from `getYear() + 1900` (zero-padded to 4 digits; already the year of the era), `getMonth()
    + 1`, `getDate`, `getHours`, `getMinutes`, `getSeconds`, and `getTime()` mod 1000
    (floored). `Date.InstantText` (Go) is the same text, for jrt's own use.
  - The `Calendar` and `Timestamp` readers and printers are cut: `read-instant-calendar` and
    `read-instant-timestamp` are dropped by the variant. (Restored in phase 2B (step 5),
    "Dates".)
  - `ThreadLocal`, `SimpleDateFormat`, `TimeZone` and `GregorianCalendar` are no longer
    needed by it.

## Coverage of the edge

Phase 2b's classes, the members the translated JDK calls (`.tmp/jrt/edge.edn`), all
implemented:

| class | edge | done |
|---|---:|---:|
| `Class` | 9 | 8 (`getResourceAsStream`: the host, phase 2a) |
| `reflect.Array` | 1 | 1 (and the 20 Arbace uses) |
| `Charset`, `sun.nio.cs.UTF_8`, `ISO_8859_1` | 2, 1, 1 | all |
| `String` (`Charset` and `Locale` overloads) | 4 | 4 |
| `Locale`, `Locale$Category` | 6, 1 | all |
| `DecimalFormatSymbols` | 6 | 6 |
| `LocaleProviderAdapter`, `LocaleResources`, `ResourceBundleBasedAdapter` | 3, 1, class | all |
| `Date` | 1 (`<init>()`) | 1 |
| `ClassLoader` (rework) | 1 (`getSystemClassLoader`) | 1 |
| `jdk.internal.foreign.Utils` | 1 | 1 |

`bin/jrt manifest` reports 7 edge members of the hand-written classes undefined, none of them
phase 2b's: `Class.getResourceAsStream`, `System.err`, `getProperty`, `lineSeparator`,
`nanoTime` (phase 2a), `String.format` (after j2g, over the translated `Formatter`),
`String.lines` (`Stream`: cut).

Arbace's reflective uses (`java-surface.edn`, runtime and REPL): all of `Class`'s 23 and 22
except `getAnnotation`, `getModule`, `getPackage`, `getNestHost`, `getRecordComponents`,
`getTypeParameters` (annotations, modules and generics are cut, §12); all of `Method`'s,
`Executable`'s, `Field`'s, `Constructor`'s and `Array`'s except `Method.getAnnotation` (used for
`WarnBoxedMath`: the `Compiler` variant drops it), `getGenericParameterTypes` and
`getTypeParameters`.

**The rework items** (JRT-SOURCES.md):

- `ClassLoader`: minimal, above.
- `VarHandle` and `MethodHandles.byteArrayViewVarHandle` (`jdk.internal.util.ByteArray`,
  `ByteArrayLittleEndian`): no jrt code; j2g's variants of the two classes write the
  accesses as shifts.
- `SerializedLambda` (`$deserializeLambda$` of `Comparator`, `Map`, `TreeMap`),
  `ConstantDescs` and `DynamicConstantDesc` (`describeConstable` of the wrappers): unreached,
  so j2g's reachability pass stubs the methods and the references disappear (the user's
  decision for the closure); no jrt code.
- `ObjectMethods.bootstrap` (a record's `equals`, `hashCode`, `toString`): j2g generates them
  (§7.13); no jrt code.

**Left to phase 2a** (the host and `SharedSecrets`): `SecureRandom` (seeded by the host; since
"Security", SC4, jdk26u's),
`JavaObjectInputStreamAccess.checkArray` and `JavaUtilCollectionAccess` (with
`SharedSecrets`), `PrintStream`, `OutputStreamWriter`, `FileOutputStream`, `File`. `System`'s
`Class` object `System_class` is also 2a's: once it exists, `bin/jrt manifest` generates
`System`'s member table.

**`Objects`, `Arrays`** are translated (both in the closure): no jrt code.

## Tests (phase 2b)

| test | what |
|---|---|
| `TestReflectLookups` | the hand-written hierarchy: `getMethods`' merge (overrides, the bridge, the default method, an interface's static method not inherited, `Object`'s methods), `getMethod`'s choice of the covariant method over the bridge, `getDeclaredMethods` with a protected member, `Reflector`'s `getMethods` and `matchMethod`, varargs and modifiers, `getFields`' order, constructors, `Method.equals` |
| `TestReflectInvoke` | 23 cases: virtual dispatch through a superclass's and an interface's `Method`, a default method, widening (`Integer` to `long`, `Short` to `int`), mismatches, null arguments, a static varargs method, receivers of another class and null, a Go run-time error wrapped in `InvocationTargetException`, constructors (widening, a thrown exception, an abstract class), fields (widening, final, null, another class, statics, an interface's constant) |
| `TestBoxing` | `Box`'s caches, `Unbox`'s widenings and refusals |
| `TestClassLoaders` | the loaders, `loadClass`, `getClassLoader`, `forName` of an array class, `checkNonNegativeArgument` |
| `TestReflectAgainstJVM` | 279 cases of `reflect.txt`: `getMethods` of 17 jrt classes (the signatures the JVM lists that jrt's tables hold), `getMethod`, `getConstructor`, `getField`, `getFields`, `getConstructors` (their `toString`), 61 `Method.invoke`, `newInstance`, `Field.get`/`set`, `Class`'s names, modifiers, loaders and enum constants, 38 `Array` operations |
| `TestCharsetsAgainstJVM` | 148 cases: names and aliases, the checks, encoding and decoding (malformed input), `Charset`'s methods |
| `TestLocalesAgainstJVM` | 113 cases: `Locale`'s methods, the default, `DecimalFormatSymbols`, case mapping |
| `TestDatesAgainstJVM` | 883 cases: 536 instants (fixed ones around the cutover, years 1 BC to 292,278,994, the extremes of `long`, 500 random) each with `toString`, `toGMTString`, the getters, `hashCode`, the `#inst` text (`InstantText` and the getters' composition); 332 `Date.UTC` (the cutover, overflowing fields, 300 random); 15 `#inst` readings through `Date.UTC` |

The JVM's helpful `NullPointerException` messages are accepted as the bare class (A6). The
JVM's charset `UTF-16` is skipped (V9).

Results (2026-10-08), the whole package: linux/amd64 2.0 s, linux/arm64 under `qemu-aarch64`
17 s, linux/amd64 with `-race`: all pass.

## Decisions (phase 2b)

- **Boxing lives in jrt, not in the invokers** (A11): one `Unbox` and one `Box` instead of a
  conversion per parameter of every generated invoker, and the evaluator can call an invoker
  with Go values directly (no boxing on hinted interop).
- **The wrappers are stand-ins** (`standin_reflect.ae`) until j2g translates jdk26u's
  `Integer` and the others; jrt's `Box`/`Unbox` use their final names (`F_value`,
  `Integer_ValueOf_I__Integer`), and `valueOf` caches as jdk26u's do, so that
  `(identical? (Integer/valueOf 5) (Integer/valueOf 5))` holds through reflection too.
- **Annotations**: none kept, except that `Class.isAnnotationPresent(FunctionalInterface)` is
  answered by `ClassInfo.FromFn != nil`, which `Compiler.FISupport.maybeFIMethod` needs.
- **`getExceptionTypes` is empty** and `toString` has no throws clause: `NewInstanceExpr`'s
  `exclasses` only feed the class writer, which the evaluator does not have.
- **`getGenericInterfaces`** returns the interfaces as `Class` objects in a `Type[]`; generic
  types are cut, so `HashMap.comparableClassFor` finds no `ParameterizedType` and orders tree
  bins of comparable keys by `tieBreakOrder`, not `compareTo` (iteration order unchanged).
- **`Proxy`** is unsupported; `AdaptFn` replaces it for functional interfaces.
- **Access** is not checked: the tables hold what Clojure may reach; `canAccess` is true,
  `setAccessible` records a flag, a final field's `Set` is nil.
- **`Object`'s table** lists its 9 public methods and its protected `clone` (a declared member
  `NewInstanceExpr.gatherMethods` offers `deftype` and `reify`).

## Amendments (phase 2b, accepted 2026-10-08)

All accepted 2026-10-08; J2G-SPEC names them R11-R19 (§16), apart from phase 2a's A11-A16.

- **A11** (§5.11): the tables' value convention above: invokers take and return Go
  representations; jrt's `Method.invoke`, `Constructor.newInstance` and `Field.get`/`set` unbox
  and widen arguments and box results. §5.11's "boxing as Field.get/set do" in the invokers is
  replaced. `Invoke` is never nil; `Set` is nil for final fields; `New` nil for abstract classes.
  *(R11; accepted 2026-10-08, folded into J2G-SPEC §5.11, §10.1.)*
- **A12** (§5.11): the normative format of "The member tables": the modifiers as
  `getModifiers` reports them (bridge, varargs, synthetic, native kept), `Params` nil for no
  parameters, class expressions valid at `init`, one entry per member in its declaring class's
  table. *(R12; accepted 2026-10-08, folded into J2G-SPEC §5.11.)*
- **A13** (§5.11, §10.1): `Proxy.newProxyInstance` throws `UnsupportedOperationException`; the
  `Reflector` variant's `boxArg` calls `jrt.AdaptFn(paramType, arg)` (the interface's
  `FromFn`) instead. j2g sets `FromFn` on every interface `Compiler.FISupport` may adapt (the
  `@FunctionalInterface` ones), and `isAnnotationPresent(FunctionalInterface)` reads it. *(R13;
  accepted 2026-10-08, folded into J2G-SPEC §5.11, §7.11, §10.1, §12.)*
- **A14** (§11, A5): jrt's new API names: `As`, `Box`, `Unbox`, `AdaptFn`, `Method.Info`,
  `Constructor.Info`, `Field.Info`, `Charset.Aliases`, `Date.InstantText`; the classes of the
  structure table; `Math_PI`, `Math_E`, `Math_TAU` (and `StrictMath`'s) as constants. *(R14;
  accepted 2026-10-08, folded into J2G-SPEC §11.)*
- **A15** (§16 Q13): j2g's list of classes whose declared members the tables hold, so far:
  `java.util.Random` (`getDeclaredField("seed")`, with phase 2a's `Unsafe`). `Object`'s
  protected `clone` is jrt's. *(R15; accepted 2026-10-08, folded into J2G-SPEC §5.11, §16 Q13.)*
- **A16** (§12): `getExceptionTypes` empty, `Method.toString` without throws clause, no
  annotations but `FunctionalInterface` through `FromFn`, generic reflection returning plain
  `Class` objects. *(R16; accepted 2026-10-08, folded into J2G-SPEC §5.10, §12.)*
- **A17** (JAVA-SURFACE.md decision 2): the default locale is `en_US` with the root locale's
  data, and `String`'s `Locale` overloads use the root mapping for every locale. *(R17; accepted
  2026-10-08, folded into J2G-SPEC §12.)*
- **A18** (V9): jrt's charsets are UTF-8, ISO-8859-1 and US-ASCII; `Charset.forName` throws
  `UnsupportedCharsetException` for the others. *(R18; accepted 2026-10-08, folded into J2G-SPEC
  §12, with V9 widened.)*
- **A19** (A9): `standin_reflect.ae` (the wrappers, `Type`, `InvocationTargetException`)
  joins the stand-in files deleted when j2g's output joins the build. *(R19; accepted 2026-10-08,
  folded into J2G-SPEC §4.3.)*

## Sources (phase 2b)

- jdk26u (`/root/jdk26u`, openjdk/jdk26u at `baf63fb`), `src/java.base/share/classes/`:
  `java/lang/PublicMethods.java` (`MethodList.merge`), `java/lang/Class.java`
  (`privateGetPublicMethods`, `getMethod`'s search, `methodToString`, the field search),
  `java/lang/reflect/Executable.java` (`sharedToString`), `Method.java`, `Field.java`,
  `Modifier.java` (`toString`, `methodModifiers`), `InvocationTargetException.java`,
  `jdk/internal/reflect/DirectMethodHandleAccessor.java` and
  `DirectConstructorHandleAccessor.java` (the argument checks' messages),
  `FieldAccessorImpl.java` (`getSetMessage`), `java/util/Date.java` (`normalize`, `UTC`,
  `toString`, `toGMTString`, `getCalendarSystem`), `java/util/GregorianCalendar.java`
  (`computeTime`'s cutover rule), `java/util/Locale.java`, `sun/util/locale/BaseLocale.java`
  (`hashCode`), `java/util/Formatter.java` (its locale uses),
  `jdk/internal/foreign/Utils.java`.
- The JVM (JDK 26 as Arbace runs on it) for the differential data: charset aliases, locale
  hash codes and tags, `DecimalFormatSymbols`, the reflection messages, the `#inst` texts.
- Arbace: `arbace/lang/Reflector.ae`, `Compiler.ae` (`FISupport`, `QualifiedMethodExpr`,
  `NewInstanceExpr.gatherMethods`, `subsumes`), `arbace/instant.ae`.

# Phase 2a (step 3): threads, concurrency, Unsafe, System and the host

B1a step 3, phase 2a (branch `jrt-threads`, 2026-10-08): the goroutine-local slot of the patched
Go runtime, `Thread` over it, thread locals, interrupts, the `java.util.concurrent` classes the
translated JDK and Arbace use (atomics, locks, executors, latches), `Unsafe`, references,
`System`, `Runtime` and the host interface. Phase 2b (reflection and the remaining shims) runs
in parallel on another branch.

State: the package builds and passes `go vet` for linux/amd64 and linux/arm64 with the patched
runtime; its 46 Go tests (28 of phase 1, 18 new) pass on amd64, on arm64 under `qemu-aarch64`
and under the race detector (amd64). Of the edge's 95 members of these classes, 89 are
implemented; the 6 others wait for classes that are cut or not written yet (Coverage, below).

## Structure

| path | what |
|---|---|
| `overlay/go/runtime.ae` | the patched runtime files as Go forms (not a package of the program): `ns go.runtime`, `go/package runtime :files [...]` naming the four |
| `overlay/go/runtime/arbace_local.ae` | the new file `arbace_local.go`: `arbace_getLocal`, `arbace_setLocal` (one-argument `//go:linkname`, `//go:nosplit`), and `arbaceBoundsFix` (gc for arm64's bounds records, below) |
| `overlay/go/runtime/panic.ae` | `panic.go` of the toolchain's runtime, converted as `proc.ae` is, with one line marked `; Arbace`: `panicBounds64` calls `arbaceBoundsFix` before it panics (window-getmethod-1224). gc for arm64 (go1.27.1, `cmd/compile/internal/arm64/ssa.go`'s `LoweredPanicBoundsCR`) moves a constant index or bound outside 0..31 into a register but records it as the constant 0 (or 1), where amd64 sets `xIsReg`; where that recorded constant could not have failed the check against the length, the value is the register's. Left as recorded: an index 0 or 1 against a length 0 (or 1), a slice bound 1 against 0 (an empty array's -1 shows as 0). jrt's `TestRuntimeErrorMessages` holds the rows |
| `overlay/go/runtime/proc.ae`, `runtime2.ae` | `proc.go` and `runtime2.go` of the toolchain's runtime, converted by `bin/repr-go read --goos linux runtime` (the same forms for amd64 and arm64), with the patch's two lines, each marked `; Arbace` |
| `go/arbace/jrt/thread.ae` | the slot (linkname pulls), thread numbers, `Thread` (non-leaf), `CurrentThread`, start/join/sleep/yield/interrupt, handlers, `RunMain`, `Go`, `RunnableOf`, `Thread.ofVirtual()`, `header` |
| `threadlocal.ae` | `ThreadLocal` (non-leaf), `ThreadLocal$SuppliedThreadLocal`, `InheritableThreadLocal`, `ThreadLocalRandom`'s probes |
| `threadid.ae` | `currentThreadID`, now the current `Thread`'s number (phase 1's file, body replaced) |
| `atomic.ae` | `Volatile.CompareAndSet`/`Swap`, `AtomicInteger`, `AtomicLong`, `AtomicBoolean`, `AtomicReference` |
| `locks.ae` | `Lock`, `Condition`, `ReentrantLock` and its conditions, `ReentrantReadWriteLock` (+ `ReadLock`, `WriteLock`), `LockSupport` |
| `executor.ae` | `ThreadFactory`, `Executor`, `ExecutorService`, `Future`, `Executors`, the pools, `FutureTask`, `CountDownLatch` |
| `unsafe.ae` | `jdk.internal.misc.Unsafe`, `RegisterGoType` |
| `reference.ae` | `Reference`, `WeakReference`, `SoftReference`, `ReferenceQueue` |
| `host.ae` | `Host`, `HostFile`, `HostFileInfo`, `OSHost`, `SetHost`/`CurrentHost`, the standard streams `Stdin`/`Stdout`/`Stderr` |
| `system.ae` | `System`'s clocks, properties, `getenv`, `exit`, `gc`, `lineSeparator`; `Runtime`; `StderrPrint` pointed at `Stderr` |
| `standin_timeunit.ae` | a hand-written stand-in for `java.util.concurrent.TimeUnit` (deleted when j2g translates it) |
| `thread_test.ae`, `concurrent_test.ae`, `system_test.ae` | the tests and benchmarks |

Hand-written: about 3,600 lines of jrt forms and 900 of tests; the overlay's converted files are
5,800 lines of forms (370 KB).

## The goroutine-local slot (J2G-SPEC §9.3)

The patch is §9.3's, unchanged: a field `arbaceLocal unsafe.Pointer` after `coroarg` in `g`
(`runtime2.go`), `gp.arbaceLocal = nil` in `gdestroy` (`proc.go`, with the other fields cleared
there), and `arbace_local.go` with the two linknamed functions.

**As Go forms.** `proc.go` and `runtime2.go` are held as the converter's forms of the toolchain's
files plus the two lines; `arbace_local.go` as hand-written forms. This is §16 Q19's
"the runtime's converted files with the three changes".

**How it is built.** `bin/jrt overlay` prints the three files (`bin/repr-go print --layout gofmt`)
into `$JRT_WORK/overlay/runtime/` and writes `$JRT_WORK/overlay/overlay.json`, which replaces
`$ARBACE_GOROOT/src/runtime/proc.go` and `runtime2.go` and adds `arbace_local.go` (Go's `-overlay`,
BUILD.md amendment B5). `bin/jrt build` and `bin/jrt test` make it when it is missing or older
than the forms, and pass it to `go build`, `go vet` and `go test` (`-race` included). A program
built with `bin/build-go --overlay $JRT_WORK/overlay/overlay.json DIR` links. Without the
overlay, jrt fails to link (`relocation target runtime.arbace_setLocal not defined`), so a build
cannot silently miss the patch. Checked with a small program of Go forms using `RunMain`, a
thread and a thread local, built for amd64 and arm64 (run under `qemu-aarch64`).

**Pinned to the toolchain.** The forms are TamaGo's go1.27.1 `proc.go` (which differs from
upstream go1.27.1's by TamaGo's `GOOS=tamago` paths) and `runtime2.go` (identical to
upstream's). `bin/jrt overlay --check` converts `$ARBACE_GOROOT`'s runtime again and requires the
two forms files to equal the conversion but for the lines marked `; Arbace`: with Alpine's
upstream tree (`ARBACE_GOROOT=/usr/lib/go`) it fails on `proc.go`, as it should, and a toolchain
update shows up the same way. The same forms serve `GOOS=tamago` (B1b): the files have no
build constraints.

## Threads (J2G-SPEC §8.4)

- **`Thread`** is a non-leaf class (`ForkJoinWorkerThread` extends it): `Thread_I`, `Impl_...`,
  `Ctor...`, the dispatch methods (§5.4). Its struct holds the whole object (`self`), the Java id
  (`tid`, from 1, never reused), the lock number (`num`), the name, target, state (new, alive,
  terminated), daemon flag, priority, `done` (closed at the end, for `join`), the interrupt token
  `intr`, the permit `park`, the uncaught-exception handler and the thread-local maps.
- **The current thread**: `CurrentThread()` reads the slot (3.4 ns). A goroutine jrt did not
  start (Go's `main`, tests, a `go` statement in Go code) gets a Thread on first use
  ("adopted"): a daemon named `Thread-N`, alive.
- **Thread numbers** (the thin lock's 22-bit owner field; A7): numbers come from a free list.
  A jrt thread frees its number when its run ends. An adopted goroutine's number is freed by a
  `runtime.AddCleanup` on its Thread, which becomes unreachable when the goroutine ends and
  `gdestroy` clears the slot. So numbers stay below the peak count of live threads (tested:
  2,000 sequential threads use numbers below 1,000), and the inflation fallback for numbers
  beyond 2^22 is never reached in practice.
- **The thread entry** (`threadEntry`, every goroutine Java code starts): takes a number, puts
  the Thread in the slot, runs `this.run()` under `Catch`, hands an uncaught exception to the
  thread's handler, else the default handler, else `Uncaught` (`Exception in thread "NAME"
  ...` on the standard error), then ends the thread (maps dropped, `done` closed, slot cleared,
  number freed, the non-daemon count decremented).
- **`RunMain(run) int`**: the program's main as the JVM runs it. The calling goroutine becomes
  the thread `main` (#3 when first, HotSpot's first id: threadIdentifier.cpp's `INITIAL_TID`); an uncaught exception is reported and makes the status 1;
  then the thread `main` ends, so that a `join` of it returns, and the goroutine is the thread
  `DestroyJavaVM` while it waits for the non-daemon threads and returns the status (`System.exit`
  ends the process before). `Go(name, f)` starts a Go function as a daemon jrt thread; `RunnableOf(f)` is
  a `Runnable` of a Go function.
- **Start, join, sleep, yield**: `start` copies the `InheritableThreadLocal` values (through
  `childValue`) and starts the goroutine; a second `start` throws
  `IllegalThreadStateException`. `join([millis[, nanos]])` waits on `done`, a timer and the
  interrupt token; `sleep` likewise, with Java's messages (`sleep interrupted`, `timeout value
  is negative`, `nanosecond timeout value out of range`); `yield` is `runtime.Gosched`.
- **Daemon status**: a new thread is a daemon when its creator is (adopted goroutines are
  daemons, `main` is not), as Java's rule; `setDaemon` after `start` throws
  `IllegalThreadStateException`.
- **Interrupts**: the status is a token in `intr` (a channel of capacity 1). `interrupt` sends
  it without blocking; `isInterrupted` is its length; `Thread.interrupted()` receives it without
  blocking. Every interruptible wait (`Object.wait` through phase 1's `interruptChan`, `sleep`,
  `join`, `lockInterruptibly`, `Condition.await`, `Future.get`, `CountDownLatch.await`,
  `ReferenceQueue.remove`) selects on the token and consumes it when it throws
  `InterruptedException`, which is Java's "the status is cleared when the exception is
  thrown". `park` returns on it and puts it back (the status stays set, as Java's).
- **Virtual threads**: goroutines like every thread, `isVirtual` true, always daemons, unnamed
  unless the builder names them. `Thread.ofVirtual().name(prefix, start).factory()` (Agent's)
  counts the names as Java's builder does.
- **Names, priorities, ids, `toString`**: as Java's: `Thread[#21,name,5,main]`,
  `VirtualThread[#22,name]/runnable`.
- **`getStackTrace()`**: the current thread's Java frames (phase 1's frame mapping); another
  thread's stack cannot be read from Go, so it is empty.
- **The context class loader** is not there (`ClassLoader` is reworked, JAVA-SURFACE.md). Since F27 (2026-11-08,
  doc/classes/JAVA-DEFERRED-TRIAGE.md, "As built: F27 (write-ahead)"; java.rmi's transport sets it around each call):
  `getContextClassLoader` and `setContextClassLoader` are jdk26u's, a field of the Thread set by its constructor to the
  creating thread's loader and by `setContextClassLoader` (no security manager, no check); an adopted thread's (the main
  thread's) is the system class loader, as the JVM's main thread's. jrt has no thread groups: the JDK classes that make
  threads in a group (sun.rmi.runtime.RuntimeUtil, JMX's communicator admins) are derived without one.

## Thread locals

- `ThreadLocal` (non-leaf: Var's dynamic bindings subclass it for `initialValue`) keeps its
  values in the current Thread's map, keyed by the `ThreadLocal` struct. The map is the
  thread's own, so no lock: `get` is a slot read and a map lookup (9.4 ns). Java's maps hold
  their keys weakly; jrt's hold them strongly, so a `ThreadLocal` dropped by the program stays
  in the maps of the threads that set it until they end (Arbace's are static).
- `withInitial(Supplier)` is `ThreadLocal$SuppliedThreadLocal`; `InheritableThreadLocal` uses a
  second map, copied by `start`.
- `ThreadLocalRandom`'s probes (`getProbe`, `advanceProbe`, `localInit`, used by
  `ConcurrentHashMap`'s counter cells) live in the Thread, with Java's constants.
  `ThreadLocalRandom.current()` waits for the translated `Random`, its superclass. (Since
  "Concurrency", JC4: `ThreadLocalRandom` translated, the probes jdk26u's.)

## Concurrency

**Atomics** (§8.2): `AtomicInteger`, `AtomicLong`, `AtomicBoolean` are `sync/atomic` values;
`AtomicReference` is a `Volatile[any]` with a compare-and-set. `Volatile.CompareAndSet` compares
by identity (Go's `==` on the values as `any`: pointers for Java objects) and swaps the box
pointer; if that CAS fails while the value is still identical (another store of the same
reference), it retries, so it is linearizable as Java's. Java's `AtomicInteger` and `AtomicLong`
extend `Number`, which is translated: until it joins, they embed `Object` and have `Number`'s
methods themselves (A12).

**Locks.** A lock's state is under a `sync.Mutex`; a thread that must wait takes the lock's
*gate*, a channel the next release closes, and selects on it, its interrupt token and a timer.
That gives `lockInterruptibly`, timed `tryLock` and timed `await` without polling.

- `ReentrantLock`: owner and hold count; `unlock` by another thread throws
  `IllegalMonitorStateException`; fairness is not kept (a fair lock is a non-fair one).
- Its conditions: waiters first in, first out, one channel each. `await` releases the lock fully,
  waits, takes it again uninterruptibly with its hold count, then throws
  `InterruptedException` if it was interrupted; a signal that races with the interrupt or the
  timeout wins and the interrupt status is set again, so no signal is lost (Java's
  `transferAfterCancelledWait`). `signal` without the lock throws
  `IllegalMonitorStateException`.
- `ReentrantReadWriteLock`: reentrant read holds per thread, a reentrant writer that may take
  the read lock (downgrading), and Java's non-fair rule against writer starvation: a waiting
  writer blocks new readers that hold no read lock yet. The write lock's `newCondition` throws
  `UnsupportedOperationException` (unused).
- `LockSupport`: the permit is a channel of one; `park` may return spuriously, as Java's.

**Executors.** `newCachedThreadPool` (no limit, idle workers kept 60 s),
`newFixedThreadPool` (n workers, kept, an unbounded queue), `newSingleThreadExecutor`,
`newThreadPerTaskExecutor(factory)` and `newVirtualThreadPerTaskExecutor()` (a new thread per
task). Workers are jrt threads made by the pool's `ThreadFactory` (Agent's factories name them),
so they are Java threads with their slot. A task given to `execute` that throws ends its worker,
whose thread reports the exception (Java's `ThreadPoolExecutor`); `submit` wraps the task in a
`FutureTask`, which keeps it. `shutdown`, `isShutdown`, `isTerminated`, `awaitTermination`,
`close`; `shutdownNow` (it returns a `List`) and `invokeAll`/`invokeAny` are not there.
Rejection: `RejectedExecutionException("Task ... rejected from ...")`. (Superseded: the pools,
`Executors` and `FutureTask` are jdk26u's since "Concurrency", JC5.)

**`FutureTask`**: `get` (with `ExecutionException(cause)`, `CancellationException`,
`InterruptedException`, and `TimeoutException` for the timed one), `cancel(mayInterrupt)`
(succeeds on a running task, as Java's, and interrupts its runner), `isDone`, `isCancelled`.
**`CountDownLatch`**: the count under a mutex, a channel closed at zero.
`CyclicBarrier` and `Semaphore` are not used by Arbace or the translated classes. (Since:
`CyclicBarrier` translated in phase 2B (step 5); `Semaphore` hand-written, "Semaphore".)

**References.** A `WeakReference` holds a `weak.Pointer` to the referent's header (every Java
object's first field, so its address is the object's) and the referent's type word, from which
`get` rebuilds the `any` (no allocation). With a queue, a `runtime.AddCleanup` on the referent
enqueues the reference when the referent is collected (Keyword's and Symbol's tables;
`Util.clearCache` polls). Tested with forced GCs: an unreachable referent is cleared and its
reference enqueued, a reachable one stays, the referent's Java type survives. `SoftReference`
holds its referent strongly: Go has no memory-pressure-sensitive pointers, so it is cleared only
by `clear` (Arbace's soft references are `DynamicClassLoader`'s class cache, cut, and
`CharacterName`'s cache). Go's caveat applies: an object without pointers smaller than 16 bytes
may share a tiny-allocator block and never be collected separately; interned keywords and
symbols have pointers.

**Monitors with the slot.** Phase 1's monitors are unchanged but for two things: the thread
number comes from the slot, and `MonitorEnter`/`MonitorExit` take the header by address (the
`any`'s data word: every Java object begins with its header) instead of asserting `Object_I`
and calling `Self_Object` (a change to phase 1's `monitor.ae`, two lines). A non-Java Go value
is no longer rejected there; j2g passes only Java objects.

**Memory model.** Go's `sync/atomic` operations are sequentially consistent, as Java's volatile
accesses, so atomics, `Unsafe`'s int, long and pointer slots and `Volatile` give Java's
guarantees. The locks, the gate channels and the striped locks give the happens-before edges
of Java's locks (the race detector checks the tests' plain counters guarded by them). The
weaker accesses (`lazySet`, `setRelease`, `getAcquire`, `putReferenceRelease`,
`getReferenceAcquire`, `storeFence`) are the sequentially consistent ones: stronger than Java
requires, correct. What §8.3 says of racy publication stays: a data race on an interface field
outside `Unsafe` and `Volatile` is a bug the race detector finds.

## `Unsafe` (J2G-SPEC §9.2)

- **Array offsets** are the JVM's numbers: base 16, scales 1, 2, 4, 8 and 4 for references (as
  compressed oops). Java's arithmetic on them holds (`ConcurrentHashMap`'s
  `ABASE + ((long) i << ASHIFT)`, `ArraysSupport`'s byte offsets), and `Unsafe` maps an offset
  back to the element of the Go slice, or to its bytes for the unaligned and byte accesses
  (`getLongUnaligned`, `putCharUnaligned`, `putByte`), bounds-checked
  (`ArrayIndexOutOfBoundsException`).
- **Field offsets** are keys into jrt's table of fields: `objectFieldOffset(Class, name)` finds
  `F_name` in the class's Go struct type (through embedded superclasses), and records its Go
  offset and how its Go type is accessed. The struct type comes from `RegisterGoType(C_class,
  reflect.TypeFor[C]())`, which j2g calls for the classes whose fields reach
  `objectFieldOffset` (A11).
- **Access by representation**: `int32`/`atomic.Int32` and `int64`/`atomic.Int64` slots with
  `sync/atomic`; a pointer slot (a leaf class, `String`, an array, or `atomic.Pointer[T]` for a
  volatile one) with atomic pointer operations and the pointer type's type word; an `any` slot
  (array elements) or another interface slot (`C_I`, through `reflect`) under one of 64 striped
  locks keyed by the slot's address; a `Volatile` field through its own CAS. `float32` and
  `int8` fields for `putFloat`/`putByte`.
- **Fences** are an atomic operation (Go has no weaker one); `isBigEndian` is false on both
  targets.

## `System`, `Runtime` and the host (J2G-SPEC §9.4)

**The host interface** is `jrt.Host`, one Go interface in `host.ae`: the standard streams,
files (`Open` with `os.O_*` flags, `Stat`, `ReadDir`, `Remove`, `Mkdir`, `Rename`, `Getwd`),
the clocks (`Now`, `Nanotime`), the environment (`Getenv`, `Environ`), the command line
(`Args`), `NumCPU`, `RandomBytes` (for `SecureRandom`), embedded resources (`Resource`), and
`Exit`. `OSHost` is B1a's, over `os`, `time` and `crypto/rand` (its `Resources` field takes an
`fs.FS`, such as an `embed.FS`). `SetHost` swaps it (B1b's monitor calls; the tests capture the
standard error and the exit code this way). jrt reaches the operating system nowhere else
(phase 1's `os.Stderr` in `StderrPrint` is replaced at init); the timed waits use Go's runtime
timers (`time.NewTimer`, deadlines from `time.Now`), which TamaGo's runtime provides too.

**The standard streams** are `jrt.Stdin`, `Stdout`, `Stderr` (`*HostStream`): unbuffered byte
streams over the host's, one lock each, with `Write`, `WriteString`, `Read`. `System.in`,
`out` and `err` are `InputStream` and `PrintStream` fields, classes that are translated (or are
2b's shims): when they exist, `System_err` and the others are defined over these streams, and
`StderrPrint` (now writing to `Stderr`) goes through `System.err`, so that `setErr` redirects
`printStackTrace`. (Until java-main-aot-1225 it did not: an `init` of `system.go`, run after
`j2g_support.go`'s, set it to the host's again. Its first value is the host's now, and no `init` sets it.)

**`System`**: `nanoTime` (the host's monotonic clock), `currentTimeMillis`, `getenv(String)`,
`exit` (runs the `Runtime` shutdown hooks, then the host's `Exit`), `gc`, `lineSeparator`,
`getProperty` (both), `setProperty`, `clearProperty` with Java's checks (`key can't be null`,
`key can't be empty`), and `PropertyNames` for Go. The properties are made from the host on
first use: `java.version` 26, `java.class.version` 70.0, `os.name` Linux, `os.arch` (`amd64`,
`aarch64` as the JVM names it), separators, encodings UTF-8, `java.io.tmpdir`, `user.dir`,
`user.home`, `user.name`. `System.getProperties()` and `getenv()` return translated classes
(`Properties`, a `Map`) and come with them.

**`Runtime`**: `getRuntime`, `availableProcessors` (the host's), `freeMemory`, `totalMemory`,
`maxMemory` (Go's memory limit), `gc`, `exit`, `halt`, `addShutdownHook` (the hooks run at
`System.exit` and, since amendment FS5, when `RunMain`'s main and the non-daemon threads end). `Runtime.version()`
waits for `Runtime$Version`.

## Coverage of the edge

The members the translated JDK classes call (`.tmp/jrt/edge.edn`), for phase 2a's classes:

| class | edge | done | not done, and why |
|---|---:|---:|---|
| `Unsafe` | 39 | 38 | `objectFieldOffset(Field)` (`Random`'s `readObject`, serialization; needs 2b's `Field`, then one line over the `Class, String` form) |
| `Thread` | 10 | 7 | `<init>(ThreadGroup, ...)`, `getThreadGroup`, `setContextClassLoader`: `ForkJoinWorkerThread`'s, with `ForkJoinPool` cut (`ThreadGroup` cut, `ClassLoader` reworked) |
| `ThreadLocal`, `ThreadLocalRandom` | 2, 4 | 2, 3 | `ThreadLocalRandom.current()` (`BigInteger`'s primality tests): its superclass `Random` is translated |
| `AtomicInteger`, `AtomicLong`, `AtomicReference` | 7, 5, 3 | all | |
| `ReentrantLock`, `Condition`, `LockSupport` | 7, 3, 2 | all | |
| `Reference`, `SoftReference`, `WeakReference` | 2, 2, 1 | all | |
| `System` | 6 | 5 | `err` (a `PrintStream`: with that class) |
| `Runtime` | 2 | 2 | |

Arbace's own uses (JAVA-SURFACE.md) of these classes are all there but `Thread`'s context class
loader, `Runtime.version()`, `Runtime.exec` (cut; since "Processes", PR4), `System.in`/`out`/`err`,
`System.getProperties()` (since "Sockets") and `loadLibrary` (cut). `sun.misc.Signal` (the REPL's interrupt
handler) is not in phase 2a.

The manifest (`bin/jrt manifest`) now lists 29 more classes, among them the interfaces jrt
writes (`Lock`, `Condition`, `Executor`, `ExecutorService`, `Future`, `ThreadFactory`,
`Thread$UncaughtExceptionHandler`, `Thread$Builder$OfVirtual`), whose methods
`test/jrt/manifest.ae` now reads from the Go interface types.

**Stand-ins added** (`test/jrt/standins.ae`): `IllegalThreadStateException`,
`ExecutionException`, `CancellationException` (which made `IllegalStateException` non-leaf),
`TimeoutException`, `RejectedExecutionException`, and the interfaces `Runnable`, `Callable`,
`Supplier`. `TimeUnit` is a hand-written stand-in (`standin_timeunit.ae`, an enum with
`toNanos` and `toMillis`), as the generator writes exceptions and interfaces only.

## Tests

| test | what |
|---|---|
| `TestCurrentThreadPerGoroutine` | 100 goroutines: each its own adopted Thread, stable, daemon, `Thread-N`; distinct numbers below 2^22 |
| `TestThreadStartJoin` | start, run, join, timed join, a second start, `setDaemon` after start, `toString`, names, priorities, ids |
| `TestThreadLocal` | per-thread values in 8 threads, `remove`, `withInitial` (one `initialValue` per thread), `InheritableThreadLocal` |
| `TestInterrupts` | interrupted `sleep`, `Object.wait`, `join` and `park`; the status set, read, cleared by `interrupted()` and by the exception |
| `TestUncaughtExceptions` | the message without a handler (through a captured host), the thread's and the default handler, `printStackTrace` on the standard error |
| `TestRunMain` | status 1 after an uncaught exception, the message, waiting for a non-daemon thread |
| `TestRunMainEnd` | a thread that joins `main` goes on once main returned; `main` is terminated, its handler null |
| `TestMainNumberFreedOnce` | `main`'s thread number is freed when it ends, not again when its `Thread` is collected |
| `TestHandlerThrows` | an uncaught exception handler that throws: HotSpot's line on the standard error |
| `TestThreadNumbersRecycled` | 2,000 sequential threads keep their numbers below 1,000 |
| `TestVirtualThreads` | the builder's counted names, `isVirtual`, daemon only, a started virtual thread |
| `TestAtomics` | 8 threads × 5,000: `incrementAndGet`, a `compareAndSet` loop on a long and on a reference (boxes), `AtomicBoolean` as a spin lock around a plain counter; identity CAS (an equal but different `String` does not match) |
| `TestUnsafeFields` | a class as j2g writes one: CAS on int, long and volatile int fields under contention; pointer, `atomic.Pointer`, `any`, interface and `Volatile` fields; `putFloat`, `putByte`; a superclass's field through a subclass |
| `TestUnsafeArrays` | `ConcurrentHashMap`'s `tabAt`/`casTabAt`/`setTabAt` arithmetic under contention (8 threads × 2,000 CAS increments of boxes in 16 slots: no lost update); unaligned reads, `putCharUnaligned`, `putByte`, bounds |
| `TestReentrantLock` | 8 threads × 2,000 nested lock/unlock around a plain counter; `tryLock`, timed `tryLock`, an interrupted `lockInterruptibly`, `unlock` by a non-owner |
| `TestCondition` | a bounded buffer (3 producers, 3 consumers, `notFull`/`notEmpty`); `awaitNanos` timing out with the hold count restored; an interrupted `await`; `signal` without the lock |
| `TestReadWriteLock` | 8 threads mixing reads and writes (no reader inside a write), downgrading, a timed write lock against a reader, the read unlock's message |
| `TestExecutors` | fixed pool (at most 3 at once, 3 threads, 20 futures), rejection after `shutdown`, `awaitTermination`; cached pool reusing one worker, `ExecutionException`, `TimeoutException`, `cancel(true)` interrupting the runner, `CancellationException`, a throwing `execute` task reported; per-task executor with named virtual threads |
| `TestCountDownLatch` | 4 waiters released at zero, a timed await, a negative count |
| `TestWeakReferences` | forced GCs: cleared and enqueued when unreachable, kept when reachable; the referent's type; `SoftReference`, `clear`, `enqueue`, timed `remove` |
| `TestSystem` | properties and their checks, `nanoTime`, `currentTimeMillis`, `getenv`, `availableProcessors`, `exit` through the host after a shutdown hook, the host's standard error |

Results (2026-10-08, `bin/jrt test`):

| architecture | result | time (wall, with printing) |
|---|---|---:|
| linux/amd64 | 46 tests pass | 2.0 s (6.7 s) |
| linux/arm64 (qemu-aarch64) | 46 tests pass | 17 s (22 s) |
| linux/amd64 with `-race` | 46 tests pass | 21 s (28 s) |

The concurrency tests also pass with `-count 5`, and under `-race` with `-cpu 1,2,8 -count 3`.
(Phase 1's `TestClasses` defines a class by name and cannot run twice in one process.)

## Measurements

`bin/jrt test --arch amd64 -run X -bench ... -cpu 1 -benchmem`, AMD EPYC 7763, go1.27.1,
`GOAMD64=v1`:

| operation | ns/op | allocs |
|---|---:|---:|
| `Thread.currentThread()` (the slot) | 3.4 | 0 |
| the current thread's number (phase 1's stopgap: 2,900) | 3.6 | 0 |
| `MonitorEnter` + `MonitorExit`, uncontended (phase 1: 8,900) | 14.4 | 0 |
| `ReentrantLock` lock + unlock, uncontended | 14.5 | 0 |
| `ThreadLocal.get` | 9.4 | 0 |
| `AtomicInteger.incrementAndGet` | 2.4 | 0 |
| `AtomicReference.compareAndSet`, succeeding | 35 | 1 (the 16-byte box) |
| `Unsafe.compareAndSetInt` on a field | 5.4 | 0 |
| `Unsafe.compareAndSetReference` on an `Object[]` slot (striped lock) | 13.9 | 0 |
| new `Thread`, `start`, `join` | 964 | 8 |

The slot is as §13.3 measured (3.7 ns): the linknamed function is not inlined. An uncontended
monitor is 14 ns rather than §8.1's estimate of about 10: two thread-number reads (7 ns) and two
CAS on the header (the exit must CAS: another thread may inflate the word or set the identity
hash meanwhile). Before taking the header by address it was 21 ns (an `Object_I` assertion and
an interface call each way). The tabAt path of `ConcurrentHashMap` costs a striped lock per
access (about 10 ns); a single-word representation of reference array slots would remove it,
if profiles ask.

## Decisions where the spec was silent

- The interrupt status as a channel token, consumed by the waits that throw (above).
- Thread numbers recycled, adopted goroutines' through `runtime.AddCleanup`.
- `MonitorEnter`/`MonitorExit` take the header by address.
- Locks over a mutex and gates rather than `sync.Mutex` alone (which has no owner, no timeout,
  no interruption) or a translated `AbstractQueuedSynchronizer` (JAVA-SURFACE.md decision 4).
- `SoftReference` strong; weak references through the header's address and the type word.
- Unsafe's field offsets as table keys, array offsets as the JVM's numbers.
- Executors' workers made by the factory, as Java's, so that Arbace's factories name them and
  its threads are Java threads.

## Amendments (phase 2a, accepted 2026-10-08)

All accepted 2026-10-08; J2G-SPEC names them T11-T16 (§16), apart from phase 2b's A11-A19.

- **A11** (§9.2, §5.11): j2g calls `jrt.RegisterGoType(C_class, reflect.TypeFor[C]())` in its
  init for every class whose fields reach `Unsafe.objectFieldOffset` (or every class, if
  simpler); field offsets are keys of jrt's field table, array offsets the JVM's numbers (base
  16, reference scale 4). A `Type` field of `ClassInfo` would serve as well, and reflection
  (2b) may want it. *(T11; accepted 2026-10-08, folded into J2G-SPEC §5.11, §9.2.)*
- **A12** (§5.3): `AtomicInteger` and `AtomicLong` embed `Object`, with `Number`'s methods, until
  the translated `Number` joins; then they embed it (`Number` is non-leaf, so they become
  `Number_I` values). *(T12; accepted 2026-10-08, folded into J2G-SPEC §5.3.)*
- **A13** (§8.4, §11): the threads API as implemented: `CurrentThread() *Thread` (the struct;
  `Thread_CurrentThread__Thread()` is Java's, returning `Thread_I`), `RunMain(func()) int` for
  §10.6's program entry, `Go(name, func()) *Thread`, `RunnableOf(func()) Runnable`,
  `WaitNonDaemon()`; the interrupt token; `Thread_defaultHandler`. *(T13; accepted 2026-10-08,
  folded into J2G-SPEC §7.9.6, §8.4, §10.6, §11.)*
- **A14** (§9.4): the host interface as implemented (`Host`, `HostFile`, `HostFileInfo`,
  `OSHost`, `SetHost`, `CurrentHost`, `Stdin`/`Stdout`/`Stderr`); `System.in`/`out`/`err` are
  defined with `PrintStream`/`InputStream` over these streams. *(T14; accepted 2026-10-08, folded
  into J2G-SPEC §9.4, §11.)*
- **A15** (§9.3): the patched runtime files live in `overlay/go/runtime/` (a forms root of
  their own, outside `go/`, whose package files `bin/build-go` would otherwise collect), are
  printed by `bin/jrt overlay`, and are checked against the toolchain by `bin/jrt overlay
  --check`; BUILD.md's overlay section can name them. *(T15; accepted 2026-10-08, folded into
  J2G-SPEC §9.3, §16 Q19.)*
- **A16** (§8.1): `MonitorEnter`/`MonitorExit` require a Java object (the header at offset 0),
  as j2g's output guarantees; the uncontended cost is about 14 ns, not 10. *(T16; accepted
  2026-10-08, folded into J2G-SPEC §8.1 and §3.2 as V13.)*

## Sources (phase 2a)

- TamaGo's go1.27.1 tree (`/root/tamago-go`, https://github.com/usbarmory/tamago-go, `VERSION`
  go1.27.1, 2026-08-28): `src/runtime/proc.go` (SHA-256 `94814182...67ca`, TamaGo's
  `GOOS=tamago` changes over upstream's), `src/runtime/runtime2.go` (`7d66ed91...66da`, as
  upstream's), converted as the overlay's forms; `src/weak`, `src/runtime/mcleanup.go`
  (`AddCleanup`'s rules); the overlay experiment `.tmp/j2g-exp/gls/` (J2G-SPEC §13.3).
- jdk26u (`/root/jdk26u`, `baf63fb`), `src/java.base/share/classes/`:
  `jdk/internal/misc/Unsafe.java` (the members, `ARRAY_*` constants as `long` bases and `int`
  scales), `java/lang/Thread.java` (messages, `toString`, daemon inheritance),
  `java/lang/ThreadLocal.java`, `java/util/concurrent/ThreadLocalRandom.java` (`localInit`,
  `advanceProbe`, `PROBE_INCREMENT`, `SEEDER_INCREMENT`), `java/util/concurrent/FutureTask.java`,
  `java/util/concurrent/ThreadPoolExecutor.java` (rejection's message, a worker ending on an
  exception), `java/util/concurrent/locks/ReentrantLock.java`,
  `ReentrantReadWriteLock.java` (the non-fair reader rule), `AbstractQueuedSynchronizer.java`
  (`await`'s interrupt modes), `java/util/concurrent/CountDownLatch.java`,
  `java/lang/System.java` (`checkKey`'s messages); the translated classes' uses of `Unsafe` in
  `.tmp/jrt/conv` (`ConcurrentHashMap`, `BufferedInputStream`, `BigInteger`, `BigDecimal`,
  `HashMap`, `Random`, `ArraysSupport`, `DecimalDigits`).

# Phase 2C (step 4): the rest of the JDK closure

B1a step 4, phase 2, part C (branch `a2g-2c`, 2026-10-09; parts A, B and D are parallel
branches, J2G-NOTES.md): every stand-in replaced by a translated class, the standard streams,
files, `String.CASE_INSENSITIVE_ORDER`, `String`'s regex methods, BigInteger and BigDecimal
checked, and the `java.util.regex` port run on the oracle's regex corpus.

## The closure, grown (`bin/jrt-convert`)

`bin/jrt-convert` now translates **223 files** (215 of jdk26u, 8 generated), all compiled from
their Java forms to javac's class shapes (630 classes), against the measured closure's 184:

- **31 jdk26u files added** (`jrt.jrt-sources/added-sources`, outside the measured closure,
  each for a reason recorded there):
  - the 26 classes jrt had as stand-ins without sources (all plain Java: the exceptions
    `AbstractMethodError`, `ArrayStoreException`, `CloneNotSupportedException`,
    `IllegalAccessException`, `IllegalMonitorStateException`, `IllegalThreadStateException`,
    `InstantiationException`, `InterruptedException`, `NegativeArraySizeException`,
    `NoClassDefFoundError`, `NoSuchFieldException`, `NoSuchMethodException`,
    `StackOverflowError`, `InvocationTargetException`, `UnsupportedEncodingException`,
    `IllegalCharsetNameException`, `UnsupportedCharsetException`, `CancellationException`,
    `ExecutionException`, `RejectedExecutionException`, `TimeoutException`; the interfaces
    `Cloneable`, `Runnable`, `Serializable`, `java.lang.reflect.Type`, `Supplier`);
  - `PrintStream`, `Closeable`, `Flushable`, `AutoCloseable` (the standard streams);
  - `java.math.SignedMutableBigInteger` (`BigInteger.modInverse`, `modPow` with a negative
    exponent).
- **jrt's own Java, `overlay/jdk/java.base/`** (new; KIND `overlay` in `sources.txt`): classes
  whose jdk26u sources need what is cut (`java.nio`'s encoders, decoders and channels, the VM's
  file natives), written for jrt from their documented APIs (Arbace's own, EPL; LICENSE.md),
  converted and checked like the rest:
  - `java.io.FileDescriptor` (jdk26u's public members and the package-private `set` and
    `close` the streams use), `FileInputStream`, `FileOutputStream` (unbuffered, over jrt's
    file table; the constructors taking a `File` are stubs, `File` being outside the world);
  - `java.io.OutputStreamWriter` and `InputStreamReader`: jrt's three charsets (R18), with the
    JDK's REPLACE behaviour: a malformed or unmappable character as `?` (a surrogate pair as one
    character), a high surrogate kept for the next write and written as `?` at `close`;
    UTF-8's malformed sequences as U+FFFD with the lengths of jdk26u's `sun.nio.cs.UTF_8`'s
    decoder, an incomplete sequence at the end as one U+FFFD; a read blocks only while it has
    decoded nothing; historical encoding names (`UTF8`, `ISO8859_1`, `ASCII`);
  - `jdk.internal.jrt.HostFiles` (the file table: handles 0, 1, 2 the host's standard streams,
    the others `Host.Open`'s files; descriptors registered by identity), `StandardStreams`
    (`System.in`, `out`, `err` as `System.initPhase1` makes them: a `BufferedInputStream`, and
    autoflush `PrintStream`s over a 128-byte `BufferedOutputStream`, in `stdout.encoding` and
    `stderr.encoding`), `CaseInsensitiveComparator` (`String.CASE_INSENSITIVE_ORDER`, comparing
    as `compareToIgnoreCase`; j2g registers it as `java.lang.String$CaseInsensitiveComparator`).
- **Go-build variants of JDK classes, `overlay/jdk/variants/`** (read by j2g with the JDK
  input): `CaseFolding`'s key array, built through a stream (cut), built by a loop.
- jrt's own files are compared with javac in one chunk of `bin/class-forms-check`: they use one
  another's members that jdk26u's classes of the same names lack.

## The 26 stand-ins: decisions

All 26 translated from jdk26u (above): each is plain Java with nothing jrt must do by hand, and
the stand-in shapes were exactly the translated ones, so jrt's hand-written code needed no
change. With them **j2g replaces all 64 of jrt's stand-ins**: in an j2g program no `standin_*`
class remains hand-written. The stand-in files stay for jrt's own build (`bin/jrt build`,
`bin/jrt test` without j2g), which has no translated classes; nothing in them is meant to stay.
None was cut.

## New in jrt

- `files.ae`: `HostFiles`' natives (`open0` with the JVM's reasons in `FileNotFoundException`'s
  message, `No such file or directory`, `Permission denied`, `Is a directory`; `read0`, `write0`,
  `available0` (a file's bytes after its position, 0 for the standard input), `skip0` (a file
  seeks, the standard input reads), `close0`; errors as `IOException`).
- From j2g's support (J2G-NOTES.md, phase 2C), when their classes are translated: `System_in`,
  `System_out`, `System_err` and `System.setIn`/`setOut`/`setErr`; `StderrPrint`
  (`printStackTrace()`, uncaught exceptions) through `System.err`; `String_CASE_INSENSITIVE_ORDER`;
  `String.split` (both), `replaceAll`, `replaceFirst`, `matches` over the translated
  `java.util.regex`.
- `bin/jrt build|test --prog DIR` builds or tests an j2g program root (`bin/j2g --tests --out
  OUT` writes `OUT/prog`): jrt's tests with the stand-ins replaced.
- `TestReflectAgainstJVM`'s expectations are generated twice (`test/jrt/testdata_reflect.ae`):
  `methods` for jrt's own build (the hand-written tables), `methods-j2g` for an j2g program,
  where the translated supertypes' tables add their public methods whose types are in the world
  (the bridges `compareTo(Object)` through `Comparable`, `append(C)Appendable` through
  `Appendable`; not `chars()`/`codePoints()`, whose `IntStream` is cut). The test takes the one
  that applies (an j2g program registers `jdk.internal.jrt.StandardStreams`).

## Tests (phase 2C)

| what | result |
|---|---|
| `bin/jrt test`, jrt alone, amd64 and arm64 | all pass |
| `bin/jrt test --prog` on j2g's JDK slice (all 64 stand-ins replaced), amd64 and arm64 | all pass (phase 1: 53 of 54) |
| fixture `FxStreams` (`bin/j2g-check fixtures`): the writers and readers in the three charsets with malformed and unmappable input, one char at a time and in bulk, `PrintStream`, `PrintWriter`, files (write, append, read, `available`, `skip`, closed streams, the three `FileNotFoundException` messages), `System`'s streams, `CASE_INSENSITIVE_ORDER` (sorting through the translated `TimSort`) | 13 of 13, amd64 and arm64, as the JVM's |

## Not done

- `java.text.Normalizer` (regex `CANON_EQ`) and `CharacterName` (`\N{name}`) need the JDK's
  resource data (ICU's `nfc.nrm` read through `java.nio.ByteBuffer`, `uniName.dat` through
  `java.util.zip`): resources and those classes are a later step (`getResourceAsStream` stays
  undefined). (Done: "The JDK's resource data".)
- `File`, so `new FileInputStream(File)` and `PrintStream(File)` are stubs. (Done: "Files".)

# Phase 2B (step 5): jrt's surface for the REPL

B1a step 5, phase 2, part B (branch `eval-2b`, 2026-10-09; EVAL-NOTES.md, "A split for phase
2"): the members of jrt's hand-written classes that the REPL's interop reaches but the runtime
did not need, and the JDK classes the oracle's forms corpus found missing.

## Math and StrictMath

`arbace.math` did not load: jrt's `Math` lacked the trigonometric, exponential and hyperbolic
functions (145 of the corpus's failing forms). jrt's `Math` and `StrictMath` now define **every
public member of JDK 26's classes** (109 each; `bin/jrt manifest`'s coverage lists none
missing; the member tables follow from the manifest).

- **`fdlibm.ae`** (new) ports the rest of `java.lang.FdLibm` (openjdk/jdk26u at `baf63fb`,
  `src/java.base/share/classes/java/lang/FdLibm.java`; phase 1 had `Log`, `Cbrt`, `Pow`):
  `Sin`, `Cos`, `Tan` with `__kernel_sin`, `__kernel_cos`, `__kernel_tan`, `RemPio2` and
  `KernelRemPio2` (only the precision `RemPio2` uses, `prec` 2), `Asin`, `Acos`, `Atan`,
  `Atan2`, `Hypot`, `Exp`, `Log10`, `Log1p`, `Expm1`, `Sinh`, `Cosh`, `Tanh`,
  `IEEEremainder` with `__ieee754_fmod`. As written, in phase 1's style: every floating-point
  product through `fmul` (no fused multiply-add on arm64), the constants by their bits (Java
  writes them as hexadecimal floats), Java's `>>>` on an `int` as `fdUshr`, `(int)` of a
  double as `D2I`, unsigned comparisons through `uint32`.
- `math.ae`: `Math`'s functions of FdLibm call the port (`Math.sin` is `StrictMath.sin`, as
  in Java's source), `toRadians` and `toDegrees` (one product with the JDK's constants),
  `clamp(double...)`, `divideExact`, `floorDivExact`, `ceilDivExact`, `multiplyFull`,
  `nextAfter(float, double)`, `nextDown(float)`, `powExact`, `unsignedMultiplyExact`,
  `unsignedPowExact` (as jdk26u's `Math.java`, with its exception messages); and all of
  `StrictMath`, delegating as `StrictMath.java` does (`copySign` with a NaN sign as positive;
  `ceil`, `floor` and `rint`, StrictMath's own Java code in the JDK, give the same results as
  `Math`'s, being exact).

**Decision: jrt's `Math` is `StrictMath`** on every architecture, as phase 1 decided for `log`,
`pow` and `cbrt`. HotSpot on amd64 replaces `Math.sin`, `cos`, `tan`, `exp`, `log`, `log10`,
`pow`, `cbrt`, `sinh` and `tanh` by intrinsic stubs (Intel's libm) whose results differ from
`StrictMath`'s in the last bits for some arguments; `asin`, `acos`, `atan`, `atan2`, `log1p`,
`expm1`, `cosh`, `hypot` and `sqrt` are not replaced (identical). Measured on 200,000 random
arguments per function (JDK 26.0.2.1, amd64, `-Xint` the same): differing results for sin 1.8%,
cos 1.9%, tan 2.2%, exp 5.3%, log 1.8%, log10 3.6%, pow 9.7%, cbrt 8.3%, sinh 19%, tanh 18%.
The JVM's own results therefore depend on its platform (HotSpot on arm64 has other
intrinsics), and Java allows it (1 ulp of error, 2.5 for the hyperbolic functions). jrt gives
`StrictMath`'s results, the same on amd64 and arm64. Matching amd64 HotSpot bit for bit would
mean porting its stubs (`macroAssembler_x86_*.cpp`, table-driven), not done.

**Tests** (`test/jrt/testdata_numbers.ae`, `math_test.ae`): each of the 16 functions on about
9,700 arguments (special values, arbitrary bits, and random values in the ranges the
algorithms branch on: `[-2, 2]`, `[-800, 800]`, magnitudes 1e-310 to 1e300, near multiples
of π/2 for `KernelRemPio2`), the two-argument ones on about 10,900 pairs; `StrictMath` must
equal the JVM's bit for bit (it does, for all of them, on amd64 and on arm64 under qemu), and
`Math` must be within one ulp of the JVM's `Math` (two for `sinh`, `cosh`, `tanh`), the
differences counted and logged: sin 145, cos 154, tan 147, exp 314, log10 260, sinh 657 and
tanh 491 cases (at most 2 ulps), the others none. The integer additions (`divideExact` ...
`unsignedPowExact`, `multiplyFull`) and the float ones (`nextDown`, `nextAfter(float,
double)`, `StrictMath.copySign`) join `TestInts` and `TestFloats`. TestDoubles: 572,188
cases. `bin/jrt test`: passes on amd64 and arm64.

**The oracle**: `forms/harvest/math` 149 of 149 (was 4); the forms corpus 9,509 of 9,652 (was
9,364; amd64).

## Dates: Calendar, Timestamp, Instant

B1a step 5, phase 2, part B (branch `eval-2b-time`, 2026-10-09): the 37 forms of the oracle's
`forms/inst.ae` that need `java.util.Calendar`, `java.sql.Timestamp` or `java.time.Instant`
(EVAL-NOTES.md, "Failure causes"). Decision 7 stands: `#inst` reads and prints over jrt's small
hand-written `Date`; the other classes join the world around it.

**Per class, and why:**

| class | how | why |
|---|---|---|
| `java.time.Instant` | translated from jdk26u (`added-sources`), with `DateTimeException`; a Go-build variant (`overlay/jdk/variants/Instant.ae`) for `toString` and `now()` | plain Java over two fields; what it needs of the rest of `java.time` (`DateTimeFormatter` for `toString` and `parse`, `Clock` for `now`, `ChronoField`/`ChronoUnit` for the temporal accessors) stays outside the world as operation-level stubs. `toString` calls jrt's own `jdk.internal.jrt.TimeText.instant`, `ISO_INSTANT`'s text (10,000-year periods, signed years beyond 9999, the fraction in groups of three); `now()` is `ofEpochMilli(currentTimeMillis)` (millisecond precision) |
| `java.util.Date` | hand-written (decision 7), now **non-leaf** (`Date_I`, `Impl_` methods, `Ctor_...`; manifest) | `Timestamp` extends it. Its implementations call `getTime()` virtually where the JDK's do (`equals`, `hashCode`, `compareTo`, `before`, `after`); `clone` copies the whole object (a subclass's `CloneShallow`). `toInstant` and `from(Instant)` name the translated `Instant`, which jrt's own build cannot: j2g writes their table entries (`arbace/j2g/out.ae`, `support-table-forms`, as for `String.format`), so reflection (the REPL) finds them; translated code calling them would be a missing operation (none does) |
| `java.sql.Timestamp` | translated from jdk26u (`src/java.sql/share/classes/java/sql/Timestamp.java`), with `java.sql.Date` (its `toString` uses `Date.formatDecimalInt`) | plain Java over `Date`'s deprecated fields. Both are another module's files: `bin/jrt-convert` copies them into the java.base tree (KIND `share:java.sql` in `sources.txt`, `added-module-sources` in `test/jrt/jrt_sources.ae`), and javac's `--patch-module java.base` takes them. `java.sql.Date`'s Go name would collide with jrt's `Date`: j2g's rename table names it `Sql_Date` |
| `java.util.Calendar`, `GregorianCalendar`, `TimeZone`, `sun.util.calendar.ZoneInfo` | jrt's own Java (`overlay/jdk/java.base/`), behaving as the JDK's | jdk26u's `Calendar`, `GregorianCalendar`, `TimeZone` and `SimpleTimeZone` are 9,600 lines and need `sun.util.calendar` (12 files, 4,700 lines), the time zone database (`ZoneInfoFile` reads `tzdb.dat`) and the locale providers (`CalendarDataUtility` for the first day of the week): too much for fixed-offset zones. jrt's are 2,300 lines |

**jrt's calendar** (`Calendar.java`, `GregorianCalendar.java`, `TimeZone.java`, `ZoneInfo.java`):

- Zones are fixed offsets without daylight saving time. `TimeZone.getTimeZone` knows the
  zero-offset IDs (`GMT`, `UTC`, `UCT`, `Universal`, `Zulu`, `Greenwich`, `GMT0` and their `Etc/`
  forms), `Etc/GMT+h` and `Etc/GMT-h` (POSIX signs), and the custom IDs, normalized as the JDK
  does (`GMT+5` is `GMT+05:00`, `GMT+0` is `GMT+00:00`); any other ID is GMT, as the JDK falls
  back for an unknown one. A deviation: region IDs (`Europe/Paris`) are GMT too. The default
  zone is GMT, as jrt's `Date`. Display names are the root locale's English (`GMT`, `UTC`,
  `Greenwich Mean Time`, `Coordinated Universal Time`, a custom ID itself, else `GMT+hh:mm`).
- The calendar is the JDK's: Julian before the cutover (default 1582-10-15, settable with
  `setGregorianChange`), the fields computed in the zone, the time computed lazily from the
  fields as the JDK resolves them (`selectFields`: day of month, week of month, day of week in
  month, day of year, week of year with day of week; hour of day or hour and AM/PM), leniently or
  not (the JDK's `IllegalArgumentException` messages), `add`, `roll`, `getActualMaximum`,
  `getWeekYear`, the week numbering around the cutover and the JDK's quirks with it (a BC year's
  week maxima are those of the AD year of the same number). `setTimeZone` before the time is
  computed reinterprets the fields in the new zone, which `arbace.instant`'s
  `construct-calendar` relies on.
- The week parameters are en_US's (Sunday, 1) for every locale, display names English. Not
  there: `setWeekDate`, `getWeeksInWeekYear`, `toZonedDateTime`, serialization.
  (Since n-java-dates, 2026-11-18: `setWeekDate` and `getWeeksInWeekYear` are; `toZonedDateTime` was
  already; the fields' states after `computeTime` are jdk26u's (the fields it did not use unset, the
  zone offsets the caller set kept), `add` of a day field and `roll` of an hour follow a zone's
  offset changes as jdk26u's, and Go's `Date.UTC` wraps its year as Java's int and compares the
  cutover's sides as day counts; doc/classes/JAVA-DEFERRED-TRIAGE.md, "As built: n-java-dates".)
  (Since n-java-calb, 2026-11-18: `Calendar.Builder` is jdk26u's, building the types "gregory" and
  "iso8601" from an empty `GregorianCalendar`; any other type, Buddhist and Japanese among them,
  throws the JDK's IllegalArgumentException for an unknown type; doc/classes/JAVA-DEFERRED-TRIAGE.md,
  "As built: n-java-calb".)
- `String.format`'s `%t` conversions now work over a `Calendar`, a `Date` or a `long` (the
  translated `Formatter`'s `printDateTime` reaches `Calendar.getInstance`, `get`,
  `getTimeZone`), except those that need `DateFormatSymbols` (month and day names, AM/PM:
  `%tB`, `%tA`, `%tp`, `%tc` ...), which is outside the world.

**The `arbace.instant` variant** (`arbace/lang/go/ns/instant.ae`): `read-instant-calendar`,
`read-instant-timestamp`, `construct-calendar` and `construct-timestamp`, and the `Calendar`
printer are `arbace/instant.ae`'s again (the printer through `String.format`'s `%t`); the
`Timestamp` printer writes the date with the variant's `Date` arithmetic and the nanoseconds
(`arbace/instant.ae` uses `SimpleDateFormat` in a proxy'd `ThreadLocal`). `read-instant-date`
and the `Date` printer are unchanged. `arbace/j2g/embed.ae` no longer cuts `java.sql.Timestamp`
always: it is in the world, and core's `when-class` guard finds it.

**Checks:**

- A differential harness on the JVM (scratch, `.tmp/caltest`): jrt's four Java classes compiled
  with `--patch-module java.base` replace the JDK's in a JVM and run the same programs as the
  JDK's: 31,000 lines (zone IDs, the 17 fields of 12,000 times in four zones around the cutover
  and in BC years, times from fields, lenient overflow, `add` and `roll` of every field with
  random amounts, the actual maxima, week-based field resolution with random week parameters,
  `getWeekYear`, `%t` output, `ISO_INSTANT` against `Instant.toString`) are equal.
- j2g's fixture `test/j2g/fixtures/FxDates.ae` (`bin/j2g-check fixtures`): the same ground in
  the Go program, against the JVM's recording: 8 of 8 on amd64 and arm64.
- `bin/jrt test` (amd64, arm64): a `Date` subclass in Go (`shims_test`: virtual `getTime`,
  clone of the whole object).
- The oracle's `forms/inst.ae`: 190 of 231 before, **227 of 231** after, on amd64 and arm64
  (`qemu-aarch64`); the four left are not dates (two helpful `NullPointerException` messages,
  a `ClassCastException` message, `UUID/nameUUIDFromBytes`). The whole forms corpus on amd64:
  9,364 to 9,401 of 9,652, no regression.

**Sources.** Translated: openjdk/jdk26u at `baf63fb`,
`src/java.base/share/classes/java/time/Instant.java`, `java/time/DateTimeException.java`,
`src/java.sql/share/classes/java/sql/Timestamp.java`, `java/sql/Date.java`. Studied and partly
transcribed into jrt's own Java (each file's header names the parts; LICENSE.md: GPL version 2
with the Classpath Exception): `java/util/Calendar.java` (`selectFields`, the stamps),
`java/util/GregorianCalendar.java` (`computeTime`, `getFixedDate`, `add`, `roll`,
`getWeekYear`, `getActualMaximum`, the week numbering in `computeFields`, the field tables),
`java/util/TimeZone.java` (`parseCustomTimeZone`), `sun/util/calendar/ZoneInfoFile.java`
(`toCustomID`), `java/time/format/DateTimeFormatter.java` (`InstantPrinterParser`) and
`java/time/LocalDate.java` (`toString`'s year).

**Proposed amendments** (numbered W for the merge): merged into EVAL-NOTES.md's phase 2B list
as B1, B2, B3 and B7, all accepted 2026-10-09 and folded, renamed S1, S2, S3 and S7 (J2G-SPEC
§16; these W numbers are not J2G-SPEC's W1-W6):

- **W1 (J2G-SPEC §4.4, Collisions) A rename table entry**: `java/sql/Date` is `Sql_Date` (jrt's
  `java.util.Date` is `Date`). *Folded into J2G-SPEC §4.4 as S1.*
- **W2 (JRT-SOURCES.md, the tool) Other modules' files**: `added-module-sources` lists files of
  other modules (`src/MODULE/share/classes/...`) compiled into the java.base tree; `sources.txt`
  gives them KIND `share:MODULE`. *Folded into JRT-SOURCES.md as S2.*
- **W3 (J2G-SPEC §5.3; the manifest) `java.util.Date` is a non-leaf hand-written class.**
  *Folded into J2G-SPEC §5.3 as S3.*
- **W4 (LICENSE.md) Code transcribed from jdk26u in jrt's own Java**: `Calendar.java`,
  `GregorianCalendar.java`, `TimeZone.java` and `TimeText.java` under `overlay/jdk/` hold parts
  of jdk26u's code under the GPL version 2 with the Classpath Exception (LICENSE.md now says so
  and holds the text); the alternative, the user's call, is to rewrite those parts from the
  documented behaviour alone, as the overlay's other files are. *Decided: kept (S7), as
  LICENSE.md records it.*

## The rest of part B: the JDK surface the REPL and Clojure's suite reach

The other causes of EVAL-NOTES.md's "Failure causes" that are jrt's, and the blockers of
Clojure's test suite on the Go build (EVAL-NOTES.md, "Phase 2C") that are jrt's surface. Per
item, what was done; the oracle and suite results are in EVAL-NOTES.md, "Phase 2B".

### The closure, grown again (`test/jrt/jrt_sources.ae`, `added-sources`)

`bin/jrt-convert` now translates 340 files (was 223), all converted and compiled to javac's
shapes but four of known kinds (below):

| files | for |
|---|---|
| `java/util/SequencedCollection`, `SequencedSet`, `SequencedMap`, `ReverseOrderDequeView`, `ReverseOrderSortedSetView`, `ReverseOrderSortedMapView`, `jdk/internal/util/NullableKeyValueHolder` | JDK 21's sequenced collections: the closure's `List`, `Deque`, `SortedSet`, `LinkedHashSet` and `LinkedHashMap` implement them; `LinkedHashMap`'s views are `SequencedSet`s (`(seq (LinkedHashMap.))` threw) |
| `java/lang/constant/Constable`, `ConstantDesc` | `supers`/`bases`/`ancestors` of `Long`, `String` (the wrappers and `String` implement them; their methods name `MethodHandles.Lookup`, outside the world: `resolveConstantDesc` does not exist in Go) |
| `java/util/stream/*` (39 files), `java/util/function/*` (43), `Optional`, `OptionalInt`, `OptionalLong`, `OptionalDouble`, the three `*SummaryStatistics`, `StringJoiner`, `Spliterator`, `PrimitiveIterator`, `EnumSet`, `RegularEnumSet`, `JumboEnumSet`, `EnumMap`, `java/util/Tripwire`, `java/util/random/RandomGenerator`, `java/util/concurrent/CountedCompleter`, `ConcurrentMap` | streams: `String.lines`, `chars`, `codePoints`, `Collectors`, core's `stream-reduce!` and the like, `.stream`/`.parallelStream` of Clojure's collections; the functional interfaces (`IntSupplier`: the `atoms` tests); `EnumSet`/`EnumMap` (`Collectors`' characteristics, `StreamOpFlag`); `RandomGenerator` (`Collections.shuffle`) |
| `java/net/URI`, `URISyntaxException` | `uri?` (the `predicates` tests) |
| `java/util/concurrent/CyclicBarrier`, `BrokenBarrierException` | the `delays` tests (over jrt's `ReentrantLock`) |

Decision (streams): **translated whole** rather than left cut (D6's default) or rewritten:
java.util.stream is plain Java (28,700 lines), and with it come the REPL's interop over
streams and four of the suite's namespaces. The cost: the executable grows from 38 to 58 MB
(streams and the functional interfaces are most of it; the rest of the step is small), `bin/j2g
--program` from about 45 to 55 s, the Go build by about a minute. Parallel streams run on jrt's
fork-join pool (below). Left out by variants: `Stream.gather`'s evaluation (`GathererOp.evaluate`:
local classes nested in local classes over captured variables, which j2g does not translate
yet) and `Gatherers.mapConcurrent` (a local subclass of jrt's hand-written, leaf `FutureTask`);
both throw `UnsupportedOperationException`.

**Go-build variants** (`overlay/jdk/variants/`, new): `Random` (its static initializer took the
offset of its private field `seed` through `getDeclaredField`, which jrt's tables of public
members cannot answer, then `Unsafe.objectFieldOffset(Field)`; the variant asks
`objectFieldOffset(Class, String)`: this blocked `clojure.data.generators`, so six of the
suite's namespaces); `URI` (its static initializer's `SharedSecrets.setJavaNetUriAccess`, cut);
`ReferencePipeline.toList` and `Collectors.toUnmodifiableList` (`SharedSecrets`'
`JavaUtilCollectionAccess`, which `ImmutableCollections` would register: an unmodifiable list
over the array, `List.copyOf`); `GathererOp`, `Gatherers` (above); `UUID.nameUUIDFromBytes`
(MD5 from the host: Go's `crypto/md5`, a native `UUID.md5`; that variant is gone with "Security",
SC4: jdk26u's `MessageDigest`).

**`bin/jrt-convert`**: `REPR_JAVA_PATCH_ALL` (repr/java's `jdk` conversion, `arbace/repr/java.ae`): each
chunk of packages sees the other chunks' sources on its patch path, its own first. jrt's own
Java in `jdk.internal.jrt` is used across packages (`java.io`), and with more files the chunks
split them apart (javac: "package jdk.internal.jrt does not exist"). Opt-in, so
`bin/repr-java check --jdk` is unchanged. And `known-differences`: files whose shapes differ from
javac's in known ways count as converted (the exit status): a lambda constructing a local
class passes the class's captured variables in capture order, javac in reverse
(`Collectors`, `Gatherers`, `MatchOps`: the synthetic lambda method's parameter order), and an
`InnerClasses` entry javac's stack map frames name (`Nodes`; CONVERTER-NOTES.md's kind).

### jrt (hand-written)

- **Charsets** (`charset.ae`, `codec.ae`): `UTF-16`, `UTF-16BE`, `UTF-16LE` (classes
  `sun.nio.cs.UTF_16`, `UTF_16BE`, `UTF_16LE`, extending `Unicode`; JDK 26's names and aliases),
  `StandardCharsets.UTF_16*`; coding as jdk26u's `sun.nio.cs.UnicodeDecoder`/`UnicodeEncoder`
  with `String`'s REPLACE (a byte-order mark read by `UTF-16` at the start, big-endian
  without one; written by `UTF-16`'s encoder before a non-empty string; an unpaired surrogate
  as U+FFFD, both ways; the bytes left at the end one U+FFFD). Tested against the JVM
  (`charsets.txt`: the encode and decode cases of the three new charsets, 15 more byte
  sequences). The overlay's `InputStreamReader` and `OutputStreamWriter` still code UTF-8,
  ISO-8859-1 and US-ASCII only and now refuse the others (`UnsupportedOperationException`)
  instead of decoding them as UTF-8. (V9: jrt has six charsets; amendment B6 of EVAL-NOTES.md,
  accepted and folded into J2G-SPEC §12 and V9 as S6.)
- **`ForkJoinTask`, `ForkJoinPool`** (`forkjoin.ae`, rewritten; both now in the manifest, so
  in the REPL's tables): a pool of parallelism P runs a task given from outside (`invoke`,
  `execute`, `submit`) in a worker thread of its own, and a task forked in a worker in a new
  worker thread (a jrt thread: a goroutine with its `Thread`, which knows its pool:
  `inForkJoinPool`, `getPool`) while fewer than P − 1 forked tasks run, else in the forking
  thread at once. A task runs once: whoever claims it first (`fork`'s worker, `join`,
  `invoke`) runs it, the others wait on a channel closed at completion; a task whose `exec`
  returns false (a `CountedCompleter`) is done when completed explicitly (`quietlyComplete`,
  `trySetThrown`). `adapt` (Callable, Runnable, Runnable and result; the adapters' class names
  are the JDK's), `invokeAll(t1, t2)`, `cancel`, `complete`, `completeExceptionally`, `get`'s
  `ExecutionException`; `commonPool` (processors − 1). Not the JDK's work-stealing: no
  `ForkJoinWorkerThread`, no `managedBlock`, `getException` gives the exception itself (the
  JDK may rewrap it for the joining thread). Reducers' `fold` and parallel streams run
  in parallel (`TestForkJoin`: a fold-shaped sum in a pool of 4 used 2 to 4 workers at once, never
  more; `bin/jrt test --race` clean). (EVAL-NOTES.md's B5: J2G-SPEC §8.4, S5.)
- **`String`**: `indent`, `stripIndent`, `translateEscapes` (jdk26u's algorithms over lines
  split as `lines()` splits them; tested against the JVM on 17 multi-line strings),
  `contentEquals(StringBuffer)`, `String(byte[], int)`, and the interfaces `Constable`,
  `ConstantDesc` (stand-ins, markers only, in jrt's own build). j2g writes the members that
  name translated classes (`out.ae`, `support-forms`, as for `format`): `join(CharSequence,
  Iterable)`, `formatted`, `lines` (over an `ArrayList`'s stream: sequential, not jdk26u's lazy
  spliterator), `describeConstable`, and, for every hand-written leaf class implementing a
  translated interface, forwarders to the default methods it does not define (`chars`,
  `codePoints` of `CharSequence` on `String`, `StringBuilder`, `StringBuffer`). (J2G-SPEC §11,
  §5.4, §9.1: S3, S4.)
- **`StringBuilder`, `StringBuffer`**: `insert(int, double|float)`, `insert(int, CharSequence,
  int, int)`, `insert(int, char[], int, int)` (with the JDK's checks); both now have all of
  their JDK 26 public members.
- **`Thread`**: `MIN_PRIORITY`, `NORM_PRIORITY`, `MAX_PRIORITY`, `dumpStack`,
  `startVirtualThread`. Left: `getState` (`Thread.State` is outside the world),
  `getThreadGroup`, `enumerate`, `activeCount`, `getAllStackTraces`, `sleep`/`join` of a
  `Duration`, `ofPlatform`.
- **Atomics**: the other memory orders (`getOpaque`, `setOpaque`, `getPlain`, `setPlain`,
  `setRelease`, `weakCompareAndSet*`, `compareAndExchange*`; Go's atomics are sequentially
  consistent, so all are the same operations). `AtomicInteger` and `AtomicLong` now embed
  `Number` (amendment T12: `(pos? (AtomicInteger. 1))` casts to `Number`; J2G-SPEC §5.3,
  S3). Left: the functional ones (`updateAndGet`, `accumulateAndGet` ...).
- **`Class`**: `asSubclass`, `componentType`, `arrayType`, `descriptorString`,
  `forPrimitiveName`, `getNestHost`, `newInstance` (the deprecated one), `isAnonymousClass`,
  `isLocalClass`, `isHidden`, `isSealed` (false then; the sealed classes' own since JBS54, a
  class file's since bcc93652e8), `getEnclosingMethod`,
  `getEnclosingConstructor` (null).
- **j2g-written table entries** (`support-table-forms`): `Throwable.printStackTrace(PrintStream)`
  and `(PrintWriter)` (the trace's text printed), `System.getenv()` (the host's environment,
  unmodifiable).
- `JavaLangAccess.getEnumConstantsShared` and `join` (`access.ae`; `EnumSet`, `StringJoiner`),
  `Unsafe.weakCompareAndSetInt`.
- `ClassLoader.getResourceAsStream` (j2g's entry) finds a resource in the directories of
  `ARBACE_PATH` after the embedded ones (`host.ae`, `ResourceOrPath`), as `RT.load` does:
  `repl/source-fn` of a namespace loaded from there.

**Coverage of the hand-written classes' public members** (the JDK's, by reflection, against the
manifest; `.tmp/missing.clj`-style count): `Math`, `StrictMath` 109 of 109, `StringBuilder` 42
of 42, `StringBuffer` 57 of 57; `String` 84 of 104 in the manifest, and of the other 20 the
REPL's tables have 14 through j2g's entries (`format`, `formatted`, `join(..., Iterable)`,
`lines`, `describeConstable`, the regex methods, `CASE_INSENSITIVE_ORDER`) or the interface's
(`chars`, `codePoints`); missing: `compareToFoldCase`, `equalsFoldCase`,
`splitWithDelimiters`, `transform`, `resolveConstantDesc`, `UNICODE_CASEFOLD_ORDER`. `Thread`
40 of 56 (left: above); `Class` 56 of 81 (left: annotations, modules, packages, nest members,
record components, type parameters, signers, `getResource*`, `toGenericString`).

### j2g and the Java forms compiler (found on the way)

- **Bridges with a source supertype** (`arbace/classes/analyze.ae`, `erased-params`): a
  supertype method's class type variables are substituted by the subclass's view, so they are
  bounded as the subclass bounds them. With `Map` from source (j2g's world), `Map.put(K, V)`'s
  own scope bounded `K` by `Object` over `EnumMap`'s `K extends Enum<K>`, and `EnumMap` got no
  bridge `put(Object, Object)`: `Map.put` on an `EnumMap` ran `AbstractMap.put` (it throws).
  The Java forms check compiles against the JDK's classes by reflection, which carry no such
  scope, so the bug did not show there. `bin/gate` passes (the stages are unchanged).
  (classes/SPEC.md §6, COMPILER-NOTES.md amendment 15; S8.)
- **A bridge narrowing a generic return** casts (`decls.ae`, `derived-body`):
  `Spliterators$EmptySpliterator$OfDouble.trySplit()` returns the `Spliterator` of its
  superclass's erased `T_SPLITR` as a `Spliterator.OfDouble`.
- `java.util.stream.Tripwire` is `Stream_Tripwire` in Go (the rename table; `java.util.Tripwire`
  has the plain name).
- `J2g_CastArray` throws `ClassCastException` with HotSpot's message (`jrt.ClassCast`), not
  `Class.cast`'s (`(longs (int-array [1]))`); since JFS65 (b) (2026-10-24) jrt's array casts
  (`LongArray_Cast`, `RefArray_Cast`, J2G-SPEC §5.9) keep that message.

# Semaphore (step 5 follow-up)

Branch `smalls` (2026-10-09): `java.util.concurrent.Semaphore`, which Clojure's pprint tests
need (`test_pretty.clj`'s `future-unfilled` blocks in `(.acquire (Semaphore. 0))`); without it
the suite's `pprint` namespace did not load. Phase 2B had tried translating
`AbstractQueuedSynchronizer` (EVAL-NOTES.md, "Phase 2B").

**Why j2g left `AbstractQueuedSynchronizer$ConditionObject` untranslated.** jrt's
`ReentrantLock_ConditionObject` (`locks.ae`) registers the JDK's name for a `ReentrantLock`'s
conditions, `java.util.concurrent.locks.AbstractQueuedSynchronizer$ConditionObject`, so that
`(class (.newCondition (ReentrantLock.)))` answers what the JVM answers. j2g's world therefore
counted that class as jrt's (its scan of jrt's `ClassInfo` names) and did not translate it, but
named its Go type by the name derived from the Java name, `AbstractQueuedSynchronizer_ConditionObject`,
which nothing defines: AQS's public members that take a `ConditionObject` (`owns`, `hasWaiters`,
`getWaitQueueLength`, `getWaitingThreads`, stubs since unreached) did not compile. Neither the
closure nor the inner-class handling was at fault. The general fix is j2g's
(`arbace.j2g.model/go-name`): a class jrt provides and j2g does not translate is named by the
Go name jrt gives it (its class variable's name less `_class`). Eight other jrt classes
register a JDK name under another Go name (`ThreadPoolExecutor` as `threadPool`,
`AbstractStringBuilder` as `sbuf` ...); no translated code names them yet, so the output is
otherwise unchanged (but for gensym counters). EVAL-NOTES.md's amendment Y1.

**Decision: a hand-written `Semaphore`, not `AbstractQueuedSynchronizer` translated.** Measured
with the fix, AQS, `AbstractOwnableSynchronizer` and `Semaphore` translated: the closure grows
by 3 files, the program builds (58.59 MB), and `Semaphore` then fails at run time on jrt's
missing `Unsafe.putIntOpaque`, `getAndBitwiseAndInt`, `weakCompareAndSetReference` (and
`Unsafe.park`); `ConditionNode` is unavailable (`ForkJoinPool.ManagedBlocker`, not in jrt's
pool); and j2g reports `AbstractQueuedSynchronizer$Node.waiter` as a two-word race field: AQS
reads a node's `waiter` (a `Thread`, an interface value in Go) in `signalNext` while its owner
clears it, a benign race in Java and a torn interface read in Go (J2G-SPEC §8.3). The AQS
condition methods would also take jrt's `ReentrantLock` condition, a different class under the
same name. jrt's locks are hand-written for these reasons (JAVA-SURFACE.md decision 4, phase
2a's "Decisions"), and `Semaphore` joins them, as `CountDownLatch` did:

- `executor.ae`: `Semaphore` (leaf; `Serializable`) as the locks are: the permits (an `int`,
  possibly negative, as Java's) under a `sync.Mutex`; a thread that must wait takes the gate,
  which every release opens, and tries again; `waiting` counts the waiters. `acquire(int)`,
  `acquireUninterruptibly` (an interrupt leaves the status set), `tryAcquire` (now, or timed and
  interruptible; a timeout of zero or less tries once, after the interrupt check, as
  `tryAcquireSharedNanos`), `release(int)` (Java's `Error("Maximum permit count exceeded")` on
  overflow), `availablePermits`, `drainPermits` (also of negative permits, as Java's),
  `isFair`, `hasQueuedThreads`, `getQueueLength`, `toString` (`...[Permits = n]`); a negative
  count throws `IllegalArgumentException`. Fairness is not kept (a fair semaphore behaves as a
  non-fair one), as for `ReentrantLock`. In the manifest (`test/jrt/manifest.ae`; `bin/jrt
  manifest` counts 18 of 21 JDK members): every public member; not the protected
  `reducePermits` and `getQueuedThreads`.
- Tests (`concurrent_test.ae`, `TestSemaphore`): the counts and messages, a negative start,
  mutual exclusion of 8 threads over one permit (a plain counter, clean under `--race`), an
  interrupted `acquire`, an `acquireUninterruptibly` that keeps the interrupt. `bin/jrt test`
  passes on amd64 (and `--race`) and arm64.
- Speed (`BenchmarkSemaphore`, amd64): 21 ns per uncontended acquire and release, against 17 ns
  for `ReentrantLock`'s lock and unlock. The translated AQS would be a CAS on the state
  uncontended, about the same; it was not measured further, as it does not run without the
  `Unsafe` additions above.
- Cost: the executable grows by about 30 KB (58.41 MB with `Semaphore` alone).

With it and Dyn's hand-written interfaces (EVAL-NOTES.md, "Phase 2B follow-up"), the suite's
`pprint` namespace loads and passes 470 of its 474 assertions.

# Sockets (go-net)

Branch `go-net` (2026-10-09; the user's decision of that day, reversing D6's cut of sockets,
JAVA-SURFACE.md decision 6 for `arbace.core.server`): `java.net`'s `ServerSocket`, `Socket`,
`InetAddress`, `InetSocketAddress` and what they need in the Go build, over Go's `net` package
as a host interface; then `arbace.core.server` (the socket REPL, `prepl`, `io-prepl`,
`remote-prepl`, `start-server`, `stop-server`) and the start of servers from the
`arbace.server.*` system properties, as on the JVM.

## Translated, hand-written, and why

**Decision: jdk26u's plain Java translated, the platform `SocketImpl` written for jrt, the OS in
Go behind a host interface.** `ServerSocket`, `Socket`, `SocketImpl`, `InetAddress`,
`Inet4Address`, `Inet6Address`, `InetSocketAddress`, the socket options and the exceptions are
plain Java over two seams: `SocketImpl.createPlatformSocketImpl` (jdk26u: `sun.nio.ch.NioSocketImpl`,
which needs `java.nio`'s channels, the poller and the VM's natives) and the name service
(`Inet6AddressImpl`'s JNI natives over `getaddrinfo`). Translating the plain Java keeps the
JVM's behaviour where it is decided (the state checks and messages of `Socket` and
`ServerSocket`, literal parsing in `IPAddressUtil`, `InetAddress`'s printing, equality, the
resolver's ordering policy and its cache), and the seams are small. Hand-writing `Socket` and
`InetAddress` (the alternative) would have meant re-deciding all of that; translating
`NioSocketImpl` would have brought `java.nio` in. The added files: JRT-SOURCES.md, "The closure
as grown".

- **`jdk.internal.jrt.HostSocketImpl`** (overlay/jdk, jrt's Java): the platform `SocketImpl`
  (`PlatformSocketImpl`), after `NioSocketImpl`: its states (`Socket not created`, `Not
  connected`, `Socket closed`, `Already bound` ...), the legacy read behaviour (-1 after the
  end, `Connection reset` remembered), the read lock and write lock, the `SO_TIMEOUT` of reads
  and accepts (`Read timed out`, `Accept timed out`, `Connect timed out`), the streams, the
  options by `SocketOptions` number and by `StandardSocketOptions`, `shutdownInput` and
  `shutdownOutput`. Differences: a server socket listens when it is bound (the host has no
  unbound sockets; `ServerSocket.bind` always binds then listens, so this is not observable but
  in the backlog, which is the host's); a client socket's `bind` is recorded and used by the
  connect (its local port is the requested one until then); options set before the host's
  socket exists are kept and applied when it does; urgent data is not supported
  (`supportsUrgentData` false). It transcribes `NioSocketImpl`'s code where it keeps it
  (LICENSE.md).
- **`jdk.internal.jrt.HostNet`** (overlay/jdk): the natives, static and over primitives, arrays
  and `String` only (J2G-SPEC §9.1), on a table of handles as `HostFiles`' (phase 2C): listen,
  accept, connect, read, write, available, close, shutdown, the local and remote addresses and
  ports, options; the name service (lookup, reverse lookup, the host's name, whether it has
  IPv4 or IPv6). A native reports an error as a negative kind with the text, and
  `HostNet.exception` makes the JVM's exception of it: `BindException`, `ConnectException`,
  `NoRouteToHostException`, `SocketTimeoutException`, `UnknownHostException`, `Socket closed`,
  `Connection reset`, else `SocketException`.
- **`go/arbace/jrt/net.ae`**: the natives and **`NetHost`**, the network as a host gives it: an
  interface of its own, beside `Host` (`host.ae` is unchanged), that a `Host` may implement
  (jrt asks `CurrentHost()` at each use); a host without it has no network and every native
  fails (`Network not available`), which is what B1b's box has until its monitor gives one.
  `OSHost` implements it over Go's `net` (the pure Go resolver: `/etc/hosts`, then DNS) and
  `syscall` for the options (`getsockopt`/`setsockopt` on the descriptor, `TIOCINQ` for
  `available`). Go's defaults that differ from the JVM's are undone: no TCP keep-alive on
  dialed and accepted connections, no `TCP_NODELAY`. A blocked accept or read ends when another
  thread closes the socket (Go's `net.ErrClosed`), with the JVM's `Socket closed`.
- **The JVM's texts.** An `errno`'s text is the C library's `strerror`, and this machine's JVM
  is built on musl: `Address in use`, `Connection refused`, `Connection reset by peer`,
  `Broken pipe`, `Host is unreachable` ... (net.ae's table; glibc's JVMs say `Address already in
  use`). An unknown host is `host: Name does not resolve` (musl's `gai_strerror`).

**Variants** (`overlay/jdk/variants/`):

| class | what |
|---|---|
| `SocketImpl` | `createPlatformSocketImpl` makes a `HostSocketImpl` |
| `Socket` | the state bits and the streams' installation through `Unsafe` (a compare-and-set loop for `getAndBitwiseOr`, `compareAndSetReference`) instead of `VarHandle`s; the streams record no JFR events; until F12 (doc/classes/JAVA-DEFERRED-TRIAGE.md, "As built: F12 (write-ahead)") a client's impl was the platform's itself, since F12 jdk26u's `SocksSocketImpl` over it again, which asks the proxy selector |
| `ServerSocket` | (until F12) `implAccept(Socket)` without the `DelegatingSocketImpl` step; since F12 jdk26u's, the SOCKS and HTTP-tunnel impls in the world |
| `InetAddress` | the static initializers without the native library, `SharedSecrets` and the native `init`; IPv4 and IPv6 availability from the host; the built-in resolver only (no `ServiceLoader`); the cache a map of `CachedLookup`s expiring as the JVM's default policy without a security manager (30 s, failures 10 s), checked when used (the JVM's `ConcurrentSkipListSet` of expiries is outside the world), without the one-lookup-per-host lock; `PlatformResolver` without `Blocker` |
| `Inet4Address`, `Inet6Address` | no native `init`; `Inet6Address(String, byte[])` without `NetworkInterface` (outside the world: null in the JDK there); `Inet6AddressHolder.getHostAddress` without the scope's interface (a dropped field) |
| `Inet4AddressImpl`, `Inet6AddressImpl` | the natives over `HostNet`; `isReachable` throws `UnsupportedOperationException`; the loopback address without asking `NetworkInterface` whether it is bound |
| `jdk.internal.util.Exceptions` | `jdk.includeInExceptions` from the system property, defaulting to JDK 26's `java.security` value `hostInfoExclSocket` (security properties are not in the Go build); merged with go-file's variant of the same class, which took the default alone |
| `IPAddressUtil` | `parseBsdLiteralV4` walks the text by an index instead of a `java.nio.CharBuffer` (outside the world): IPv4 literal checks, `ofPosixLiteral` |
| `URLStreamHandler` (go-file's `URL.ae`) | its `hashCode` and `hostsEqual` variants, which compared host names while `InetAddress` was outside the world, are removed: the JDK's code, resolving the host, as on the JVM |

`java.net.Proxy` stays outside the world, a cut class named `Net_Proxy` in Go (j2g's rename
table: jrt's `java.lang.reflect.Proxy` is `Proxy`). `NetworkInterface`, `URL`, `Proxy`, the
SOCKS and HTTP impls, the resolver providers and `isReachable` stay out.

## `System.getProperties()` and `JAVA_TOOL_OPTIONS`

- **`System.getProperties()`**: a `Properties` holding a copy of the properties (jrt keeps them in
  its own table, where `setProperty` writes; a change to the copy does not reach
  `System.getProperty`). j2g writes it (`J2g_SystemGetProperties`, out.ae) and its member
  table entry when `Properties` is translated; `Properties` came with `Hashtable` and
  `Dictionary` (its superclasses, added).
- **The servers' start.** The JVM's `RT.doInit` requires `arbace.core.server` and calls
  `start-servers` with `System.getProperties()`; so does the Go build's
  (`arbace/lang/go/RT.ae`), through the reflection tables for `getProperties`. With step 6's
  image of prepared namespaces the load costs about 20 ms (0.36 s against 0.38 s for `-e` with
  and without a `require` of it; from the sources it took 0.5 s of 4.7 s, and a first version
  loaded it only when a server was asked for).
- **Where the properties come from.** The Go executable has no `java` launcher to take `-D`
  options. jrt reads **`JAVA_TOOL_OPTIONS`**, as the JVM does at its start: its `-Dname=value`
  options become system properties (`tooloptions.ae`, split as HotSpot's
  `Arguments::parse_options_buffer` splits: white space outside quotes, `'` and `"` grouping,
  quotes removed; other options ignored). So one setting starts a server on both builds:

      JAVA_TOOL_OPTIONS='-Darbace.server.repl="{:port 5555 :accept arbace.core.server/repl}"' target/arbace-go/amd64/arbace
      JAVA_TOOL_OPTIONS='-Darbace.server.repl="{:port 5555 :accept arbace.core.server/repl}"' bin/arbace-j   # until S4

  The JVM prints `Picked up JAVA_TOOL_OPTIONS: ...` on its standard error; the Go executable
  does not (NT2).

## `java.home` (JCS233 (a), 2026-11-08)

doc/classes/JAVA-DEFERRED-TRIAGE.md, "As built: JCS233". Until JCS233 `java.home` was `""`: jrt's own readers take
the JDK image's files as embedded resources (Security's `loadMaster`, `ZoneInfoFile`'s, `NetProperties`',
`LogManager`'s variants), but the JDK's code and tests that open `${java.home}/...` as files found nothing.

- **The directory** (`go/arbace/jrt/javahome.ae`): `$XDG_CACHE_HOME/arbace/java-home/KEY` (an absolute
  `XDG_CACHE_HOME`, else `$HOME/.cache/...`), KEY the first 20 hex digits of the SHA-256 over the embedded files'
  names and bytes. It holds `javaHomeFiles`, the image's paths jdk/data has: `conf/{logging,net}.properties`,
  `conf/security/java.security`, `conf/security/policy/` (README.txt, limited's three and unlimited's two
  policies), `lib/security/cacerts` (JCS140 (a)) and `lib/tzdb.dat`; a file the executable does not embed is left out
  (and out of the key).
- **When.** At the first read of the property (`System.getProperty("java.home")`, `getProperties`, `StaticProperty`'s
  initializer): `initProps` puts a sentinel String in the table, `System_GetProperty_String__String` replaces it by
  `JavaHome`'s answer. RT.doInit's `System.getProperties()` reads every property, so every start pays it: about
  0.26 ms once the directory exists (`BenchmarkJavaHome`: the hash of 360 KB and a stat; the resources' inflation
  beside it in a built executable).
- **How.** Written once: the files below `KEY.tmp-RANDOM` beside it (0644, directories 0755, through the Host
  interface), renamed to `KEY`; a process whose rename finds the directory there removes its copy and takes it (8
  first readers at once share one directory: `TestJavaHome`). An existing `KEY` directory is not checked again.
- **Overrides.** `ARBACE_JAVA_HOME` names a directory used as is (nothing written); `JAVA_TOOL_OPTIONS`'
  `-Djava.home=...` and `System.setProperty` replace the value as any property's.
- **Without it** (no cache directory, a host that cannot write one, the box; no file embedded): `""`, as before, and
  `JceSecurity` falls back to the unlimited policy (CryptoAllPermission) instead of throwing as the JDK without its
  policy files does.

## `arbace.core.server`

Embedded in the executable (embed.ae no longer leaves it out), with one namespace variant,
`arbace/lang/go/ns/core/server.subst.ae`: `prepl` sets no `DynamicClassLoader` as the thread's
context loader (one loader in the Go build, as the REPL's `main.subst.ae`). Nothing else
changes: `start-server`, `stop-server`, `stop-servers`, `repl`, `prepl`, `io-prepl`,
`remote-prepl`, `parse-props` and `start-servers` are the JVM's code.

## Tests

| what | result |
|---|---|
| `bin/jrt test` (`net_test.ae`: `TestSockets`, `TestSocketErrors`, `TestSocketOptions`, `TestLookup`, `TestNoNetwork`, `TestToolOptions`) | all pass: amd64 (with the rest of jrt's tests) and arm64 under `qemu-aarch64` |
| `bin/net-check` (new; `test/net/client.ae`, a client on the JVM Arbace): a socket REPL session (forms, output, `*err*`, errors, a reader error, namespaces, `*session*`) and an `io-prepl` session, each against a JVM server and a Go server started from `JAVA_TOOL_OPTIONS`; 8 concurrent sessions; `remote-prepl` run by the Go executable against the JVM's `io-prepl`; `start-server`/`stop-server` at the Go REPL | 5 of 5 on amd64, 5 of 5 on arm64 under `qemu-aarch64`: the transcripts equal the JVM's (the evaluated fns' class names `user/evalN` aside), prepl's messages equal (`:ms` and frames aside) |
| the oracle's new forms file `test/oracle/forms/net.ae` (83 cases: literals, bytes, printing, equality, kinds, socket addresses, a loopback connection and its exceptions; recorded twice, identical) | 83 of 83 on amd64 (and go-file's `files.ae`, 324 of 324, after the merge) |
| Clojure's suite on Go: `clojure.test-clojure.server`, `clojure.test-clojure.java.io` | `server` 2 tests, 13 of 13 assertions, as on the JVM; `java.io` loads now (it imports `Socket` and `ServerSocket`): 15 tests, 109 of 113, its socket test passing, the 4 errors `URLClassLoader` and the class loader's `getResource` ("Files"). The full suite on Go, under the lock, after merging main (suite-last): 66 namespaces, all load, 681 tests, 19,632 assertions, 19,628 pass, 0 fail, 4 errors (java.io's), test.generative 26 of 26, no regression against `test/arbace-go-results.edn` (updated) |

Known differences: the buffer sizes the kernel reports (`getReceiveBufferSize`,
`getSendBufferSize`) differ between the two processes (the JVM: 65536 and 1313280 on a loopback
connection here, the Go executable: 131072 and 2626560; both read the kernel), and an unconnected
socket's are a constant in the Go build (131072, 16384: there is no socket to ask yet).

## Size

Measured against main at `b20b577` (go-file merged), both built by `bin/arbace-go --build` with
the image of prepared namespaces: amd64 66,931,956 to 68,856,988 bytes (+1.93 MB, +2.9%), arm64
64,071,080 to 65,932,776 (+1.86 MB); the image 3,834,917 to 3,893,244 bytes (+58 KB:
`arbace.core.server`). The translated java.net classes, `HostNet`, `HostSocketImpl` and jrt's
`net.ae` are about 176 KB of symbols (`go tool nm -size`), the rest their type and member
tables. Start (`-e nil`, amd64, 5 runs): 0.38-0.41 s against 0.34-0.44 s.

## Amendments (accepted by the user 2026-10-10)

- **NT1** (RT.doInit, J2G-SPEC §10): the Go build's `RT.doInit` loads `arbace.core.server`
  and starts the servers of the `arbace.server.*` properties as the JVM's does (the comment of
  the Go variant said it had no socket server). *Accepted 2026-10-10: J2G-SPEC §10.6 (and §16, "Sockets").*
- **NT2** (system properties): `JAVA_TOOL_OPTIONS`' `-D` options are the Go executable's system
  properties (the JVM's mechanism, the same text for both builds); no "Picked up" line is
  printed. Leading `-Dname=value` arguments of the executable, as the `java` launcher takes
  them, were not added: they belong to step 6's command line (`bin/arbace-go`, the program's
  `main`). *Accepted 2026-10-10: J2G-SPEC §9.4, §11.*
- **NT3** (licensing): `HostSocketImpl.java` transcribes `NioSocketImpl`'s code and the variants
  keep jdk26u's code of the methods they replace, so they are recorded in LICENSE.md as
  jdk26u-derived (GPL 2 with the Classpath Exception), as the B7 files are. *Accepted 2026-10-10: LICENSE.md; J2G-SPEC §4.1.*
- **NT4** (`InetAddress`'s cache): the variant's cache expires entries when they are used, and
  concurrent first lookups of one host each ask the name service (the JVM: one lookup per host
  at a time, expiries kept in a `ConcurrentSkipListSet`). *Accepted 2026-10-10: J2G-SPEC §4.1.*
- **NT5** (the musl texts): the `errno` and `gai_strerror` texts are musl's, as this machine's
  JVM gives them; a glibc JVM's differ (`Address already in use`, `Name or service not known`).
  *Accepted 2026-10-10: J2G-SPEC §9.4.*

With them the sockets in the closed world and `NetHost` are in J2G-SPEC §4.1, §9.1 and §9.4, D6's
reversal for sockets in B1-PLAN.md, and the oracle's `net.ae` in ORACLE.md.

# Files: java.io.File and the file system in the Go build

The user's decision of 2026-10-09, reversing part of D6 (B1-PLAN.md): `java.io.File` and the file
system, `arbace.java.io` on files and `file:` URLs, `slurp`/`spit` on paths, `load-file`
(branch `go-file`). Sources and their origins: JRT-SOURCES.md, "The closure as grown", `Files`.

## What was done

**`java.io.File` translated from jdk26u, its file system jrt's.** `File`, the abstract
`FileSystem`, `FileFilter`, `FilenameFilter`, `DeleteOnExitHook`, `FileReader`, `FileWriter`
(`src/java.base/share/classes/java/io`) and the Unix `UnixFileSystem` and `DefaultFileSystem`
(`src/java.base/unix/classes/java/io`, KIND `unix`, amendment FS1) are translated as they are.
UnixFileSystem's 15 natives read the `File`'s path field through JNI, which a jrt native cannot
(jrt builds without the translated classes, J2G-SPEC §9.1): the variant
`overlay/jdk/variants/UnixFileSystem.ae` replaces each by a method passing the path string to a
static native added to the class (`hostCanonicalize`, `hostBooleanAttributes` ...), and those
natives are jrt's Go (`filesystem.ae`), with the results of jdk26u's C
(`UnixFileSystem_md.c`: stat-based attributes, `access(2)`, `chmod`, `utimes` keeping the access
time, `O_CREAT|O_EXCL` creation, `remove`, `mkdir 0777`, `rename`, `statvfs`, `pathconf`;
`canonicalize_md.c`'s `JDK_Canonicalize` and `path_util.c`'s `collapse`, transcribed: LICENSE.md).
Other variants: the constructor reads the separators and `user.dir` through
`System.getProperty` (`StaticProperty` and `System.getProperties`' `Hashtable`-based
`Properties` were outside the world); `File$TempDirectory` reads `java.io.tmpdir` the same way and
draws its names from `java.util.Random` (`SecureRandom` is outside the world; the file is created
`O_EXCL`, so the names need not be unpredictable); `File.toPath` makes jrt's `HostPath`;
`DeleteOnExitHook` registers with `Runtime.addShutdownHook`.

**The host: an optional `HostFS`** (`hostfs.ae`). `Host` (host.ae) is unchanged: what `File`
needs beyond its `Open`, `Stat`, `ReadDir`, `Remove`, `Mkdir`, `Rename` is a second interface,
`HostFS` (`Access`, `Chmod`, `Chtimes`, `Realpath`, `Statfs`), which a host implements when it
can; `CurrentHostFS()` is the current host as one, or nil. B1a's `OSHost` implements it on Linux
(`hostfs_linux.ae`, `//go:build linux`: `syscall.Access`, `syscall.Chmod`, `os.Chtimes` with a
zero access time, `filepath.EvalSymlinks`, `syscall.Statfs`). Without it (B1b's host until it has
one) the natives answer as the JDK does when the system call fails (no permission changes or
times, canonical paths only collapsed, no space). Kept in files of their own, apart from the
socket work's host additions.

**Shutdown hooks at the end of main.** `RunMain` now runs the shutdown hooks after main and the
non-daemon threads end, as the JVM's `DestroyJavaVM` does; before, they ran only at
`System.exit`, so `deleteOnExit` would not have deleted when a script ended normally.

**`java.nio.file`, as far as Arbace and the suite use it** (decision FS2 below). jrt's own
`Path` (the documented interface without `getFileSystem` and `register`), `Files` (streams,
readers and writers, whole-file reads and writes, `lines`, the tests, `size`, creating and
deleting files and directories, temporary files and directories, `copy`, `move`) and
`jdk.internal.jrt.HostPath` (UnixPath's path operations transcribed over the path's chars, with
UnixPath's `compareTo` and `hashCode` over the UTF-8 bytes); jdk26u's `Paths`, the option enums
and interfaces, `FileAttribute`, and the exceptions (`NoSuchFileException`,
`FileAlreadyExistsException`, `DirectoryNotEmptyException`, `AccessDeniedException`,
`InvalidPathException`, `ProviderMismatchException`, `FileSystemException`). `Files`' errors are
the documented ones; its readers replace malformed input as `InputStreamReader` does where the
JDK's report it (`MalformedInputException`). Since `gofix` (amendment FX7, accepted 2026-10-10;
"Resources by URL"), `Files.newDirectoryStream`'s three overloads too, with jdk26u's
`DirectoryStream`, `NotDirectoryException` and `sun.nio.fs.Globs` (the glob as
`UnixFileSystem.getPathMatcher` reads it); the entries are listed and filtered when the stream
is opened, so a filter's `IOException` comes from `newDirectoryStream`.

**`java.net.URL` translated, with the `file:` connection.** `slurp` of a path string tries
`(URL. s)` first, so `URL` is needed for the plainest file read. Translated from jdk26u: `URL`,
`URLStreamHandler`, `URLStreamHandlerFactory`, `URLConnection`, `MalformedURLException`,
`UnknownServiceException`, `URLDecoder`, `ContentHandler`, `FileNameMap`;
`sun.net.www.ParseUtil`, `URLConnection`, `MessageHeader`, the `file:` connection
`FileURLConnection` and the handlers of `file:` (Unix), `http:`, `https:` and `jar:` (their
syntax and default ports; their connections stay outside the world); what they use,
`sun.net.util.IPAddressUtil` (the URL checks), `jdk.internal.util.Exceptions`, `HexFormat`,
`HexDigits`, `Hashtable` and `Dictionary`. Variants: `URL` without the static initializer that
hands its handler to `SharedSecrets`, without the `ScopedValue` and `ObjectStreamField` fields,
the providers' lookup finding none, and a default factory of the four handlers; `URLStreamHandler`'s
`hashCode` and `hostsEqual` by host name (the address lookup, `InetAddress`, is outside the world:
they answer as the JDK for a host that does not resolve, exactly as the JDK for `file:` URLs;
removed with the sockets' merge, "Sockets (go-net)", its variants);
the `file:` handler's `openConnection(URL)` without the `Proxy` overload; `ParseUtil.decode`
over `String`'s UTF-8 with the decoder's REPORT (valid UTF-8 is what encodes back to the same
bytes); `URLConnection.getFileNameMap` knowing no MIME type (the JDK's table is a resource of
the image); `Exceptions.setup` with the JDK's default `jdk.includeInExceptions`
(`hostInfoExclSocket`); `HexFormat.parseHex(char[] ...)` over a `String`. j2g's rename table
gains `Www_URLConnection`, `File_Handler`, `Http_Handler`, `Https_Handler`, `Jar_Handler` and
`Net_Proxy` (jrt's `Proxy` is `java.lang.reflect`'s).

**The namespaces.** `arbace/lang/go/ns/java/io.subst.ae`: `copy` between two files through
their streams (Clojure's goes through their channels, outside the world), and the escape of `+`
written out (`"%2B"`; Clojure computes it with `URLEncoder`, whose encoders are outside the
world). `main.subst.ae` no longer replaces the error report's `Files/createTempFile`: the
report goes to a temporary file as on the JVM. `Compiler.loadFile`'s Go-build variant is gone:
`load-file` is the JVM's, with `File`'s absolute path and name.

**Not done.** `RandomAccessFile` (nothing in Arbace or the suite uses it); `java.nio`'s channels,
buffers and coders (`FileChannel`, `URLEncoder`); `Files`' attribute views, directory streams (done
since, FX7), walks and links; `jar:`, `http:` and `https:` connections; `URLClassLoader` (`java.io`
suite's two resource tests); `java.net.ServerSocket` and `Socket` (the sockets branch). Done since:
sockets ("Sockets (go-net)"), `URLClassLoader` ("Resources by URL"), `Files.newDirectoryStream`
(FX7, below).

## Decisions

- **`java.nio.file`: jrt's own subset, not jdk26u's file system providers.** jdk26u's `Path`
  and `Files` go through `FileSystemProvider` and `sun.nio.fs` (`UnixPath`,
  `UnixFileSystemProvider`, `UnixNativeDispatcher`'s some hundred natives, channels, attribute
  views, watch services): thousands of lines and a second native layer for what `java.io.File`'s
  15 natives already reach. What Arbace and the suite use is small: `arbace.main`'s error report
  (`Files/createTempFile`, `Path.toFile`), the suite's `test-iteration`
  (`Files/newBufferedReader`, `File.toPath`); Clojure's `java.io` namespace uses `java.nio` only
  for `copy`'s channels. So `Path`, `Files` and `HostPath` are jrt's own Java over `File` and the
  file streams, with the documented behaviour of the common operations and UnixPath's path
  arithmetic, and jdk26u's small plain files (`Paths`, the options, the exceptions) translated.
  Alternative considered: translating `sun.nio.fs` with its natives in jrt, kept for when
  channels or attribute views are needed.
- **`RandomAccessFile`: not now.** Nothing in Arbace, its namespaces or Clojure's suite uses it;
  jdk26u's needs `FileChannel` and its own natives over the file table. It would join `HostFiles`
  (a seek and a read/write mode) when wanted.
- **`java.net.URL` translated, not written.** `slurp` of a path string goes through `URL` first,
  and the suite's `java.io` tests build `URL`s of every shape; jdk26u's parser
  (`URLStreamHandler.parseURL`, `IPAddressUtil`'s checks) is plain Java, so the URLs behave as
  the JDK's. The cost: 23 more files (the handlers, the connection classes, `Hashtable`,
  `HexFormat`) and seven variants. Connections other than `file:` stay outside the world.

## Results

| check | result |
|---|---|
| `bin/jrt-convert` | 389 files (340 before), all compiled to javac's class shapes |
| `bin/j2g --program` | 2,021 classes (1,961 with `File` alone), no errors |
| `bin/jrt test -run 'TestCollapsePath\|TestFileSystemNatives'` (`filesystem_test.ae`: the natives on a temporary directory, `collapse`) | pass on amd64 and on arm64 under `qemu-aarch64` |
| the oracle's new `forms/files.ae`, 324 cases | the JVM 324 of 324; Go 323 of 324 (the hash of a `localhost` URL, in `known-go-amd64.edn`) |
| `bin/oracle check jvm` | 20,587 of 20,587 |
| `bin/oracle check 'target/arbace-go/amd64/arbace -' --expected test/oracle/known-go-amd64.edn` | 20,553 of 20,587; the mismatches exactly the 34 known |
| Clojure's suite on Go (amd64) | 19,398 assertions, 19,375 pass, 19 fail, 4 errors (was 19,280, 19,251, 19, 10): `method-thunks` (20 of 20), `reader` (7,796 of 7,796, `load-file` of temporary files) and `sequences` (1,148 of 1,148) now pass as on the JVM; `java.io` still fails to load on `java.net.ServerSocket` (the sockets branch); without its socket test and imports, 14 tests and 107 of 111 assertions pass, the 4 errors `URLClassLoader` and the class loader's `getResource` |
| size, amd64 | 60.70 MB, against 58.60 MB: +2.1 MB |

## Amendments (FS)

All accepted by the user 2026-10-10 and folded where they belong (J2G-SPEC §16, "Files"):

- **FS1 (JRT-SOURCES.md, the tool) Files of `src/java.base/unix/classes`.** `bin/jrt-convert`
  copies them like the shared ones; `sources.txt` gives them KIND `unix`
  (`jrt.jrt-sources/print-sources`). For `UnixFileSystem`, `DefaultFileSystem` and the `file:`
  handler, whose shared counterparts are abstract or absent. *Accepted 2026-10-10, folded into
  JRT-SOURCES.md ("The closure as grown", Files).*
- **FS2 (decision) `java.nio.file` as jrt's own `Path`, `Files` and `HostPath`** (above,
  Decisions), and no `RandomAccessFile`. *Accepted 2026-10-10; it stays here, in Decisions, and
  J2G-SPEC §4.1 refers to it.* *Reversed by F9 (the user's decision of 2026-11-07; doc/classes/JAVA-DEFERRED-TRIAGE.md,
  "As built: F9 (write-ahead)"): jdk26u's own `java.nio.file` and sun.nio.fs's Linux provider over jrt's Go
  natives (`go/arbace/jrt/nio_fs_linux.ae`) and native memory (`nativemem.ae`); `Path`, `Files`, `HostPath` and
  `GlobPatterns` removed from `overlay/jdk`.*
- **FS3 (J2G-SPEC §9.4, the host interface) An optional `HostFS` beside `Host`.** A host's
  file system calls beyond `Host`'s are a second interface a host may implement
  (`CurrentHostFS`); jrt's natives fall back to the JDK's failure results without it. Keeps
  `Host` unchanged for B1b's monitor and for the other host additions (sockets). *Accepted
  2026-10-10, folded into J2G-SPEC §9.4.*
- **FS4 (J2G-SPEC §4.4, Collisions) Rename table entries**: `sun/net/www/URLConnection`
  `Www_URLConnection`, the handlers `File_Handler`, `Http_Handler`, `Https_Handler`,
  `Jar_Handler`, and `java/net/Proxy` `Net_Proxy` (jrt's `Proxy` is `java.lang.reflect`'s).
  *Accepted 2026-10-10, folded into J2G-SPEC §4.4.*
- **FS5 (J2G-SPEC §8.4, threads) Shutdown hooks at the end of main.** `RunMain` runs them once
  main and the non-daemon threads have ended, as the JVM does; before, only `System.exit` ran
  them. *Accepted 2026-10-10, folded into J2G-SPEC §8.4 (and `Runtime.addShutdownHook`'s
  description in "`System`, `Runtime` and the host" above holds as amended).*
- **FS6 (J2G-SPEC §4.1 and §10.3, the world and the namespace variants) `java.io.File`,
  `java.net.URL` with the `file:` connection, and the `java.nio.file` subset in the closed
  world**, with the variants listed above; `java/io.subst.ae` (copy between files by streams,
  `"%2B"`) and `main.subst.ae` (the error report's temporary file as on the JVM) changed, and
  `Compiler.loadFile`'s variant removed. *Accepted 2026-10-10, folded into J2G-SPEC §4.1 and
  §10.3.*
- **FS7 (LICENSE.md) Transcribed code**: `HostPath.java` (UnixPath's path operations) and
  `filesystem.ae` (`JDK_Canonicalize`, `collapse`) hold jdk26u code under the GPL version 2 with
  the Classpath Exception, recorded by the rule of B7; the alternative is rewriting those parts
  from the documented behaviour. *Accepted 2026-10-10 (kept, as LICENSE.md records it).* (Since
  2026-10-11 LICENSE.md also records, by the same rule, `Path.java`'s default methods and
  `Files.java`'s `readAllLines` and `copy(Path, OutputStream)`, which keep jdk26u's code, and the
  variants of `File`, the `file:` handler, `ParseUtil`, `URI`, `URL` and `URLConnection`.)
- **FX7 (EVAL-NOTES.md, "Amendments FX1-FX7"; FS2) `Files.newDirectoryStream`** in jrt's
  `Files` (`gofix`), its three overloads, with jdk26u's `DirectoryStream`, `NotDirectoryException`
  and `sun.nio.fs.Globs` (a glob as `UnixFileSystem.getPathMatcher` reads it, through jrt's
  `sun.nio.fs.GlobPatterns`); the entries are listed and filtered when the stream is opened (a
  deviation: a filter's `IOException` comes from `newDirectoryStream`). *Accepted 2026-10-10,
  folded into "What was done" above; J2G-SPEC §16 cites it here.*

# The JDK's resource data (regex `\N{name}` and `CANON_EQ`)

Branch `regex-res` (2026-10-09, the user's decision): the 29 oracle regex cases that failed on
the Go build for want of the JDK's resource data (EVAL-NOTES.md, "Phase 2B follow-up": 5
`\N{name}`, 24 `CANON_EQ`). With them the REPL gains `Character/getName`,
`Character/codePointOf` and `java.text.Normalizer` (NFC, NFD, NFKC, NFKD), and Clojure code gets
java.nio's heap buffers (`ByteBuffer/wrap`, `CharBuffer/wrap`, ...). Sources and data from
jdk26u at `baf63fb`; how `bin/jrt-convert` makes them: JRT-SOURCES.md, "The JDK's resource
data".

## The data in the executable

- `bin/jrt-convert`'s `generate` step makes the data as the JDK build does, into
  `.tmp/jrt/data` under their resource paths: `java/lang/uniName.dat` (Gendata.gmk's
  `CharacterName` tool on `UnicodeData.txt`), ICU's `nfc.nrm` and `nfkc.nrm` (copied); all three
  byte-identical to the JDK build's module image. `uprops.icu` and `ubidi.icu` are left out:
  nothing reached loads them (`UCharacterProperty`'s static initializer reads no data; its
  `INSTANCE`, which would, is not reached).
- `bin/j2g --program` embeds them next to the namespaces' sources
  (`go/arbace/cmd/arbace/res/...`, `arbace.j2g.embed/data`, the directory `data` beside the
  `--jdk` input), as binary files: the embedding held only text so far. 270 KB more data.
- **`Class.getResourceAsStream`** (an edge member jrt left undefined since phase 2b) is j2g's
  support method on jrt's `Class` once `ByteArrayInputStream` is translated (jrt cannot name the
  translated stream): the name resolved as `Class.resolveName` does (absolute without its `/`,
  else in the package of the class, or of an array class's element class), then
  `jrt.ResourceOrPath` (the embedded resources, then `ARBACE_PATH`'s directories, as
  `ClassLoader.getResourceAsStream`), as a `ByteArrayInputStream`; null when absent. Deviation:
  the JVM encapsulates a named module's resources, so `(.getResourceAsStream Character
  "uniName.dat")` is nil from Clojure on the JVM and the data on Go; jdk26u's own classes read
  them as on the JVM.

## `\N{name}`: `CharacterName` translated unchanged

`java.lang.CharacterName` (already in the closure) reads `uniName.dat` through
`java.util.zip.InflaterInputStream`, whose `Inflater` is the VM's zlib (natives over native
memory, a `Cleaner`, direct buffers). Considered: a variant of `CharacterName`'s constructor
(the previous proposal), which would copy its 60 lines to change one; translating `Inflater` with
natives over Go's `compress/flate` (its streaming protocol, `inflateBytesBytes` resuming on more
input, does not map onto Go's pull reader). Chosen: **jrt's own `InflaterInputStream`**
(`overlay/jdk/java.base/java/util/zip/InflaterInputStream.java`, the `InputStream` constructor
only, as `FileInputStream`'s overlay is jrt's), which reads its input whole at the first read and
inflates it with a native over Go's `compress/zlib` (`natives.ae`,
`InflaterInputStream_Inflate0_B1_String1__B1_native`); a truncated stream throws
`EOFException("Unexpected end of ZLIB input stream")`, bad data `ZipException` (jdk26u's
`ZipException.java`, added). So `CharacterName` and `Character.getName`/`codePointOf` are
jdk26u's code, unchanged. Cost: Go's `compress/flate` and `zlib`, about 20 KB.

## `CANON_EQ`: java.nio's heap buffers translated (the route)

`Pattern` normalizes with `java.text.Normalizer` (NFD, NFC), jdk.internal.icu's normalizer, whose
loader (`ICUBinary.getRequiredData`, `NormalizerImpl.load`, `CodePointTrie.fromBinary`) reads
`nfc.nrm` through `java.nio.ByteBuffer` (`getInt`, `getChar`, `get(int)`, `order`, `position`,
`asCharBuffer().get(char[])`, `asIntBuffer().get(int[])`, `asCharBuffer().subSequence`). The
routes considered:

1. **Translate jdk26u's buffers** (chosen): the generated `ByteBuffer`, `CharBuffer`,
   `IntBuffer`, `HeapByteBuffer`, `HeapCharBuffer`, `HeapIntBuffer` and the big- and
   little-endian char and int views of a byte buffer, with `Buffer`, `ByteOrder`,
   `StringCharBuffer` and the four exceptions, made by `bin/jrt-convert` exactly as the JDK build
   makes them (byte-identical). The heap buffers reach memory through
   `jdk.internal.misc.ScopedMemoryAccess` (`getIntUnaligned(session, hb, offset, bigEndian)`, a
   null session for heap buffers), itself generated: translated too, and `Unsafe`'s byte-order
   overloads and copies are added to jrt. The constructors and `session()` name
   `java.lang.foreign.MemorySegment` and `jdk.internal.foreign.MemorySessionImpl`, so those two
   files are in the world as types (none of their code is reached: the segment is always null);
   without them j2g drops every constructor (J2G-SPEC §4.1, M8). Two variants only: `Buffer`'s
   static initializer (it hands `SharedSecrets` the package's `JavaNioAccess`: direct and
   mapped buffers, segments, the buffer pool) and `ScopedMemoryAccess`'s (its VM natives
   `registerNatives`, cut; `closeScope0`, which closes a shared session, throws). The ICU code is
   jdk26u's, unchanged.
2. A variant of the ICU loader over a `byte[]` (no java.nio): `ByteBuffer` is in the signatures
   of `ICUBinary` (5 methods), `NormalizerImpl.load`, `CodePointTrie.fromBinary` and its six
   typed variants, `Trie2`, so the variant would copy about 300 lines of ICU with the type
   swapped for a cursor class of jrt's: smaller (no buffers in the world), but a rewrite of the
   exact code that parses the data.
3. jrt's own minimal `java.nio` buffers (an overlay): the ICU code unchanged, but `ByteBuffer` and
   `CharBuffer` would be partial, non-JDK classes visible to the REPL.

Route 1 keeps both the loader and the buffers jdk26u's own code, and gives the REPL the JDK's
buffers whole (heap only: `allocateDirect`, mapped buffers, `asLongBuffer` and the other views
whose classes are not in the world throw). It costs the most, measured below; most of the cost
was `ScopedMemoryAccess`'s 400 public members, rooted only because the REPL's world roots every
public member (P2), which led to amendment RD2.

## Found on the way

- **A missing class initialization** (j2g, `decls.ae`, `touches-statics?`): a static method of
  a class with benign initialization goes without an entry guard when its body reads none of
  the class's statics (W3); the walk looking for static reads skipped maps that are not nodes,
  and a `switch`'s arms are such maps (`{:labels :body}`). `NormalizerBase.toMode` returns the
  class's `NFC` ... `NFKD` from switch arms, so it read them unguarded, before `NormalizerBase`'s
  initialization: null, then a `NullPointerException` in `Normalizer.normalize`. The walk now
  enters every map. Three translated methods of the existing closure had the same latent bug
  and now get their guard: `RoundingMode.valueOf(int)` (`BigDecimal`'s rounding modes by
  number), `Calendar.names`, `Nodes.emptyNode`; `arbace/lang` is unchanged.
- **A name collision**: `java.text.Normalizer` and `sun.text.Normalizer` (which `Pattern` calls for
  combining classes) are both `Normalizer` in Go; the rename table (J2G-SPEC §4.4) makes the
  latter `Sun_Normalizer`.
- `CharBuffer`'s code cast to `StringCharBuffer`, outside the world, as an undefined
  `StringCharBuffer_Cast` (an j2g gap for a checkcast to a class outside the world that the
  build caught); with `StringCharBuffer` in the world (`CharBuffer.wrap(CharSequence)` needs
  it anyway) it does not arise; the gap itself is not fixed here.
- jrt: `Reference.reachabilityFence` (`runtime.KeepAlive`; `ScopedMemoryAccess`'s every access);
  `Unsafe`'s `get`/`put` `Char`/`Short`/`Int`/`Long` `Unaligned` with a byte order, `getShortUnaligned`
  and `putShortUnaligned`, `copyMemory` and `copySwapMemory` between primitive arrays.

## The closure and the executable, measured (amd64)

| | main (`815d9d9`'s code) | RD2 alone | this branch |
|---|---:|---:|---:|
| `bin/jrt-convert`: files (share, gensrc, overlay, java.sql) | 340 (317, 8, 13, 2) | 340 | 375 (340, 19, 14, 2) |
| j2g: files, classes analyzed | 482, 1,950 | 482, 1,950 | 517, 2,021 |
| j2g: classes, methods reached | 1,945, 16,499 | 1,932, 16,189 | 1,981, 16,985 |
| methods with missing parts | 511 | 484 | 561 |
| executable (bytes) | 58,603,718 | 58,294,936 | 61,131,717 |

The resource data and the classes that read it cost **+2.84 MB** over RD2 alone (+4.9%; 49
classes and 796 methods more reached), the branch as a whole +2.53 MB over main (+4.3%): the
Go symbols grow by 0.89 MB (the reflection tables' initialization about 0.5 MB, the buffers
about 0.15 MB, `NormalizerBase` and the ICU loader, `compress/flate`), the embedded data by
0.27 MB, the rest is the tables of the runtime (line tables, types). Without RD2 the branch was
62,794,179 bytes (+4.19 MB): `ScopedMemoryAccess`'s 400 public members alone were 0.34 MB of
code and most of the reflection tables' growth.

## Results

- **Against the JVM, directly** (`Character/getName` of 17 code points, among them the
  algorithmic CJK and Hangul names, surrogates, unassigned; `Character/codePointOf` of 11 names,
  lower case and errors included; `Normalizer/normalize` and `isNormalized` of 17 strings in the
  four forms, among them Hangul, compatibility ligatures, the Ångström sign, a supplementary
  character, reordering of combining marks): the 97 lines printed are the JVM's.
- **The regex corpus** (`bin/j2g-regex`): 1,233 of 1,233 cases, 11,682 of 11,682 inputs (amd64).
- **The oracle on the Go build** (amd64): 20,259 of 20,263; the 29 cases pass, none new; the
  reference `test/oracle/known-go-amd64.edn` rewritten with `--write-expected` (the two
  resource-data groups gone, the other 4 cases and their reasons kept; checked by hand).
- **No regressions**: `bin/arbace-go --smoke`; `bin/jrt test` on amd64 and arm64;
  `bin/j2g-check -- --program` 9,010 of 9,010 steps on amd64 and arm64; Clojure's suite on the
  Go build 19,251 of 19,280 assertions, no regression against `test/arbace-go-results.edn`
  (unchanged: the suite does not use `\N{}`, `CANON_EQ` or `Normalizer`). The essential
  `bin/gate` was not run: the bootstrap compiles none of the changed sources (`arbace/j2g` is a
  tool), as the gate policy of 2026-10-09 allows. arm64's executable: 58,465,447 bytes.
- **After merging main** (step 6's image, the files of `go-file`): 424 files translated; the
  executable 69,415,929 bytes with step 6's image of prepared namespaces; the smoke test, the
  direct checks (identical to the JVM's), the oracle 20,595 of 20,600 (exactly the 5 known
  mismatches), the regex corpus 1,233 of 1,233, `bin/jrt test` on amd64 pass again; Clojure's
  suite on the Go build 19,379 of 19,398 assertions, no regression against
  `test/arbace-go-results.edn`.
- The amendments are numbered RD (resource data): the single letters are taken (Z too, since
  EVAL-NOTES.md's amendment for the proxies of `BufferedWriter`).

## Decisions

- Route 1 for `CANON_EQ` (above), against the smaller ICU-loader variant: fidelity, as the user
  prefers, at +2.8 MB.
- jrt's own `InflaterInputStream` over Go's zlib rather than a `CharacterName` variant: the JDK's
  class whose source needs what is cut (the VM's zlib) is the one replaced (K1's rule).
- The data are made, not kept: `bin/jrt-convert` makes them from the jdk26u checkout, as the
  translated sources (since standalone S1, 2026-10-12, both are kept: `jdk/data` and
  `jdk/forms`, written by `bin/jrt-convert update` and checked by `verify`; JRT-SOURCES.md, "The
  committed forms"); LICENSE.md records what the executables carry (ICU4J's and the Unicode
  Character Database's Unicode License V3, as jdk26u's `legal/icu.md` and `unicode.md`).
- The regex check program (`bin/j2g-regex`, which embeds nothing; on `arbace-for-golang` only
  since 2026-10-11) found the data through `ARBACE_PATH`, set to `.tmp/jrt/data` by
  `test/j2g/regex_check.ae`.

## Amendments (accepted by the user 2026-10-10)

All five were accepted on 2026-10-10 and folded into J2G-SPEC (§16, "The JDK's resource data");
each says where below.

- **RD1 (J2G-SPEC §10.3, Classes and resources by name; M5)** The program embeds, besides the
  namespaces' sources, the JDK's resource data that `bin/jrt-convert` makes (`.tmp/jrt/data`,
  under their resource paths: `uniName.dat`, `nfc.nrm`, `nfkc.nrm`), as binary files.
  `Class.getResourceAsStream` is j2g's support method on jrt's `Class` (when
  `ByteArrayInputStream` is translated): the name resolved as `Class.resolveName`, then the
  embedded resources and `ARBACE_PATH`, as `ClassLoader.getResourceAsStream`. No module
  encapsulation of resources (a deviation: the JVM hides java.base's from Clojure code). Accepted 2026-10-10: J2G-SPEC §10.3, "The JDK's resource data".
- **RD2 (J2G-SPEC §10.6, the REPL's world; P2)** The REPL's world roots every public member of
  every class with Java forms **except the classes of JDK packages their module does not
  export** (`jdk.internal.*`, `sun.*`): the JVM refuses Clojure code access to them
  (`IllegalAccessError`), so rooting them only grew the executable. Classes of no JDK module
  (Arbace's, jrt's own `jdk.internal.jrt`) stay rooted. Alone it saves 310 methods and 0.31 MB on
  main; Clojure's suite, the oracle and the smoke test are unchanged by it (below). Accepted 2026-10-10: J2G-SPEC §10.6, "The REPL's world".
- **RD3 (J2G-SPEC §4.1, jrt's own Java; K1)** jrt's own Java gains
  `java.util.zip.InflaterInputStream`, the `InputStream` constructor only, which inflates its
  whole input at the first read through a native over Go's `compress/zlib`. Accepted 2026-10-10: J2G-SPEC §4.1, "The JDK's resource data".
- **RD4 (JRT-SOURCES.md; J2G-SPEC §4.1, the inputs)** The closure takes generated files beyond
  the measured closure's (`added-gensrc`: java.nio's heap buffers and their views, and
  `ScopedMemoryAccess`), generated by `bin/jrt-convert` as the JDK build generates them and
  compared byte for byte with the build's; and the resource data likewise
  (`generated.edn`'s `:data`, against the build's module image). Accepted 2026-10-10: J2G-SPEC §4.1 and JRT-SOURCES.md, "The closure as grown".
- **RD5 (J2G-SPEC §4.4, the rename table)** `sun.text.Normalizer` is `Sun_Normalizer` in Go
  (`java.text.Normalizer` keeps `Normalizer`). Accepted 2026-10-10: J2G-SPEC §4.4, the rename table.

Fixed, not amended: §6.2's benign-initialization rule (W3) counts a static read anywhere in the
method's body, `switch` arms included (it always meant that; the implementation missed them).

## Sources

https://github.com/openjdk/jdk26u at `baf63fb`:
`src/java.base/share/classes/java/nio/{X-Buffer,X-Buffer-bin,Heap-X-Buffer,ByteBufferAs-X-Buffer}.java.template`,
`Buffer.java`, `ByteOrder.java`, `StringCharBuffer.java` and the four exceptions;
`jdk/internal/misc/X-ScopedMemoryAccess{,-bin}.java.template`;
`java/lang/foreign/MemorySegment.java`, `jdk/internal/foreign/MemorySessionImpl.java`;
`java/text/Normalizer.java`, `CharacterIterator.java`; `jdk/internal/icu/` (the files listed in
JRT-SOURCES.md) and `jdk/internal/icu/impl/data/icudata/nfc.nrm`, `nfkc.nrm`;
`java/lang/CharacterName.java`, `java/util/zip/ZipException.java` (and `InflaterInputStream.java`,
`Inflater.java`, studied for the overlay's behaviour);
`make/modules/java.base/gensrc/GensrcBuffer.gmk`, `GensrcScopedMemoryAccess.gmk`,
`make/common/modules/GensrcStreamPreProcessing.gmk`, `make/modules/java.base/Gendata.gmk`,
`make/ToolsJdk.gmk`, `make/jdk/src/classes/build/tools/spp/Spp.java`,
`make/jdk/src/classes/build/tools/generatecharacter/CharacterName.java`;
`src/java.base/share/data/unicodedata/UnicodeData.txt`; `src/java.base/share/legal/icu.md`,
`unicode.md`. The JDK build's outputs compared against:
`build/linux-x86_64-server-release/support/gensrc/java.base/` and `jdk/modules/java.base/`.

# Monitors: the late deflation (bug fix, branch `monfix`, 2026-10-10)

**Symptom.** Clojure's suite on Go, at main `3b24e09` (step 7b's closure compilation), died in
its test.generative phase with Go's "all goroutines are asleep - deadlock!": some 65 goroutines
blocked on `monMu` in `lookupMonitor`, from the `locking` in `Compiler$ObjExpr.getCompiledClass`
(a reify's `ObjExpr`, entered by test.generative's parallel runners), and no goroutine held
`monMu`. Step 7b made that `locking` hot from many threads at once; before it, the monitor never
saw that much contention.

**Cause** (`monitor.ae`). `monitorExit` frees an inflated monitor `m` (owner 0, no refs), drops
`m.mu`, then calls `tryDeflate(o, m)`, which takes `monMu`. In between another thread could
enter `m`, exit and deflate it itself, and `o` be locked again: thin by a third thread, or
inflated anew, possibly at `m`'s recycled index. The late `tryDeflate` found `m` free (it was
dead) and deflated anyway: it reset `o`'s lock word to unlocked whatever it held (dropping a
thin lock or the new monitor: mutual exclusion lost) and freed `m.idx` a second time
(`delete monitors` removed whatever live monitor held that index; `monFree` held it twice, so two
monitors later shared one index). A header then named an index the table no longer had, and
`lookupMonitor` dereferenced the nil monitor while holding `monMu`. The Go nil dereference
became a `NullPointerException` (`jrt.Catch`, §7.9.5) that Java code caught, and `monMu` stayed
locked for good.

**Fix.** `tryDeflate` deflates only the live monitor: under `monMu` it returns unless
`monitors[m.idx]` is still `m`. An inflated lock word changes only under `monMu` (inflation and
deflation both CAS it there), so a live `m` is the one `o`'s header names; the CAS loop now
checks that and panics on a broken invariant instead of overwriting another lock state. Every
`monMu` section unlocks it by `defer` (`inflate`, `lookupMonitor`, `tryDeflate`, the table
reads through the new `monitorAt`), so a panic there can no longer wedge every monitor; a
missing monitor in `lookupMonitor` is a Go string panic (a bug, which `Catch` re-panics), not a
nil dereference a Java `catch` would swallow.

**Tests** (`monitor_test.ae`): `TestMonitorStaleDeflate` replays the interleaving
deterministically (a late `tryDeflate` over a thin lock, then over a new monitor at the
recycled index, and no index freed twice); `TestMonitorContention` has 24 goroutines contend
for 3 monitors with yields, so that inflation and deflation churn. On the old code the first
fails every time and the second crashes in `lookupMonitor` as the suite did.

# Time: java.time in the Go build

Branch `go-time` (2026-10-10, the user's decision): `java.time` whole but the non-ISO
chronologies, with the time-zone database, the zone rules provider, `java.time.format` and
`java.time.temporal`; jdk26u's `java.util.TimeZone` in place of jrt's fixed-offset one; the
locale data of java.base (CLDR's root and English) for the formatters' text, zone names and
week rules; the system clock and the default zone from the host. Sources and their origins:
JRT-SOURCES.md, "Time"; licences: LICENSE.md.

## What was done

**java.time translated from jdk26u.** `java.time`, `java.time.temporal`, `java.time.format`
and `java.time.zone` are translated whole but their serialization proxies (the `Ser` classes:
`writeReplace` throws; java.time.zone's `Ser` is in, its read methods load the database) and
`java.time.chrono` with the ISO chronology alone (`AbstractChronology`, `Chrono*`, `Era`,
`IsoChronology`, `IsoEra`): **the Hijrah, Japanese, Minguo and Thai Buddhist chronologies are
cut** (`Chronology.of("Japanese")` is the JDK's `DateTimeException("Unknown chronology")`,
`getAvailableChronologies` has ISO alone; the Japanese calendar needs
`sun.util.calendar.LocalGregorianCalendar` and its properties, the Hijrah one its configuration
file). With them `DateTimeHelper` (the local types' `toString`), `ParsePosition`, `DataInput`
and the exceptions of a corrupt database. `DateTimeFormatter.toFormat` throws (`java.text.Format`
is not in the world). The variant of `Instant` (`toString` through jrt's `TimeText`, `now()` in
milliseconds) and `TimeText` are gone: `Instant.toString` is `ISO_INSTANT`'s, `now()` is
`Clock`'s, at the host clock's nanoseconds (`VM.getNanoTimeAdjustment`, jrt).

Variants (`overlay/jdk/variants/`), each with its reason in its header:

| class | variant |
|---|---|
| `ZoneRulesProvider` | the static initializer registers `TzdbZoneRulesProvider` alone (no `ServiceLoader`, the property `java.time.zone.DefaultZoneRulesProvider` not read); the provider list a synchronized `ArrayList` (no `CopyOnWriteArrayList`) |
| `TzdbZoneRulesProvider`, `ZoneInfoFile` | read `tzdb.dat` from the embedded resource `lib/tzdb.dat` (`Class.getResourceAsStream`, RD1) where the JDK reads `$JAVA_HOME/lib/tzdb.dat` |
| `AbstractChronology` | the cache registers `IsoChronology` alone; no `ServiceLoader` lookups |
| `ZoneOffset` | the cache by quarter hours a `ConcurrentHashMap` (no `AtomicReferenceArray`); still one instance per quarter-hour offset |
| `TimeZone` | the default zone set as the JDK sets it, `user.timezone` through `System.getProperty`/`setProperty` (jrt's `getProperties` is a copy); the package-private `getOffsets(long, int[])` cut (below) |
| `CRC32` | the static initializer (the zip library) and the direct-buffer natives cut |
| `OpenListResourceBundle` | its lazy map and key set in volatile fields (`java.lang.LazyConstant` is a preview API outside the world) |
| `CLDRBaseLocaleDataMetaInfo` | the static initializer (parent locales and language aliases by `Locale.forLanguageTag`, which jrt's `Locale` has not) cut; the canonical zone IDs kept |

**The time-zone database.** `bin/jrt-convert` makes `lib/tzdb.dat` as
`make/modules/java.base/gendata/GendataTZDB.gmk` does (`TzdbZoneRulesCompiler` with
java.time.zone's `ZoneRules`, `ZoneOffsetTransition`, `ZoneOffsetTransitionRule` and `Ser`
copied into its package as `make/CopyInterimTZDB.gmk` copies them, on the generator JDK, over
`src/java.base/share/data/tzdata`, tzdata2026b) into `.tmp/jrt/data`, compares it byte for byte
with the image's `jdk/lib/tzdb.dat` (102,956 bytes, the same), and `bin/j2g --program` embeds it
(RD1's resource data; the path `lib/` is the image's, so that the data directory mirrors the
JDK image: module resources under their package, image files under `lib/`).

**java.util.TimeZone is jdk26u's.** jrt's own `TimeZone` and `sun.util.calendar.ZoneInfo`
(fixed offsets, region IDs as GMT) are replaced by jdk26u's `TimeZone`, `SimpleTimeZone`,
`ZoneInfo` and `ZoneInfoFile` (which reads the same `tzdb.dat`), with the `sun.util.calendar`
classes they compute with (`AbstractCalendar`, `BaseCalendar`, `CalendarDate`,
`CalendarSystem`, `CalendarUtils`, `Era`, `Gregorian`, `JulianCalendar`,
`ImmutableGregorianDate`) and `CRC32` (ZoneInfo's checksum; its two natives are jrt's over Go's
`hash/crc32`). jrt's own `GregorianCalendar` takes a `ZoneInfo`'s offsets as jdk26u's does
(`getOffsets` by the instant, `getOffsetsByWall` by the wall time), so a `Calendar` in
`Europe/Paris` has its DST, and gains `toZonedDateTime` and `from(ZonedDateTime)`. Two names had
to be dealt with: `sun.util.calendar.Era` collides with `java.time.chrono.Era` in Go (the rename
table: `Calendar_Era`), and the first **package-private pair across packages** j2g found
(J2G-SPEC §4.4, W4): `TimeZone.getOffsets(long, int[])` (package-private, java.util) and
`ZoneInfo.getOffsets(long, int[])` (public, sun.util.calendar), which Go would make an override.
The variant cuts `TimeZone`'s: only java.util's calendars call it (jdk26u's `GregorianCalendar`
and `JapaneseImperialCalendar`, not in the world; jrt's `GregorianCalendar` computes the same
from `getRawOffset` and `getOffset`), and `SimpleTimeZone` keeps its own, which nothing outside
java.util reaches. A member entry of the rename table (§4.4's cure) was not needed.

**The default zone and the clock come from the host.** `TimeZone.getDefault()` is jdk26u's
`setDefaultZone`: `user.timezone` (settable with `JAVA_TOOL_OPTIONS=-Duser.timezone=...`, as on
the JVM), else the natives `getSystemTimeZoneID` and `getSystemGMTOffsetID`, jrt's
(`timezone.ae`), which follow jdk26u's `TimeZone_md.c` on Linux: `TZ` (without a leading `:` or
`posix/`), else `/etc/localtime`'s symbolic link target after `zoneinfo/`, else the file of
`/usr/share/zoneinfo` with the same contents (`UTC` and `GMT` first, then the directory in
sorted order where the C code takes `readdir`'s, skipping hidden names, `ROC`, `posixrules`,
`localtime`); an ID Java does not know falls back to the host's offset now (Go's local time) as
`GMT+hh:mm`. The symbolic link is read through **`HostLinks`**, an optional interface of the
host (`Readlink`; B1a's `OSHost` implements it over `os.Readlink`); the files through `Host`,
which is unchanged. Checked against the JVM with `TZ` unset, `Europe/Paris`,
`:America/New_York`, `posix/Asia/Tokyo`, `Bogus/Zone`, `EST5EDT`, `UTC` and
`JAVA_TOOL_OPTIONS=-Duser.timezone=Asia/Kolkata`: the same zone, ID, property and names; jrt's
test `TestSystemTimeZoneID` covers the file cases over a host whose files are a temporary
directory's.

**java.util.Date in the default zone.** jrt's hand-written `Date` (decision 7) computed its
local fields and `toString` in GMT; with a real default zone that differed from the JVM on any
host not in GMT. Its deprecated field accessors, `getTimezoneOffset`, `toString` and the
deprecated local constructors now take the default zone through three hooks
(`DateZoneOffset`, `DateZoneOffsetByWall`, `DateZoneName`), which j2g sets (its support code)
to jrt's own Java `jdk.internal.jrt.DefaultZone` over the translated `TimeZone` (jrt's `Date`
cannot name it); jrt's own tests, without the hooks, keep GMT. `Date.UTC`, `toGMTString` and
`#inst`'s text stay GMT's. Checked against the JVM in GMT, `Europe/Paris`,
`America/New_York` and `Asia/Kolkata`: `toString`, `getHours`, `getTimezoneOffset`, a local
constructor in Paris's spring gap and `java.sql.Timestamp`'s `toString` (over `getYear` ...)
are the JVM's. `Date.from(Instant)` now wraps `toEpochMilli`'s overflow in an
`IllegalArgumentException`, as jdk26u's does (j2g's table entry).

**The locale data: java.base's CLDR data, generated as the JDK build generates it.**
`DateTimeFormatter`'s text (months, days, eras, AM/PM and day periods, quarters, field names),
its localized styles (`ofLocalizedDate`...) and skeletons (`ofLocalizedPattern`),
`WeekFields.of(Locale)`, and the zone names (`z`, `v`, `TimeZone.getDisplayName`,
`ZoneId.getDisplayName`, zone name
parsing) come from the JDK's locale providers, which read CLDR's data through resource bundles.
`bin/jrt-convert` runs `build.tools.cldrconverter.CLDRConverter` as
`make/modules/java.base/Gensrc.gmk` does (`-baselocales en-US -basemodule`, on
`make/data/cldr/common`, CLDR 48, on the generator JDK) and takes into the closure
`sun.text.resources.cldr.FormatData` and `FormatData_en`,
`sun.util.resources.cldr.TimeZoneNames`, `TimeZoneNames_en` and `CalendarData`,
`sun.util.cldr.CLDRBaseLocaleDataMetaInfo` and
`java.time.format.ZoneName`: **all 7 byte-identical to the JDK build's** `support/gensrc`
(compared with the other generated files, `generated.edn`). They are java.base's own locale
data, the root locale's and English's; the JDK's others are `jdk.localedata`'s.

The providers are jrt's own Java (`overlay/jdk/java.base/sun/util/locale/provider/`), in place
of jrt's hand-written Go `LocaleProviderAdapter`, `LocaleResources` and
`ResourceBundleBasedAdapter` (which Formatter's number patterns used; gone from `locale.ae`
and the manifest): `LocaleProviderAdapter` (one adapter, of type CLDR, every provider class and
locale), `LocaleResources` (a locale's bundles: `FormatData_en` then `FormatData` for the
English language, `FormatData` alone for the others; their lookups transcribed from jdk26u's),
`CalendarDataUtility` (`CalendarNameProviderImpl`'s keys and lookups, the week parameters by
region from `CalendarData` as `CLDRCalendarDataProviderImpl`), `TimeZoneNameUtility`
(`TimeZoneNameProviderImpl` and `CLDRTimeZoneNameProviderImpl`: the bundles' names, then the
names CLDR derives where it has none: parent locales, the canonical zone, a fixed zone's
generic name, the region format over the exemplar city, the GMT format; and
`TimeZoneNameGetter`'s alias search), `JavaTimeDateTimePatternImpl` (over jdk26u's
`JavaTimeDateTimePatternProvider` and `LocaleServiceProvider`, translated) and the marker
`ResourceBundleBasedAdapter`. `LocaleServiceProviderPool`'s lookup is emulated: a locale's
candidate locales (language_COUNTRY_variant, language_COUNTRY, language, root) that java.base's
CLDR adapter supports (the root locale, `en`, `en_US`, `en_US_POSIX`), the first answer wins.
The bundles need `java.util.ResourceBundle`: jrt's own, the lookups of a bundle and its parents
(`getObject`, `containsKey`, `keySet`, transcribed) without `getBundle` and its loading; jdk26u's
`ListResourceBundle`, `OpenListResourceBundle`, `TimeZoneNamesBundle`,
`ResourceBundleEnumeration` and `MissingResourceException` are translated. `MessageFormat`
(the CLDR date-time and region patterns) is a small subset in `LocaleResources`: quotes and
`{n}` of strings, all those patterns hold.

**Checked against the JDK before the Go build**: the providers compiled into a package of their
own and run on the JVM next to the JDK's (`.tmp/lh`, scratch): **0 differences in 6,677
lookups**: the 7 names of each of `TimeZone.getAvailableIDs()`' 632 zones in the root locale,
`en` and `en_US`, the java.time names of eras, months, days and AM/PM in every style (the
narrow months of `en`, whose duplicates make the JDK fall through to the root locale's
numbers, found the candidate iteration missing), the date-time patterns of every style pair,
the whole `FormatData` key set and values, the rules, the number patterns, 20 skeletons per
locale, the week parameters of 8 locales.

**Locale.** jrt's `Locale` gains `hasExtensions` (false), `stripExtensions`,
`getUnicodeLocaleType` (null, after the JDK's check of the key: java.time asks for `ca`, `nu`,
`rg`, `tz`, `fw`) and the JDK's other locale constants (`FRANCE`, `GERMANY`, `JAPAN`, ...);
`DecimalFormatSymbols.getAvailableLocales` (`DecimalStyle`). Other locales than English and the
root locale take the root locale's data, other English regions `en`'s (the JVM has
`jdk.localedata`: `Locale.FRANCE`'s `juin`, `en_GB`'s `pm`): a deviation, 3 oracle cases (TM4).
The week parameters are by region for every locale, as the JDK's.

## Found on the way (j2g)

- **Reflection reached stubs of unrooted overrides.** With `--program` the roots are every
  public member of every class the REPL can name (RD2 leaves out `sun.*` and `jdk.internal.*`),
  as direct entries: a REPL call of `TimeZone.observesDaylightTime` on a `ZoneInfo` found
  `ZoneInfo`'s override a stub ("j2g: not translated"), nothing in Java having called it
  virtually. A root instance method is now also a virtual call (`arbace/j2g/reach.ae`), so its
  overrides in every instantiated class are translated: on main's world 19 methods more
  (19,574 to 19,593).
- **Reachability indexed.** With about 20,000 roots as virtual calls the reachability pass,
  which matched each virtual call against every instantiated class and each new class against
  every virtual call, took 167 s (68 s before on main); virtual calls are now indexed by their
  receiver's type and instantiated classes by their supertypes: **3.6 s**, the same 21,511
  methods reached (this branch before its last merge of main; checked against the scan on the
  same input: the same translation but for
  the order of a few overloads in five classes' member tables, which follows the order bridges
  are added in).
- `SoftReference_Cast`, `WeakReference_Cast` (jrt): java.time's caches cast to `SoftReference`.

## Results

- **`bin/jrt-convert`**: 580 Java files (475 on main at `1addaf2`; JRT-SOURCES.md, "Time"), all
  converted; compiled from their Java forms to javac's class shapes: 576 identical and the 4
  known differences, 1,640 classes (deterministic: `--twice` gives the same sources, data and
  Java forms); the 26 generated sources byte-identical to the JDK build's (the 7 CLDR files
  among them), the 4 data files to its image (`tzdb.dat` among them).
- **`bin/j2g --program`**: 2,456 classes, 22,123 methods reached (main: 2,286 and 19,574), 389
  with missing parts; the operations of the new classes that name something outside the world
  are serialization's (`writeExternal`, `writeReplace`, `readObject`), `DateTimeFormatter.toFormat`
  (`java.text.Format`), `CalendarSystem.forName("japanese")`, and `DateTimeTextProvider`'s
  comparisons with `JapaneseChronology.INSTANCE`, which only a non-ISO chronology reaches.
- **The oracle**: the new forms `test/oracle/forms/time.ae` (273: local and zoned types, instants,
  durations, periods, zones and rules across DST, gaps and overlaps, offsets in 1890, 1950,
  2025 and 2040, formatters ISO, pattern letters, localized styles and skeletons, parsing with
  resolver styles and zone names, temporal fields, the ISO chronology, `TimeZone`, `Calendar`,
  `Date`, `Timestamp`, `TimeUnit`, `%t`) and `time_zones.ae` (57: every zone's 4 or 6 names in
  the US English and root locales, 632 zones), recorded on the JVM: **327 of 330** on Go, the 3
  others the locale deviation (TM4: `Locale.FRANCE` and `UK`), added to
  `test/oracle/known-go-amd64.edn`. The whole oracle on Go: 21,265 of 21,518 cases; the 253
  mismatches are the 11 known ones (8 before, these 3) and 242 cases of `defclass.ae` and
  `defclass_corpus.ae` that fail on main too (go-juc's build at main `70e6701` fails them
  alike: "proxy of arbace.asm.ClassVisitor is not in the Go build" loading
  `arbace.classes.native`; cf-repl's build passes them), not this branch's. Four forms printed
  a `Parsed` (`{InstantSeconds=..., OffsetSeconds=0}`): its fields are a `HashMap` keyed by
  enums, whose order follows their identity hashes, the JVM's not reproducible; they print the
  fields one by one instead.
- **Clojure's suite on Go**: 19,628 of 19,632 assertions (the 4 errors of `java.io`, expected),
  66 namespaces, test.generative 26 of 26, no regressions against `test/arbace-go-results.edn`
  (`reader`'s `#inst` tests: 7,796 of 7,796).
- **`bin/arbace-go --smoke`**: passes. **`bin/jrt test`**: passes on amd64 and on arm64 under
  `qemu-aarch64` (with `TestSystemTimeZoneID` and `TestCRC32`; `TestReflectAgainstJVM` needs
  `bin/jrt testdata` again, which `bin/jrt test` does only when `test/jrt` changed, for
  `Locale`'s and `DecimalFormatSymbols`' new members).
- **The host's zone** (above): the JVM's in 8 settings; **Date** in 4 zones: the JVM's.
- **Coverage** (`bin/jrt-coverage`, java.base's exported API): provided 7,745 of 17,546 members
  (44.1%; main at `1addaf2`: 6,297, 35.9%), 508 classes in Go (442); **`java.time` and its
  subpackages 1,353 of 1,565 (86.5%; was 25, 1.6%)**: `java.time`, `java.time.temporal`,
  `java.time.zone` 100%, `java.time.format` 139 of 141 (`toFormat`), `java.time.chrono` 182 of
  392 (the 12 classes of the cut chronologies).
- **Start** (amd64): `-e nil` 0.19-0.32 s; the first `ZonedDateTime` in a region zone (loading
  `tzdb.dat`) 0.19-0.21 s in all; a parse of a zone name (the prefix tree of all names) 0.28 s.

## Size

Measured against main at `1addaf2`, both built by `bin/arbace-go --build` (amd64, with the image
of prepared namespaces, which is unchanged: 5,949,856 to 5,949,858 bytes): **88,241,171 to
99,615,862 bytes (+11.37 MB, +12.9%)**. Of it, Go's symbols (`go tool nm -size`) +5.82 MB:
java.base's CLDR data, as the generated classes' code, 1.01 MB (`FormatData` 0.49,
`TimeZoneNames` 0.35, `ZoneName` 0.13, `CLDRBaseLocaleDataMetaInfo` 0.04); the translated
classes of java.time, `TimeZone`, `sun.util.calendar`, the providers and the bundles 0.94 MB;
function literals 2.00 MB and the member tables' initialization 0.84 MB (the reflection of
about 1,450 more public members the REPL can call); the evaluator's dynamic types (`Dyn` and the
17 `DynSub_C` of `arbace/lang`, which implement every interface of the world: java.time's
`Temporal`, `TemporalAccessor`, `ChronoLocalDate` ... now too) 1.00 MB; the rest is Go's tables
(line tables, type data). `tzdb.dat` adds 0.10 MB of data. The CLDR bundles as code are the
largest single part; kept as the JDK's sources (fidelity) rather than turned into resource data.

## Decisions

- The locale data are java.base's CLDR data, generated and translated (fidelity: the JDK's own
  data and lookups for the root and English locales, checked equal on 6,677 lookups), not
  hand-written English tables (consistent with jrt's root-locale `DecimalFormatSymbols`, but
  each name and pattern a chance to differ; zone names alone are thousands) nor a dump of the
  running JDK's answers (exact, but data made by running the JVM, not as the build makes them).
  The providers are transcribed rather than translated: jdk26u's adapter classes reach
  `LocaleServiceProviderPool`, `ResourceBundle.getBundle` with its controls and module loading,
  and the service loader.
- jdk26u's `TimeZone` translated (with `ZoneInfo`, `ZoneInfoFile`, `sun.util.calendar`) rather
  than jrt's own extended with region zones over `ZoneRules`: the JDK's semantics exactly
  (`ZoneInfo`'s raw offsets and DST savings, `toString`, `getAvailableIDs`, the old short IDs).
- The non-ISO chronologies cut (the task allowed it): the Japanese one needs
  `LocalGregorianCalendar` and its era properties, the Hijrah one its configuration resource; the
  Minguo and Thai Buddhist ones would be cheap but alone half a set.
- `Date` follows the default zone (hooks) rather than staying GMT: with the host's zone the JVM
  and the Go build would otherwise print different `toString`s.

## Amendments (accepted by the user 2026-10-10)

Numbered TM (time). All nine were accepted on 2026-10-10 and folded into J2G-SPEC (§16, "Time")
and JRT-SOURCES.md; each says where below.

- **TM1 (J2G-SPEC §4.1, the closed world; JRT-SOURCES.md)** `java.time` is in the world:
  `java.time`, `.temporal`, `.format`, `.zone` whole but the serialization proxies, `.chrono`
  with the ISO chronology alone (Hijrah, Japanese, Minguo, Thai Buddhist cut: `Chronology.of`
  of them is the JDK's unknown-chronology exception); `DateTimeFormatter.toFormat` throws
  (`java.text.Format` is outside); variants for `ZoneRulesProvider`, `TzdbZoneRulesProvider`,
  `AbstractChronology`, `ZoneOffset` (above). `Instant`'s variant and jrt's `TimeText` are gone. *Accepted 2026-10-10: J2G-SPEC §4.1.*
- **TM2 (J2G-SPEC §10.3, RD1; JRT-SOURCES.md, RD4)** The resource data include an image file,
  `lib/tzdb.dat`, made as `GendataTZDB.gmk` makes it and compared with the image's `jdk/lib`
  (a data file under `lib/` is the image's, the others the module's); `TzdbZoneRulesProvider`
  and `ZoneInfoFile` read it as the resource `/lib/tzdb.dat`. *Accepted 2026-10-10: J2G-SPEC §10.3.*
- **TM3 (JRT-SOURCES.md, RD4)** The generated sources include java.base's CLDR data, made by
  the JDK build's `CLDRConverter` with the build's arguments and compared byte for byte:
  `FormatData`, `FormatData_en`, `TimeZoneNames`, `TimeZoneNames_en`, `CalendarData`,
  `CLDRBaseLocaleDataMetaInfo` (its static initializer cut: parent locales and language
  aliases need `Locale.forLanguageTag`), `ZoneName`. *Accepted 2026-10-10: J2G-SPEC §4.1, JRT-SOURCES.md "Time".*
- **TM4 (J2G-SPEC §4.1, jrt's own Java, K1; §9.1, the manifest)** The locale providers are
  jrt's own Java over those bundles (`LocaleProviderAdapter`, `LocaleResources`,
  `CalendarDataUtility`, `TimeZoneNameUtility`, `JavaTimeDateTimePatternImpl`,
  `ResourceBundleBasedAdapter`; their lookups transcribed from jdk26u, LICENSE.md), with a jrt
  `java.util.ResourceBundle` without `getBundle`; jrt's hand-written `LocaleProviderAdapter`,
  `LocaleResources` and `ResourceBundleBasedAdapter` (Go) are removed. **The locale data are the
  root locale's and English's** (java.base's): another language takes the root locale's data,
  another English region `en`'s, where the JVM has `jdk.localedata`'s (a deviation; 3 oracle
  cases). The week parameters are by region for every locale. jrt's `Locale` answers
  `getUnicodeLocaleType` (null), `hasExtensions` (false), `stripExtensions`, and has the JDK's
  locale constants. *Accepted 2026-10-10: J2G-SPEC §4.1, §12 (R17).*
- **TM5 (J2G-SPEC §4.1)** `java.util.TimeZone` is jdk26u's (with `SimpleTimeZone`, `ZoneInfo`,
  `ZoneInfoFile`, `sun.util.calendar`, `CRC32`), replacing jrt's own fixed-offset `TimeZone` and
  `ZoneInfo`; jrt's `GregorianCalendar` takes a `ZoneInfo`'s offsets as the JDK's, and has
  `toZonedDateTime` and `from`; jrt's `Date` computes its local fields, `toString` and its local
  constructors in the default zone through hooks j2g sets to jrt's `jdk.internal.jrt.DefaultZone`. *Accepted 2026-10-10: J2G-SPEC §4.1.*
- **TM6 (J2G-SPEC §9.4, the host interface)** The default zone is the host's, as the JDK finds
  it on Linux (`TZ`, `/etc/localtime`; jrt's natives of `TimeZone`, after `TimeZone_md.c`),
  with a second optional interface of the host, `HostLinks` (`Readlink`), as `HostFS` is; the
  clock of `java.time.Clock` is the host's with its nanoseconds (`VM.getNanoTimeAdjustment`), so
  `Instant.now()` is no longer in milliseconds. *Accepted 2026-10-10: J2G-SPEC §9.4.*
- **TM7 (J2G-SPEC §4.4, the rename table; W4)** `sun.util.calendar.Era` is `Calendar_Era` in
  Go; the first package-private pair across packages j2g found, `TimeZone.getOffsets(long,
  int[])` and `ZoneInfo`'s public one, is resolved by a variant that cuts `TimeZone`'s (nothing
  in the world calls it on a `TimeZone`) instead of a member entry in the rename table, which
  W4 foresaw and j2g has no mechanism for (a renamed method would need its callers' and
  overrides' names to follow). *Accepted 2026-10-10: J2G-SPEC §4.4.*
- **TM8 (J2G-SPEC §10.6, the REPL's world; P2, RD2)** A root instance method is a virtual call
  too: its overrides in every instantiated class are translated, those of classes the REPL
  cannot name (RD2's) included, so that reflection on their instances does not reach a stub.
  Reachability indexes virtual calls by receiver type (167 s to 3.6 s with the roots as virtual
  calls; 68 s on main before). *Accepted 2026-10-10: J2G-SPEC §10.6.*
- **TM9 (`bin/jrt-convert`'s shape check)** In the overlay chunk the checker takes jrt's own
  classes from their sources (`FROM_SOURCE`), not the running JDK's of the same names. *Accepted 2026-10-10: JRT-SOURCES.md "Time".*

## Sources

https://github.com/openjdk/jdk26u at `baf63fb`: `src/java.base/share/classes/java/time/`
(the files JRT-SOURCES.md, "Time", lists); `java/util/TimeZone.java`, `SimpleTimeZone.java`,
`ListResourceBundle.java`, `MissingResourceException.java`, `ResourceBundle.java` (transcribed
in part), `zip/CRC32.java`, `zip/Checksum.java`, `spi/LocaleServiceProvider.java`;
`sun/util/calendar/` (the files listed); `sun/util/ResourceBundleEnumeration.java`,
`sun/util/resources/OpenListResourceBundle.java`, `TimeZoneNamesBundle.java`;
`sun/util/locale/provider/LocaleDataMetaInfo.java`, `sun/text/spi/JavaTimeDateTimePatternProvider.java`;
transcribed in part: `sun/util/locale/provider/LocaleProviderAdapter.java`,
`LocaleResources.java`, `CalendarDataUtility.java`, `CalendarNameProviderImpl.java`,
`TimeZoneNameUtility.java`, `TimeZoneNameProviderImpl.java`, `JavaTimeDateTimePatternImpl.java`,
`sun/util/cldr/CLDRCalendarDataProviderImpl.java`, `CLDRTimeZoneNameProviderImpl.java`,
`CLDRLocaleProviderAdapter.java`; followed in Go: `src/java.base/unix/native/libjava/TimeZone_md.c`;
`jdk/internal/util/DateTimeHelper.java`, `java/text/ParsePosition.java`, `java/io/DataInput.java`,
`StreamCorruptedException.java`, `InvalidObjectException.java`;
`make/modules/java.base/gendata/GendataTZDB.gmk`, `make/CopyInterimTZDB.gmk`,
`make/jdk/src/classes/build/tools/tzdb/`, `src/java.base/share/data/tzdata/`;
`make/modules/java.base/Gensrc.gmk` (GensrcCLDR), `make/ToolsJdk.gmk`, `make/CompileToolsJdk.gmk`,
`make/jdk/src/classes/build/tools/cldrconverter/`, `make/data/cldr/common/`,
`src/java.base/share/classes/java/time/format/ZoneName.java.template`;
`src/java.base/share/legal/cldr.md`. The JDK build's outputs compared against:
`build/linux-x86_64-server-release/support/gensrc/java.base/` and `jdk/lib/tzdb.dat`.

# Concurrency: the rest of java.util.concurrent

The user's decision of 2026-10-10 (branch `go-juc`): the rest of `java.util.concurrent` in the Go
build, as far as is sound, with j2g compiling `VarHandle`s; and the end of a program whose
agents were never shut down. Before, the Go build had 29 of the package's 81 API classes
(JAVA-BASE.md): `ConcurrentHashMap`, the array and linked blocking queues, `CyclicBarrier`,
`CountedCompleter` translated, and jrt's hand-written executors, `FutureTask`, `ForkJoinPool`,
latches, semaphores, locks and four atomics.

## What was done

**j2g compiles `VarHandle`s statically** (J2G-SPEC §8.5, amendment JC1; `arbace/j2g/vh.ae`).
JDK 26's concurrent classes make their handles once, in static initializers, into `static final`
fields (`MethodHandles.lookup().findVarHandle(C.class, "f", T.class)`,
`MhUtil.findVarHandle`, `MethodHandles.arrayElementVarHandle(T[].class)`), and only call access
modes on those fields. j2g reads the initializers into a table of constant handles (37 in the
world first, on 33 fields), drops their stores and lookups (`java.lang.invoke` stays outside the
world), and translates each access-mode call on a constant handle into the atomic operation on
the field or array element; the fields a handle names get the volatile representation (§8.2)
whether Java declares them volatile or not, so plain accesses to them are atomic too
(`ConcurrentSkipListMap`'s `Node.next` and `val` are plain fields written by handles). The
operations j2g cannot write as the atomic types' own methods are jrt's (`varhandle.ae`:
`VhCmpXchg*`, `VhGetAndAdd*`, `VhGetAndXor*`, the boolean bitwise modes, and the `int[]`,
`long[]` and reference array elements, the last under `Unsafe`'s striped locks). The generated
code is what one would write by hand: `NEXT.compareAndSet(p, null, newNode)` is
`(.CompareAndSwap (.-F_next p) nil newNode)` on an `atomic.Pointer[ConcurrentLinkedQueue_Node]`.

**Translated from jdk26u** (JRT-SOURCES.md, `concurrent-sources` in `test/jrt/jrt_sources.ae`):
`ConcurrentLinkedQueue`, `ConcurrentLinkedDeque`, `ConcurrentSkipListMap`,
`ConcurrentSkipListSet`, `CopyOnWriteArrayList`, `CopyOnWriteArraySet`, `LinkedBlockingDeque`,
`PriorityBlockingQueue`, `DelayQueue`, `SynchronousQueue`, `LinkedTransferQueue`, `Exchanger`,
`Phaser`, `CompletableFuture`, `RecursiveAction`, `Flow` and `SubmissionPublisher`,
`ThreadPoolExecutor`, `ScheduledThreadPoolExecutor`,
`AbstractExecutorService`, `FutureTask`, `Executors`, `ExecutorCompletionService`,
`ThreadLocalRandom` (with `RandomSupport`), `AtomicReferenceArray`, `AtomicIntegerArray`,
`AtomicLongArray`, `Striped64`, `LongAdder`, `DoubleAdder`, `LongAccumulator`,
`DoubleAccumulator`, `AtomicStampedReference`, `AtomicMarkableReference`, `StampedLock`,
`AbstractQueuedSynchronizer` (`ThreadPoolExecutor`'s workers), `AbstractQueuedLongSynchronizer`,
`AbstractOwnableSynchronizer`, and the interfaces they implement (`BlockingDeque`, `TransferQueue`, `ConcurrentNavigableMap`,
`Delayed`, `CompletionStage`, `RunnableFuture`, `ScheduledExecutorService`, `ScheduledFuture`,
`RunnableScheduledFuture`, `RejectedExecutionHandler`, `CompletionService`, `ReadWriteLock`),
`CompletionException`, and of `java.util` `PriorityQueue` (`DelayQueue`'s) and `SortedSet`
(`ConcurrentSkipListSet`'s views; both also on `java.util`'s list of gaps, JAVA-BASE.md).

**jrt's hand-written executors and `FutureTask` are gone** (JC5): `Executors`,
`ThreadPoolExecutor`, `ScheduledThreadPoolExecutor` and `FutureTask` are the JDK's, so
`shutdownNow`, `invokeAll`, `invokeAny`, the pool's sizes and counters, rejection policies and
scheduled tasks behave as on the JVM, and Arbace's agents run on the JDK's pools.
`ExecutorService` is translated too, all its methods with it: jrt keeps a stand-in of it
(`standin_executor.ae`) for its own build, and its `ForkJoinPool` implements the translated
interface, the methods jrt cannot name (`shutdownNow`, `invokeAll`, `invokeAny`: their types are
`List` and `Collection`) given by j2g as Go methods calling jrt's own Java
`jdk.internal.jrt.ForkJoinPools` (`j2g_support`, `out/fjp-support-forms`). jrt keeps the other
interfaces (`Executor`, `Future` with JDK 19's `resultNow`, `exceptionNow`, `state` and the enum
`Future.State`, `ThreadFactory`). jrt's own
Java for what jdk26u's code reaches beyond the world: `jdk.internal.vm.SharedThreadContainer`
(`ThreadPoolExecutor`'s container: starts threads, keeps nothing),
`jdk.internal.jrt.ThreadPerTaskExecutor` (`newThreadPerTaskExecutor`,
`newVirtualThreadPerTaskExecutor`: jdk26u's is a thread container), `jdk.internal.jrt.Delays`
(`CompletableFuture`'s delays), `java.util.concurrent.ThreadLocalRandomProbes` (`Striped64`'s
probe). Variants (`overlay/jdk/variants/`): `Executors` (the thread-per-task executor,
`newWorkStealingPool` over jrt's `ForkJoinPool(int)`, `DefaultThreadFactory` without
`ThreadGroup`, `AutoShutdownDelegatedExecutorService` without its `Cleaner`), `CompletableFuture`
(`orTimeout`, `completeOnTimeout`, `delayedExecutor` through `Delays`),
`AbstractQueuedSynchronizer$Node`, `AbstractQueuedLongSynchronizer`'s and `StampedLock`'s nodes
and `AbstractOwnableSynchronizer` (the waiter and the owner volatile, JC6), `LinkedTransferQueue`
(a node's waiter volatile) and `SubmissionPublisher` (the fields other threads read without a
lock volatile), `Striped64` (the probe without `SharedSecrets`), `ThreadLocalRandom` and
`ForkJoinWorkerThread` (no offsets of the thread-local maps, which are jrt's Go maps: without it
`ForkJoinWorkerThread` failed to initialize, and with it every wait of `LinkedTransferQueue` and
`SynchronousQueue`, which ask its static `hasKnownQueuedWork`).

**`ThreadLocalRandom` translated** (JC4): jrt's `Thread` has the JDK's fields
`F_threadLocalRandomSeed`, `F_threadLocalRandomProbe` and `F_threadLocalRandomSecondarySeed`
and registers its Go type for `Unsafe.objectFieldOffset`, so the JDK's class reads and writes
them as on the JVM; jrt's hand-written probes are gone. `ThreadLocalRandom.current()`, its
bounded and stream methods (`RandomSupport`) work.

**jrt's additions**: `ForkJoinPool` is an `ExecutorService` (`execute(Runnable)`, the three
`submit`s, `isTerminated`, `awaitTermination`, `close`, `isQuiescent`), with
`ForkJoinPool.ManagedBlocker`, `managedBlock` and the package-private `asyncCommonPool`
(`CompletableFuture`'s default executor), and `ForkJoinTask`'s tags (`getForkJoinTaskTag`,
`setForkJoinTaskTag`, `compareAndSetForkJoinTaskTag`: `CompletableFuture`'s claims) (JC7);
`LockSupport` keeps the blocker (`getBlocker`, `setCurrentBlocker`, `parkUntil(Object, long)`) and
has a class object (the REPL knew it as a name only); `Thread.getState` with `Thread.State`
(`ThreadPoolExecutor.addWorker` checks it; jrt tells `NEW`, `RUNNABLE` and `TERMINATED` only) and
`Thread.Builder` (`Executors.newVirtualThreadPerTaskExecutor` calls `factory()` on it) (JC8);
`Unsafe` has `weakCompareAndSetReference`, `getAndBitwiseAndInt`, `putIntOpaque`,
`getLongOpaque`, `storeStoreFence`, `park` and `unpark` (`AbstractQueuedSynchronizer`,
`StampedLock`).

**A program that never shuts its agents down** (JC9). Agents' `send` runs on a fixed pool whose
workers, non-daemon threads, wait forever for tasks; without `shutdown-agents` the JVM waits
for them forever after main, and the Go build waited too, until Go's run time found every
goroutine asleep and ended the process with "fatal error: all goroutines are asleep -
deadlock!" (exit status 2). `send-off` and `future` run on a cached pool whose idle workers end
after 60 s, after which the JVM and the Go build both exit normally. `jrt.RunMain` now starts,
once, a goroutine waiting on an hourly ticker: Go's deadlock check never fires while a timer is
pending, so a Go program whose threads all wait forever waits forever, as the JVM does.

**Found on the way** (JC2): a `switch` over an enum whose class is outside the closed world
(`FutureTask.resultNow` switching on `Future.State` before jrt had it) made Go that does not
build (`NN(J2g_Missing[any](...)).F_ordinal`); j2g now switches on an operation-level stub
(`J2g_Missing[int32]`), keeping the arms for Go's flow analysis, as for any operation outside
the world (J2G-SPEC §4.1, §7.8).

## Decisions

- **Handles compiled, not interpreted.** A `VarHandle` could be a jrt object over `Unsafe`'s
  field table, its access modes called with boxed arguments; j2g compiles them instead, since
  the JDK makes every handle a constant of a static initializer: no boxing, no table lookup, the
  same code one would write in Go, and the fields' Go types tell the operations. Handles that
  are not such constants stay operation-level stubs (none in the translated classes).
- **Plain fields a handle names are volatile in Go.** The JDK mixes plain reads with handle
  writes (`ConcurrentSkipListMap`); in Go a two-word interface read racing with a write tears
  (J2G-SPEC §8.3). Making them atomic is stronger than Java and costs a `Volatile` box per store
  of an interface-typed field; the alternative, per-class variants, would have changed jdk26u's
  code by hand in a dozen classes.
- **The executors translated, jrt's dropped.** jdk26u's `ThreadPoolExecutor`,
  `ScheduledThreadPoolExecutor`, `FutureTask`, `Executors` and `ExecutorService` replace jrt's
  hand-written pools (6 of `ThreadPoolExecutor`'s 38 members, no `shutdownNow`, `invokeAll`,
  scheduling): the JDK's semantics, by the user's preference for translation. Their cost is
  `AbstractQueuedSynchronizer` translated (the workers' locks), which J2G-SPEC §8.4 had measured
  and not taken for jrt's locks; it is taken here with its waiter and owner volatile (JC6), and
  jrt's `ReentrantLock`, `ReentrantReadWriteLock`, `Semaphore` and `CountDownLatch` stay
  hand-written: Arbace's runtime takes `ReentrantLock` on every `LazySeq` and `Delay`, and the
  JDK's would allocate a `Volatile` box for its owner on every acquisition.
- **`ForkJoinPool` stays jrt's** (J2G-SPEC §8.4, S5): jdk26u's is work stealing over `Unsafe`
  and the VM's thread internals (4,400 lines); jrt's gains the `ExecutorService` API,
  `managedBlock` and the tags `CompletableFuture` uses (JC7), and `CompletableFuture`'s delays run
  on threads of their own (`Delays`) instead of the pool's `DelayScheduler`.
- **`ThreadLocalRandom` translated over the Thread's fields** (JC4) rather than hand-written: its
  bounded and stream methods are `RandomSupport`'s, plain Java.
- **Main's end waits forever when its threads do** (JC9), as the JVM: hanging is the JVM's
  answer to a program whose non-daemon threads never end (`send` without `shutdown-agents`), and
  a crash with Go's goroutine dump was the Go build's own. The keep-alive ticker is started by
  `RunMain` only, so jrt's Go tests still see Go's deadlock check.
- **The field updaters check their caller's access** (jvm-resources-1224): `newUpdater`'s caller is the program's nearest
  frame (`Invokers.programCaller`, by the stack jrt's frames show, compiled and interpreted), its access the JDK's
  `ReflectUtil.ensureMemberAccess`. `MethodHandles.lookup()` reached through a method handle or `Method.invoke` gives the
  lookup of that same caller, where it gave the public one; `findStatic` and `unreflect` of `lookup` bind the lookup's class.
- **Not done** (then; done since): the field updaters (`AtomicIntegerFieldUpdater` and its kin: reflection on a
  class's declared fields and `Unsafe.objectFieldOffset(Field)`; Clojure code reaches them only
  with a Java class of its own, whose fields on Go are a `deftype`'s or a `defclass`'s at the
  REPL, which have no Go struct fields); `StructuredTaskScope` (a preview API over
  `ScopedValue`); `Thread.getState`'s `BLOCKED`, `WAITING` and `TIMED_WAITING` (jrt does not
  track them); `newSingleThreadExecutor`'s shutdown when it becomes unreachable (the JDK's
  `Cleaner`); `ForkJoinPool`'s work stealing, `ForkJoinWorkerThread`s and its other 130 members.

## Results

On the branch `go-juc` after merging main (2026-10-10), amd64:

| check | result |
|---|---|
| `bin/jrt-convert` | 532 files, all compiled to javac's class shapes (528 identical, the 4 known differences) |
| `bin/j2g --program` | 2,479 classes, 21,973 methods reached; 45 constant `VarHandle`s on 40 fields |
| `bin/j2g-check -- --program` (amd64) | 9,022 of 9,022 steps; the new fixture `FxVarHandles` (every access mode on fields and array elements, fences, the arrays' exceptions, contention) 12 of 12 |
| `bin/jrt test` (amd64, `--race`, arm64 under `qemu-aarch64`) | pass; new: `TestVarHandles`, `TestForkJoinExecutorService`, `TestLockSupportBlocker` |
| the oracle's new `forms/concurrency.ae`, 247 cases | the JVM 247 of 247 (recorded twice, identical); Go 247 of 247 |
| `bin/oracle check ... --expected test/oracle/known-go-amd64.edn` | 21,430 of 21,435; the 3 `nextProbablePrime` cases now pass (`ThreadLocalRandom`) and leave the reference, the 5 others as known |
| Clojure's suite on Go | 19,628 of 19,632 assertions, 0 failures, 4 errors, as main; test.generative 26 specs, 0 failures; no regressions |
| `bin/arbace-go --smoke` | pass, with the three new checks of main's end |
| size, amd64 | 95.66 MB against main's 88.25 MB (main at `70e6701`): +7.4 MB |

Coverage (`bin/jrt-coverage`, JAVA-BASE.md's measure, on `go-juc`; before: main after `jbase`;
JAVA-BASE.md's later measurements count 1,107 (92.3%) for the package and 1,536 (89.4%) for the
family, `locks` with 68 hand-written members):

| | classes in Go | members provided | before |
|---|---:|---:|---:|
| `java.util.concurrent` | 72 of 81 | 1,104 of 1,199 (92.1%) | 29 of 81, 325 (27.1%) |
| `java.util.concurrent.atomic` | 13 of 16 | 259 of 319 (81.2%) | 4, 108 (33.9%) |
| `java.util.concurrent.locks` | 14 of 14 | 170 of 201 (84.6%) | 8, 65 (32.3%) |
| the family together | 99 of 111 | 1,533 of 1,719 (89.2%) | 41, 498 (29.0%) |

What is left of the family: the field updaters, `StructuredTaskScope` and its kin, and
`ForkJoinPool`'s members beyond jrt's (its work-stealing internals, `ForkJoinWorkerThreadFactory`).

## Amendments (JC)

All accepted by the user 2026-10-10 and folded where they belong (J2G-SPEC §16, "Concurrency"):

- **JC1 (J2G-SPEC §8.5, new) VarHandles compiled statically**: constant handles read from
  static initializers, access modes as atomic operations on the field or element, fields named
  by a handle volatile in Go, fences, `MethodHandles.lookup()` a `nil`; `arbace.j2g.vh`, jrt's
  `varhandle.ae`. *Accepted 2026-10-10, folded into J2G-SPEC §8.5.*
- **JC2 (J2G-SPEC §7.8) A `switch` over an enum outside the closed world** switches on an
  operation-level stub (above). *Accepted 2026-10-10, folded into J2G-SPEC §7.8.*
- **JC3 (JRT-SOURCES.md, the closure) The concurrent classes**: `concurrent-sources` in
  `test/jrt/jrt_sources.ae` (the list above, with `PriorityQueue`, `SortedSet` and
  `RandomSupport`), jrt's own Java `ThreadPerTaskExecutor`, `Delays`, `ForkJoinPools`,
  `ThreadLocalRandomProbes` and `jdk.internal.vm.SharedThreadContainer`, and the variants above. *Accepted 2026-10-10, folded into JRT-SOURCES.md ("The closure as grown").*
- **JC4 (J2G-SPEC §8.4, §9.2) `ThreadLocalRandom` translated**: jrt's `Thread` has the JDK's
  three random fields as `F_` fields and registers its Go type for `Unsafe.objectFieldOffset`;
  jrt's hand-written probes go. *Accepted 2026-10-10, folded into J2G-SPEC §8.4 (the translated
  `ThreadLocalRandom`) and §9.2 (`Thread`'s `F_` fields and their offsets).*
- **JC5 (J2G-SPEC §8.4) The executors translated**: jrt's hand-written pools, `FutureTask` and
  `Executors` go; `ExecutorService` is translated over a stand-in (J2G-SPEC §4.3), and j2g gives
  jrt's `ForkJoinPool` its `shutdownNow`, `invokeAll`, `invokeAny` through jrt's Java
  (`out/fjp-support-forms`, §11). *Accepted 2026-10-10, folded into J2G-SPEC §8.4.*
- **JC6 (J2G-SPEC §8.3, §8.4) `AbstractQueuedSynchronizer` translated**, its
  `AbstractQueuedLongSynchronizer` too, with `Node.waiter` and
  `AbstractOwnableSynchronizer.exclusiveOwnerThread` volatile by variants (§8.3's cure for a
  two-word field read by other threads); this revises §8.4's "measured and not taken" for the
  executors' workers, while jrt's locks stay hand-written. *Accepted 2026-10-10, folded into J2G-SPEC §8.4.*
- **JC7 (J2G-SPEC §8.4, the fork-join pool) jrt's `ForkJoinPool` an `ExecutorService`**, with
  `ManagedBlocker`, `managedBlock`, `asyncCommonPool`, `isQuiescent`, termination, and
  `ForkJoinTask`'s tags; `CompletableFuture`'s delays on jrt's `Delays`. *Accepted 2026-10-10, folded into J2G-SPEC §8.4.*
- **JC8 (J2G-SPEC §11, jrt's API) Additions to jrt's hand-written classes**: `Thread.State` and
  `getState` (three of its six states), `Thread.Builder`, `Future.State` and `Future`'s JDK 19
  defaults, `LockSupport`'s blockers and class object, `Unsafe`'s `weakCompareAndSetReference`,
  `getAndBitwiseAndInt`, `putIntOpaque`, `getLongOpaque`, `storeStoreFence`, `park`, `unpark`,
  and the casts of the new types. *Accepted 2026-10-10, folded into J2G-SPEC §11 ("Additions to
  jrt's hand-written classes for `java.util.concurrent`"); J2G-SPEC §16 refers to it.*
- **JC9 (J2G-SPEC §8.4, `RunMain`) No Go deadlock crash at main's end**: `RunMain` keeps a
  ticker pending for the program's life, so a program whose threads all wait forever waits, as
  on the JVM; `bin/arbace-go --smoke` checks main's end (a non-daemon thread outliving main,
  agents without and with `shutdown-agents`). *Accepted 2026-10-10, folded into J2G-SPEC §8.4 (`RunMain`).*
- **JC10 (`bin/arbace-go`) The gate's key** includes `test/jrt/jrt_sources.ae`, which says
  what the executable is built from (it changes the conversion, but the key did not see it). *Accepted 2026-10-10, it stays here, `bin/arbace-go` holds it.*

# Size: trimming the executable

Branch `gosize` (2026-10-10, the user's request before the freeze): where the Go executable's
107 MB went (amd64, main at `d97e0f9`, go-juc merged), and what was cut without changing
behaviour. Measured with `go tool nm -size` (the symbols by package, class and kind), `readelf
-S` (the sections) and the build's own outputs.

## Where it went (main at `d97e0f9`, 107,070,549 bytes)

| section | MB | what |
|---|---:|---|
| `.text` | 34.2 | code: the translated classes 10.8, the 18 `DynSub_C` types' methods 9.1, the member tables' construction at initialization 5.0 and their per-member closures 4.5, jrt's own and Go's std |
| `.gopclntab` | 29.0 | Go's function table (names, line and stack tables): about 200 bytes and a name per function, 127,000 functions |
| `.debug_*` | 16.6 | DWARF |
| `.symtab`, `.strtab` | 10.5 | the ELF symbol table |
| `.rodata` | 10.1 | the image of prepared namespaces 6.0, the embedded sources and data 1.7, constants |
| `.go.type`, `.go.func`, data | 6.7 | type descriptors, function data |

(`.noptrbss`, 33.6 MB of zeros in std's crypto tables, takes no space in the file.)

## What was cut

| item | amendment | bytes saved |
|---|---|---:|
| the `DynSub_C` types take the interfaces' methods from an embedded `dynCore` | SZ4 | 11.3 MB (measured alone on main at `a5ace08`: 99,635,531 to 88,353,780) |
| member tables as data, decoded at their first use, one dispatch function per class and kind | SZ3 | about 9.2 MB (the rest of the 21.7 MB with symbols, below) |
| embedded resources zlib-compressed when a quarter smaller | SZ2 | 1.15 MB (1,744,745 to 593,404 bytes of resources) |
| the executables linked without the symbol table and DWARF (`-ldflags=-s -w`) | SZ1 | 23.5 MB (85,398,138 with them, 61,898,912 without) |
| **all** | | **107,070,549 to 61,898,912 bytes (-45.2 MB, -42%)** |

With the symbols kept (`ARBACE_GO_SYMBOLS=1`) the program is 85,398,138 bytes, 21.7 MB less than
main: `.text` 34.2 to 20.7 MB (the `DynSub_C` methods 9.1 to 0.6, the tables' initialization 5.0
to 1.6 and closures 4.5 to 0.3, against 2.8 of dispatch functions), `.gopclntab` 29.0 to 25.9,
DWARF 16.6 to 13.6, `.rodata` 10.1 to 8.8.

**SZ4: `Dyn` and `dynCore`.** Every interface method of the world was a Go method of `Dyn` and,
again, of each of the 18 `DynSub_C` (the proxies' and the Java forms' superclasses): about
1,300 methods each, 21,600 in all. They are now methods of one struct, `dynCore` (`D`, `F`, and
`Self`, the object around it), which `Dyn` and every `DynSub_C` embed; Go's promotion gives them
the methods. A core method passes `Self` (the `Dyn` or `DynSub_C`) to the slot's fn, to an
interface's default method (asserted to the interface) and to `AbstractMethodError`'s text, as
the methods on `Dyn` passed the object. A `DynSub_C` defines itself Object's methods, its class's
virtual methods and the core's methods whose names its class's struct has too (its interfaces'
markers, its ancestors' methods: Go would find them ambiguous); its slots are `Dyn`'s, then its
class's own methods, so that the core's slot indexes hold for it. Go generates a small wrapper
per promoted method (23,400, 0.6 MB).

**SZ3: member tables as data.** j2g wrote each class's public members as a `MethodInfo`,
`CtorInfo` and `FieldInfo` literal with a closure, built by the class's `init` at the program's
start: 22,600 closures and 5 MB of initialization code. Now each class has a `MemberTable`
(`jrt/members.ae`): its members as lines of text ("M1 getHours ()I", the descriptors with
binary names), and per kind one dispatch function, a switch over the member's index
(`C_invoke`, `C_new`, `C_get`, `C_set`); jrt decodes the table into the `ClassInfo`'s `Methods`,
`Ctors` and `Fields` the first time reflection reads them (`EnsureMembers`, once), resolving the
descriptors' classes by name (jrt's registry) and making each member's function a closure over
the dispatch function and its index. Members that do not exist in Go (`m`, `c`) and the cut
classes' (`MemberTable.Cut`; `f`, a field that is not a constant) throw the same
`UnsupportedOperationException`s as before, made by jrt. The tables' order, names, modifiers
and behaviour are unchanged; only their construction moved from the start to the first use.

**SZ2: compressed resources.** j2g writes an embedded resource as `P.z` (zlib) when that is at
least a quarter smaller (the namespaces' sources, `generics.edn`, `tzdb.dat`, ICU's data; not
`uniName.dat`, already deflated), and jrt's `OSHost.Resource` inflates `P.z` when asked for `P`.
The compressor was the JDK's `Deflater` (zlib's C code, level 9) while j2g ran on the JVM; since
standalone S3 it is j2g's own `arbace/j2g/zlib.ae`, a DEFLATE writer in Arbace that writes the
same bytes on every host (0.5-0.7% larger than zlib's level 9; amendment SA21,
doc/STANDALONE-NOTES.md), read by jrt's inflater (Go's `compress/zlib`) as before.
The image step takes the embedded namespaces from a list j2g writes (`prog/namespaces.txt`)
instead of reading the sources.

**SZ1: no symbol table or DWARF.** `bin/arbace-go` links the executables with `-ldflags=-s -w`.
Go's own function table (`.gopclntab`) stays: panics' traces, jrt's Java stack traces
(`runtime.CallersFrames`) and profiles read it, and they are unchanged (checked: the same traces
of an uncaught `ArithmeticException` and of `printStackTrace`). What goes is for debuggers and
`go tool nm`; `ARBACE_GO_SYMBOLS=1 bin/arbace-go --build` keeps them.

## Checks

On the program with all four (amd64, main at `d97e0f9` merged): the whole Go oracle with
`--expected test/oracle/known-go-amd64.edn` as recorded (21,792 of 21,800, the 8 known
mismatches); `bin/arbace-go`'s smoke test; Clojure's suite on Go without regressions against
`test/arbace-go-results.edn`; `bin/jrt test` on amd64 and on arm64 (qemu), `bin/jrt testdata`
unchanged. The start (`-e nil`) is unchanged, 0.20 to 0.21 s, and the resident memory after it
slightly lower (158 MB, 162 before), the member tables no longer built at the start.

## Not done, and why

- **The image of prepared namespaces** (6.0 MB): zlib makes it 1.7 MB, but Go inflates it in
  about 40 ms, a fifth of the start (0.21 s), and a load needs most of it (core). Not taken; a
  per-namespace compression loaded on demand would cost less, core still the most.
- **The REPL's roots** (every public member of every class the REPL can name): fewer roots would
  cut translated code, but members Clojure code can call would become stubs. Kept.
- **Go's function table** (25.9 MB with 104,000 functions): it shrinks only with fewer
  functions; the largest remaining groups are the translated code itself and the `DynSub_C`
  wrappers that Go needs for the types' method sets.
- **CLDR's bundles as code** (`FormatData`, `TimeZoneNames`, `ZoneName`: 1.0 MB of code): arrays
  of string literals compile to one store per element; an j2g helper building such arrays from
  one string would save perhaps half, at the cost of a special case in j2g. Not done.
- **jrt's hand-written classes' tables** (`reflect_tables.ae`, 0.4 MB): could use the
  `MemberTable` too (`test/jrt/tables.ae`); small.

## Amendments (SZ): accepted by the user 2026-10-10, folded into J2G-SPEC §16 ("Size")

Numbered SZ (size); no other series uses SZ.

- **SZ1 (BUILD.md, `bin/arbace-go`; J2G-SPEC §10.6)** The executables are linked without the
  symbol table and DWARF (`-ldflags=-s -w`); Go's function table stays, so traces and profiles
  are unchanged; `ARBACE_GO_SYMBOLS=1` keeps them.
- **SZ2 (J2G-SPEC §10.3, RD1)** An embedded resource is stored zlib-compressed as `P.z` when that
  saves a quarter, and the host's `Resource` inflates it; `bin/arbace-go`'s image step takes the
  namespaces from j2g's `namespaces.txt`. (The compressor: the JDK's `Deflater` until standalone
  S3, then `arbace/j2g/zlib.ae`, SA21.)
- **SZ3 (J2G-SPEC §5.11, the member tables; R12)** A translated or cut class's member table is a
  `MemberTable`: its members as text and one dispatch function per kind, decoded into the
  `ClassInfo`'s slices at reflection's first use (`jrt.EnsureMembers`); absent and cut members
  throw as before, their functions made by jrt.
- **SZ4 (J2G-SPEC §5.12, `Dyn`; E4, X1)** `Dyn` and the `DynSub_C` types embed a `dynCore` (`D`,
  `F`, `Self`) that has the interfaces' methods; a `DynSub_C` defines only Object's methods, its
  class's and those whose names its class's struct shares, and its slots begin with `Dyn`'s.

# Processes

Branch `goproc` (2026-10-10, the user's decision of that day, reversing D6 for processes):
`java.lang.ProcessBuilder` (with `Redirect`, the environment, the directory, `inheritIO`,
`redirectErrorStream`, `startPipeline`), `Process`, `ProcessHandle` and `Runtime.exec` in the Go
build, over a new optional host interface `HostProc`; `arbace.java.shell` and
`arbace.java.process` embedded. Sources: JRT-SOURCES.md, "Processes"; licences: LICENSE.md.

## Translated, hand-written, and why

**jdk26u's Java translated, the fork and exec jrt's over the host.** As for sockets and files:
`Process`, `ProcessBuilder` (and `Redirect`, `Redirect.Type`, `NullInputStream`,
`NullOutputStream`, `RedirectPipeImpl`), `ProcessHandle`, `ProcessHandle.Info` and
`ProcessHandleImpl` of `src/java.base/share/classes/java/lang`, and `ProcessImpl` and
`ProcessEnvironment` of `src/java.base/unix/classes/java/lang` (KIND `unix`, amendment FS1) are
translated as they are, so that the JVM's behaviour where Java decides it is kept: the redirect
checks and their texts, `Cannot run program "p" (in directory "d"): ...`, the environment map's
validation (`Invalid environment variable name: ...`), the exit-status bookkeeping of
`ProcessImpl` (its lock and condition, `waitFor` with a timeout, `exitValue`'s `process hasn't
exited`, `toString`), the pipe streams that drain what a child left when it ends
(`ProcessPipeInputStream.processExited`), the reaper threads and `CompletableFuture`s of
`ProcessHandleImpl.completion`, `onExit`, `startPipeline`'s chaining. The seams are the natives:
`ProcessImpl.forkAndExec` (the JDK's `posix_spawn` of `jspawnhelper`), `ProcessHandleImpl`'s
nine natives and `ProcessEnvironment.environ`.

- **`go/arbace/jrt/hostproc.ae`: `HostProc`**, the processes as a host gives them: an
  interface of its own beside `Host` (`host.ae` is unchanged), as `HostFS`, `NetHost` and
  `HostLinks` are: `Start` (a path, the arguments, the environment or nil, the directory, each
  standard stream a pipe, the program's own or an open file of the host, and error output to
  standard output), `Pid`, `ProcStat` (parent, CPU time, start), `ProcInfo` (command, arguments,
  command line, user), `Pids`, `Kill`; a child is a `HostChild` (`Pid`, `Wait`, `Signal`). A host
  without it starts nothing: `ProcessBuilder.start` throws the JVM's IOException with ENOSYS
  (`Cannot run program "sh": Exec failed, error: 38 (Function not implemented) `), and
  `ProcessHandle` knows no process (B1b's box until its monitor gives processes).
- **`hostproc_linux.ae`: B1a's `OSHost` as a `HostProc`.** `os.StartProcess` forks and execs
  from the multi-threaded Go program the way Go does it (clone with `CLONE_VFORK`, the exec's
  errno reported through a close-on-exec pipe, a failed child reaped by Go); the pipes are
  `os.Pipe`'s, close-on-exec, so a child gets its three streams only. **A goroutine waits for
  each child** (`os.Process.Wait`, over a pidfd) and keeps its status: a child that ends is
  reaped at once, whether or not the program ever waits for it, so no zombie is left (jrt's test
  `TestProcessReapedUnwaited`), and a reused pid is never signalled (`Signal` goes through the
  pidfd, and fails once the child is reaped). `destroy` is SIGTERM, `destroyForcibly` SIGKILL;
  the status is the JDK's encoding (the exit status, or 0x80 plus the signal: 143, 137). The
  processes are read from `/proc` as `ProcessHandleImpl_linux.c` reads them (the fields of
  `stat` after the last `)`, `btime` of `/proc/stat`, 100 clock ticks a second; `exe` and
  `cmdline`, the arguments up to the first empty one, the command line with every NUL a space
  when the command is unknown or the arguments cut at a page; the user by the uid of
  `/proc/pid` in `/etc/passwd`, as musl's `getpwuid`). The program's ends of the pipes are
  `procPipe`s: reads and writes fail with the C library's texts (`Broken pipe`), a read on an
  end another thread closed ends the stream, and `Available` is `FIONREAD`'s count, so that
  `processExited` drains a child's last output as on the JVM.
- **`process.ae`: the natives**, generic over `HostProc`. `ProcessImpl`'s variant passes
  `forkAndExec`'s arguments to `hostForkAndExec`, which looks for the program as this machine's
  JVM does: a name with a slash is executed as it is, else it is looked for on the search path
  (with the environment inherited, musl's `execvp`: `PATH`, else `/usr/local/bin:/bin:/usr/bin`;
  with the environment given, `childproc.c`'s `JDK_execvpe` over the program's `PATH` at its
  first use, else `:/bin:/usr/bin`; an empty component `.`), going on after ENOENT, ENOTDIR and
  EACCES (and ELOOP, ESTALE, ENODEV, ETIMEDOUT with the environment given), EACCES sticky; no
  `/bin/sh` fallback on ENOEXEC (musl's `execvp` has none). A candidate the host's `Stat` does not
  find is passed over without a fork; the directory is checked first, as the child changes to it
  before the exec. The errors are `ProcessImpl_md.c`'s texts, `IOE_FORMAT` (`"%s, error: %d (%s)
  %s"`, a trailing space) with musl's `strerror`: `Exec failed, error: 2 (No such file or
  directory) `, `Failed to access working directory, error: 20 (Not a directory) `. (These are the
  texts this machine's JVM prints, checked by the oracle; older JDKs printed `error=2, No such file
  or directory`.) The children are kept in a table by pid until `waitForProcessExit0` reaps them;
  the pipes are entries of jrt's file table (`files.ae`), so the process streams are the JDK's
  `FileInputStream` and `FileOutputStream` subclasses over `FileDescriptor`s naming them.
  `ProcessEnvironment.environ` is the host's environment as name and value bytes.
- **The OS stays in `_linux` files.** `hostproc.ae` and `process.ae` name no `syscall` or
  `os`: errors carry Linux's error numbers as `int`s (`process.ae`'s constants), and only
  `hostproc_linux.ae` (`//go:build linux`, as `hostfs_linux.ae`) and the test file use
  `os` and `syscall`, so jrt compiles for `GOOS=tamago` without processes (BOX-SURVEY.md).

**Variants** (`overlay/jdk/variants/`):

| class | what |
|---|---|
| `ProcessImpl` | no launch mechanism, helper path or native `init`; `forkAndExec` calls the static native `hostForkAndExec`; `start` and `newFileDescriptor` use `HostFiles.handle` and `HostFiles.setHandle` for SharedSecrets' `JavaIOFileDescriptorAccess`; `initStreams` and `destroy` keep their Linux branches (`OperatingSystem` is not in the world); `JNU_CHARSET` from `sun.jnu.encoding` |
| `Process` | the pipe streams without `Blocker`; the native charset from `native.encoding` (`StaticProperty` is not in the world) |
| `ProcessBuilder` | `start` without the JFR event and the `System.Logger` (both outside the world); `Redirect`'s null file `/dev/null` |
| `ProcessHandleImpl` | no `initNative`; the reaper threads plain daemon threads (`InnocuousThread` is not in the world); `Info.info0` sets its fields from the static native `hostInfo` (the JDK's C sets them through JNI field IDs) |

**jrt's own Java.** `FileDescriptor` gives `HostFiles` the setting of its number in its static
initializer (`HostFiles.DescriptorAccess`, as the JDK's gives `SharedSecrets` its
`JavaIOFileDescriptorAccess`). `jdk.internal.jrt.RuntimeExec` holds `Runtime.exec`'s six
overloads (jdk26u's code, through `ProcessBuilder`'s public API: the package-private
`environment(String[])` is a clear and puts); jrt's `Runtime` is hand-written Go, which cannot
name the translated `ProcessBuilder`, so j2g gives `Runtime`'s member table the six `exec`
methods, each a call of `RuntimeExec`'s (`out.ae`, rooted in `main.ae`), as it gives `System`
its `getenv` and `getProperties`.

**Found on the way (j2g).** A bound method reference to a private method of a non-leaf class
(`Process.onExit`'s `this::waitForInternal`) called the method on the interface, where a private
method is not: it now calls its `Impl_` with the receiver's struct and the receiver, as an
invocation does (`code.ae`, `method-ref-val`).

**What is out.** `ProcessHandle.Info` of other users' processes has what `/proc` lets one read
(as on the JVM); `ProcessHandle.allProcesses`, `children` and `descendants` scan `/proc` as the
JDK does. The launch mechanisms (`jdk.lang.Process.launchMechanism`) and `jspawnhelper` have no
meaning in the Go build. No `/bin/sh` fallback for ENOEXEC (this machine's JVM has none either).

## Decisions

- Translate jdk26u's process classes and write only the natives (as for sockets and files),
  rather than a hand-written `Process` over Go's `os/exec`: the JVM's texts, states, stream
  classes and reaping protocol come with the translation, and the seam is small. `os/exec` itself
  is not used: its `Cmd` copies non-file streams through goroutines and waits for them; the JDK
  passes descriptors, which `os.StartProcess` does.
- The children's pipes live in jrt's file table (not a table of their own): the JDK's process
  streams are `FileInputStream`s and `FileOutputStream`s over `FileDescriptor`s, and
  `startPipeline` passes a pipe's descriptor from one process to the next.
- A goroutine per child reaps it at its end (the JVM reaps through its reaper thread, which
  `ProcessImpl` always starts): the Java reaper thread waits on the host's record instead of
  `waitpid`, so the child is reaped even when the Java side is slow, and its pid cannot be
  reused under a later `destroy`.

## Results

| check | result |
|---|---|
| `bin/jrt-convert` | 644 files (637 on main), all converted and compiled to javac's class shapes (640 identical, the 4 known differences), 1,880 classes |
| `bin/j2g --program` | 2,753 classes analyzed, 2,693 reached, 24,898 methods; the build succeeds |
| `bin/jrt test` (`process_test.ae`: `TestProcessStreams`, `TestProcessReapedUnwaited`, `TestProcessAvailable`, `TestProcessOptions`, `TestProcessErrors`, `TestProcessDestroy`, `TestProcessHandles`, `TestNoProcesses`) | all of jrt's tests pass on amd64 and on arm64 under `qemu-aarch64` |
| `bin/arbace-go --smoke` (amd64) | passes |
| the oracle's new `forms/processes.ae` (129 cases: programs, streams, readers and writers, errors and their texts, the builder and `Redirect`, environment and directory, redirections to and from temporary files, error output to standard output, `DISCARD`, `inheritIO`, `startPipeline`, timed waits, `destroy` and `destroyForcibly` (143, 137), `onExit`, `close`, handles and info, `Runtime.exec`, `arbace.java.shell`, `arbace.java.process`; recorded twice on the JVM, identical) | 129 of 129 on Go |
| the whole oracle on Go (`--expected test/oracle/known-go-amd64.edn`) | 21,921 of 21,929; the 8 mismatches exactly the known ones |
| Clojure's suite on Go | 68 namespaces, all load, 687 tests, 19,651 assertions, 19,647 pass, 4 errors (java.io's, expected); `java.process` 2 tests, 6 of 6, `java.shell` 4 tests, 13 of 13, as on the JVM; no regressions (one namespace, `compilation.examples`, was killed once by the kernel's OOM killer while other agents' runs shared the machine, and passed when run again) |

`arbace.java.shell/sh` returns at once but a program using it ends 60 s later unless it calls
`shutdown-agents`, on the JVM as on Go (its `future`'s pool threads are not daemons): Clojure's
behaviour, not changed.

## Size

Against main's executable (`target/arbace-go/amd64/arbace`, 61,927,584 bytes): 62,738,592 bytes,
**+811 KB (+1.3%)**: the six translated classes and their nested ones, the variants' natives,
`hostproc`/`process` in jrt, and the reflection of the classes' public members. The image of
prepared namespaces is 6,010,651 bytes (shell and process are not prepared: they load from their
embedded sources when required). Start (`-e nil`): 0.20-0.22 s.

## Amendments (accepted by the user 2026-10-10)

Numbered PR (processes). All seven were accepted on 2026-10-10 and folded into J2G-SPEC (§16,
"Processes"), B1-PLAN.md, JRT-SOURCES.md and LICENSE.md; each says where below.

- **PR1 (B1-PLAN.md D6; J2G-SPEC §4.1, the closed world; §10.3, the embedded namespaces)**
  D6 is reversed for processes: `Process`, `ProcessBuilder` (with `Redirect`), `ProcessHandle`,
  `ProcessHandleImpl`, `ProcessImpl` and `ProcessEnvironment` are translated from jdk26u with
  the variants above, and `arbace.java.shell` and `arbace.java.process` are embedded (embed.ae
  no longer leaves them out); Clojure's suite on Go runs `java.shell` and `java.process`. *Accepted 2026-10-10: J2G-SPEC §4.1, §10.3; B1-PLAN.md D6; JAVA-BASE.md.*
- **PR2 (J2G-SPEC §9.4, the host interface)** An optional `HostProc` beside `Host` (`Start`,
  `Pid`, `ProcStat`, `ProcInfo`, `Pids`, `Kill`, children as `HostChild`), as `HostFS`,
  `NetHost` and `HostLinks`; without it no program starts (the JVM's IOException with ENOSYS).
  B1a's `OSHost` implements it on Linux over `os.StartProcess`, `os.Pipe` and `/proc`, reaping
  each child in a goroutine at its end. *Accepted 2026-10-10: J2G-SPEC §9.4.*
- **PR3 (J2G-SPEC §9.1, the natives)** jrt defines the natives of `ProcessEnvironment.environ`,
  `ProcessHandleImpl`'s (`getCurrentPid0`, `isAlive0`, `waitForProcessExit0`, `destroy0`,
  `parent0`, `getProcessPids0`) and those the variants add (`ProcessImpl.hostForkAndExec`,
  `ProcessHandleImpl.Info.hostInfo`); the children's pipes are entries of jrt's file table
  (`HostFiles`), whose `available` asks a file that can tell (a pipe: `FIONREAD`), and jrt's
  `FileDescriptor` gives `HostFiles` the setting of its number (`HostFiles.DescriptorAccess`,
  `setHandle`) for `ProcessImpl`'s descriptors. *Accepted 2026-10-10: J2G-SPEC §4.1, §9.1.*
- **PR4 (J2G-SPEC §11, j2g's support code)** `Runtime.exec`'s six overloads are in `Runtime`'s
  member table, written by j2g when jrt's own `jdk.internal.jrt.RuntimeExec` is translated (its
  methods rooted), as `System.getenv` and `getProperties` are. *Accepted 2026-10-10: J2G-SPEC §4.1, §11.*
- **PR5 (J2G-SPEC §9.4, the JVM's texts; with NT5)** A failed start's message is
  `ProcessImpl_md.c`'s `IOE_FORMAT` with musl's `strerror` (`Exec failed, error: 2 (No such file
  or directory) `, trailing space included), the program is looked for as this machine's JVM
  looks for it (musl's `execvp` with the environment inherited, `JDK_execvpe` with it given; no
  `/bin/sh` fallback), and the exit status is the JDK's encoding (0x80 plus the signal). *Accepted 2026-10-10: J2G-SPEC §9.4.*
- **PR6 (LICENSE.md, B7)** The variants keep jdk26u's code of the methods they replace,
  `RuntimeExec.java` transcribes `Runtime.exec`, and `process.ae` and `hostproc_linux.ae`
  follow `ProcessImpl_md.c`, `childproc.c`, `ProcessHandleImpl_unix.c` and
  `ProcessHandleImpl_linux.c`: recorded as jdk26u-derived (GPL 2 with the Classpath Exception),
  as the B7 files are. *Accepted 2026-10-10: LICENSE.md; J2G-SPEC §4.1.*
- **PR7 (J2G-SPEC §7.11, method references)** A bound method reference to a private method of a
  non-leaf class is a call of its `Impl_` with the receiver's struct and the receiver, as an
  invocation of it is. *Accepted 2026-10-10: J2G-SPEC §7.11.*

# Resources by URL: `ClassLoader.getResource`, `URLClassLoader` (branch `gofix`)

The user's decision of 2026-10-10 (before the freeze): `java.io`'s 4 errors on Go, the class
loader's `getResource(s)` and `URLClassLoader`, keeping the JVM's semantics where they apply.

## What was done

**The class path's resources by URL.** `jdk.internal.jrt.ClassPathResources` (overlay/jdk, jrt's
own Java, translated) finds a resource as the Go build's class path has it, in `RT.load`'s and
`ResourceOrPath`'s order: the resources embedded in the executable, then the directories of
`ARBACE_PATH`. An embedded resource's URL is a `jar:` URL naming the executable,
`jar:file:/path/to/arbace!/arbace/core.ae`, as the JVM's names a resource of `arbace.jar`
(`jar:file:/path/to/arbace.jar!/arbace/core.ae`); its handler is `ClassPathResources`' own
(a subclass of the `jar:` handler, for its syntax and comparisons), whose connection reads the
embedded resource (`openStream`, `slurp`), since the JDK's `jar:` connection is outside the
world. A file of an `ARBACE_PATH` directory has its `file:` URL as the JVM's class path
directories give it (`URLClassPath.FileLoader`: the directory's URL resolving the encoded name,
a name with `..` only within the directory). Natives (jrt's Go, `resources.ae`): whether a
resource is embedded and its bytes (`Host.Resource`), and the executable's path, from an
optional host interface `HostExecutable` (as `HostFS`), which B1a's `OSHost` implements on Linux
(`resources_linux.ae`, `//go:build linux`: `os.Executable`, links resolved); a host without it
(B1b's box, `GOOS=tamago`) names `/arbace`.

**`ClassLoader.getResource` and `getResources`** of the built-in loaders are j2g's member table
entries (as `getResourceAsStream` was): the application loader's are `ClassPathResources`'
(`getResources` was an empty enumeration); the platform loader and the bootstrap loader find
none (since jvm-resources-1224 `getResourceAsStream`, `Class.getResource` and `Class.getResourceAsStream` go the same way,
J2G-SPEC §10.3). `(io/resource "arbace/core.ae")` is a URL now, and `slurp` reads it.

**`java.net.URLClassLoader`** (overlay/jdk, jrt's own Java, translated): jdk26u's public API,
finding resources as the JDK's does, the parent first, then its URLs in order, a `file:` URL
ending with `/` a directory searched as above. It loads no classes (there are no class files: a
class is found by name in the closed world, through the parent). It left j2g's library cuts
(SL7), where it was a class whose members throw.

**`Files.newDirectoryStream`** (jrt's `Files`, overlay/jdk; java-interop's reflective call of it
with a fn for a `DirectoryStream$Filter`, EVAL-NOTES.md "The suite's Java fixtures"): the three
overloads, jdk26u's `DirectoryStream` and `NotDirectoryException`, a glob read as
`UnixFileSystem.getPathMatcher` reads it (jdk26u's `sun.nio.fs.Globs`, through a public helper
`sun.nio.fs.GlobPatterns`, its method being package-private). Deviation: the entries are listed
and filtered when the stream is opened (jdk26u's read them as the iteration goes), so a filter's
`IOException` is thrown by `newDirectoryStream`, not wrapped in `DirectoryIteratorException`.

**`VM.isSystemDomainLoader`** (jrt, `resources.ae`): `URL` asks it of a handler that is not one
of the JDK's (`isBuiltinStreamHandler`); the JDK's answer, the bootstrap or the platform loader.

## Deviations

- `URLClassLoader` extends `ClassLoader`, not `SecureClassLoader` (`java.security`'s code sources
  and permissions are outside the world); `getResource` and `getResources` are declared by it,
  the Go build's `ClassLoader` having none of its own for translated code to inherit.
- A `URLClassLoader`'s `jar:` URLs and other protocols find nothing (`java.util.jar` is outside the
  world).
- The URL of an embedded resource opens only through the URL `getResource` returns: a URL made
  again from its text has the JDK's `jar:` handler, whose connection is outside the world.

## Results

`clojure.test-clojure.java.io` on Go: 15 tests, 115 of 115 assertions (before: 109 of 113, 4
errors), as on the JVM. `test-resource` and `test-resources-with-spaces` pass: a resource found
through a `URLClassLoader` of a temporary directory equals the file's URL (`as-url`), and
`spit` and `slurp` through it work.

Since the Ghidra demo's job 4, round 5 (2026-12-04; J2G-SPEC.md §10.3, "Class files by entry location"): a translated
class's class file answers under its entry's location when j2g's `--entry-location` gives one (`META-INF/arbace/locations`),
`jar:file:/PATH!/p/C.class` for a jar's, `file:/PATH/p/C.class` for a class directory's, its connection refusing the bytes
as A5's does; without a location A5's URL naming the executable stays.

## Amendments

FX6 (resources by URL: `ClassPathResources`, the class loaders' `getResource` and
`getResources`, `URLClassLoader` in the world and out of the library cuts,
`VM.isSystemDomainLoader`, `HostExecutable`) and FX7 (`Files.newDirectoryStream`, folded into
"Files" above), with the branch's others, are EVAL-NOTES.md's "Amendments FX1-FX7", accepted by
the user 2026-10-10.

## Sources

https://github.com/openjdk/jdk26u at `baf63fb`: `src/java.base/share/classes/java/nio/file/DirectoryStream.java`,
`NotDirectoryException.java` and `sun/nio/fs/Globs.java`, translated (`file-sources`;
JRT-SOURCES.md, "Resources by URL"); studied for jrt's own Java, below
`src/java.base/share/classes`: `java/net/URLClassLoader.java` (its public API),
`jdk/internal/loader/URLClassPath.java` (`FileLoader`: a directory's resources by URL) and
`java/nio/file/Files.java` (`newDirectoryStream`); `src/java.base/unix/classes/sun/nio/fs/UnixFileSystem.java`
(`getPathMatcher`).

# Security: java.security basics in the Go build

Branch `gosec` (2026-10-10, the user's decision): what server code commonly uses of
`java.security` and `javax.crypto`: `MessageDigest` with the JDK's algorithms, names and aliases,
`DigestInputStream`/`DigestOutputStream`, `SecureRandom` (NativePRNG and its blocking and
non-blocking kinds, DRBG, SHA1PRNG, `getInstanceStrong`, the default), `UUID.randomUUID` and
`nameUUIDFromBytes` over them, `javax.crypto.Mac` (the HMACs) with `SecretKeySpec`, the
exceptions, and the provider framework (`Provider`, `Security`, `sun.security.jca`) with the
providers SUN and SunJCE. Before, `java.security` and `javax.crypto` were absent (JAVA-BASE.md:
0%), and `UUID` had a variant drawing from the host and Go's `crypto/md5`.

## Decision: translated, with Go's crypto as the intrinsics

The implementations are jdk26u's, translated: `sun.security.provider`'s digests (`DigestBase`,
`MD2`, `MD5`, `SHA`, `SHA2`, `SHA5`, `SHA3`, `ByteArrayAccess`), its generators (`SecureRandom`,
the SHA1PRNG; `DRBG` with `AbstractDrbg`, `AbstractHashDrbg`, `HashDrbg`, `HmacDrbg`;
`NativePRNG`), `com.sun.crypto.provider`'s `HmacCore`, `HmacMD5`, `HmacSHA1`, and the API
classes and framework unchanged but for the variants below. All of it is plain Java; what
needed work was the provider machinery (reflection, the `java.security` file, the service
loader, the crypto policy), which variants and jrt's own Java simplify, and the digests'
`VarHandle` views of byte arrays, which j2g now compiles (SC1). Backing the digests with Go's
`crypto` alone was the alternative: a second implementation with its own corner cases behind
the JDK's API (`clone` of a running digest, `digest(buf, off, len)`'s checks and messages,
SHAKE, MD2, `toString`), where the translation gives the JDK's behaviour and messages exactly.

Translated, the digests ran at 4% to 50% of the JVM's, whose intrinsics replace the block
functions (`@IntrinsicCandidate` `implCompress0` and `DigestBase.implCompressMultiBlock0`). The
Go build does the same (amendment SC7, the user's request of 2026-10-10): `DigestBase`'s variant
first offers whole blocks to `compressBlocks`, which `MD5`, `SHA`, `SHA2`, `SHA5` and `SHA3`
override with a native running Go's `crypto/md5`, `sha1`, `sha256`, `sha512` or `sha3` block
function (assembly on amd64 and arm64) on the Java object's own chaining state: the state words
are written into a fresh Go digest's marshaled state (`MarshalBinary`'s layout: a 4-byte magic,
SHA-3's rate byte, the state, an empty buffer, a zero length), unmarshaled, the blocks written,
and the new state read back (jrt's `digests.ae`). The Java object keeps the state, the buffer
of a partial block, the padding and the final blocks, so `clone`, `reset`, partial digests and
every message stay the JDK's, and MD2 (and a SHA-3 rate Go has no digest of) keep jdk26u's loop.
The JVM's intrinsics also cover a single block (`implCompress0`); here the round trip through the
marshaled state would cost about what it saves, so single blocks stay translated. An HMAC's
inner and outer digests are `MessageDigest`s, so its long inputs take the same path.

| 16 MB, amd64 | Go build, translated | Go build, Go's blocks (SC7) | JVM (JDK 26, intrinsics) | Go's `crypto` (go1.27.1) |
|---|---:|---:|---:|---:|
| MD5 | 237 MB/s | 666 MB/s | 646 MB/s | 628 MB/s |
| SHA-1 | 170 MB/s | 1,554 MB/s | 1,437 MB/s | 1,605 MB/s |
| SHA-256 | 116 MB/s | 1,326 MB/s | 1,332 MB/s | 1,500 MB/s |
| SHA-512 | 42 MB/s | 617 MB/s | 606 MB/s | 645 MB/s |
| SHA3-256 | 168 MB/s | 304 MB/s | 286 MB/s | 327 MB/s |
| HmacSHA256 | 94 MB/s | 1,491 MB/s | 1,328 MB/s | |
| `SecureRandom()` (NativePRNG) `nextBytes` | 20 MB/s | 19 MB/s | 66 MB/s | |
| SHA1PRNG / DRBG `nextBytes` | 25 / 33 MB/s | 22 / 31 MB/s | 131 / 247 MB/s | |
| 10,000 `UUID.randomUUID` | 12 ms | 12 ms | 4 ms | |
| 10,000 `getInstance("SHA-256")` + digest of 64 bytes | 33 ms | 39 ms | 27 ms | |

The digests now run as fast as the JVM's and Go's. The generators, which digest 20 to 64 bytes
at a time (single blocks), and short digests are unchanged, 3 to 8 times slower than the JVM's.

## What was done

- **The closure** (`test/jrt/jrt_sources.ae`, `security-sources`; amendment SC4): 75 files of
  jdk26u at `baf63fb`: `java/security/`'s `MessageDigest`, `MessageDigestSpi`,
  `DigestInputStream`, `DigestOutputStream`, `SecureRandom`, `SecureRandomSpi`,
  `SecureRandomParameters`, `DrbgParameters`, `Provider`, `Security`, `Key`,
  `AlgorithmConstraints`, `CryptoPrimitive`, `spec/AlgorithmParameterSpec`, `spec/KeySpec`,
  `cert/CertStoreParameters` and ten exceptions; `javax/crypto/`'s `Mac`, `MacSpi`, `SecretKey`,
  `ShortBufferException`, `KDFParameters`, `spec/SecretKeySpec`; `javax/security/auth/`'s
  `Destroyable`, `DestroyFailedException`; `sun/security/provider/`'s `Sun`, `SunEntries`, the
  digests and generators above, `EntropySource`, `MoreDrbgParameters`, and
  `src/java.base/unix/classes/sun/security/provider/NativePRNG.java`;
  `com/sun/crypto/provider/`'s `SunJCE`, `HmacCore`, `HmacMD5`, `HmacSHA1`; `sun/security/jca/`'s
  `GetInstance`, `ProviderList`, `Providers`, `ProviderConfig`, `ServiceId`, `JCAUtil`;
  `sun/security/util/`'s `Debug`, `SecurityConstants`, `SecurityProviderConstants`,
  `SecurityProperties`, `KnownOIDs` (the OID aliases), `MessageDigestSpi2`,
  `CryptoAlgorithmConstraints`, `AbstractAlgorithmConstraints`, `AlgorithmDecomposer`,
  `PropertyExpander`; `jdk/internal/event/`'s `Event`, `SecurityProviderServiceEvent`,
  `SecurityPropertyModificationEvent` (never enabled). `bin/jrt-convert`: 717 files (637 on main
  at `15018b1`), all converted and compiled to javac's class shapes (713 identical, the 4 known
  differences), 1,979 classes.
- **jrt's own Java** (overlay): `javax/crypto/JceSecurity.java` (the JDK generates it from a
  template that reads the crypto policy files and verifies provider jars: here every provider
  can be used and the policy is unlimited, the JDK's default; its `getInstance` methods
  transcribed); `sun/security/provider/SeedGenerator.java` (seeds from the host; the system
  entropy without network adapters, with a few system properties and `File.list`; javac could
  not compile jdk26u's against jrt's `Files`, which has no directory streams);
  `sun/security/provider/JrtServices.java` and `com/sun/crypto/provider/JceServices.java` (the
  services' constructors, below); `jdk/internal/jrt/HostRandom.java` (the host's random source as
  an endless `InputStream`, with the native `fill0`).
- **Variants** (`overlay/jdk/variants/`), each with its reason in its header:

| class | variant |
|---|---|
| `Provider` | the static initializer without the class literals of `Policy.Parameters` and `Configuration.Parameters` (outside the build; the Policy and Configuration engines take no parameter) |
| `Provider$Service` | `newInstanceUtil` asks `sun.security.provider.JrtServices` first: the JDK finds a service's class by name and calls its constructor by reflection, which the closed world cannot do for classes of non-exported packages (J2G-SPEC §10.6); the same constructor choice (`SecureRandomParameters` or none), the same `NoSuchMethodException` and `InvocationTargetException` wrapping, so `newInstance`'s messages are the JDK's; any other class (a provider the evaluator defines) by reflection as before |
| `Security` | the security properties from the embedded `conf/security/java.security` (SC5) in `SecPropLoader.loadMaster`; the static initializer without `SharedSecrets`; `setProperty` without `EventHelper`'s logger |
| `ProviderConfig` | `getProvider`: SUN and SunJCE are made directly, any other provider fails to load (no `ServiceLoader`, no class loading by name), as one the JDK cannot find |
| `SunEntries`, `SunJCE` | register the services the Go build implements (SecureRandom and MessageDigest; the HMACs), with the JDK's aliases, attributes and order; the others' classes and engine classes are not in the build, so `getInstance` of them is the JDK's `NoSuchAlgorithmException` |
| `NativePRNG`, `NativePRNG$RandomIO` | the seed and next streams are the host's random source (`HostRandom`) instead of `/dev/random` and `/dev/urandom`; the three kinds are always available; the seed file is null, so `setSeed` only mixes into the SHA1PRNG (the JDK also writes to `/dev/random`) |
| `SecretKeySpec` | the static initializer (`SharedSecrets`' access to `clear`, for PBKDF2 and HKDF) cut |
| `DigestBase`, `MD5`, `SHA`, `SHA2`, `SHA5`, `SHA3` | whole blocks by Go's `crypto` (SC7, above) |

  `UUID`'s variant is gone: `randomUUID` (NativePRNG), `nameUUIDFromBytes` (MD5) and
  `ofEpochMillis` (partial before) are jdk26u's code.
- **Entropy from the host** (Host unchanged): `HostRandom`'s native calls
  `CurrentHost().RandomBytes`, B1a's `OSHost`'s Go `crypto/rand` (getrandom(2)), now in the
  Linux-tagged `hostrand_linux.ae` (`//go:build linux`), so that a TamaGo host supplies its
  own; jrt's generic code reaches no OS for it.
- **j2g**: byte-array view `VarHandle`s (SC1), the rename `Sun_SecureRandom` (SC2), `com.sun.*`
  in jrt's Go package (SC3).

## Results

On the branch `gosec` before merging main (processes and resources by URL came with main; the
merged coverage is JAVA-BASE.md's, 9,124 members, 52.0%):

- **The oracle**: `test/oracle/forms/security.ae`, 181 cases recorded on the JVM (digests of
  fixed inputs for every algorithm, across block boundaries and of a million `a`s; names,
  aliases and OIDs; update, digest, reset, clone, partial digests and their exceptions;
  many blocks in one update and in chunks with a clone midway, for every algorithm; `isEqual`;
  the digest streams; the HMACs of every algorithm, keys longer than the block, clone,
  reset, the uninitialized and missing cases; `SecretKeySpec`; `NoSuchAlgorithmException` and
  `NoSuchProviderException` with the JDK's messages; providers, services, properties and
  `getAlgorithms`; `SecureRandom`'s algorithms, providers, parameters, `toString`, lengths,
  bounds and reseeding; SHA1PRNG seeded before first use, deterministic; `UUID`'s three
  factories): **180 of 181 on Go**, the one other the provider list (SC4), recorded in
  `test/oracle/known-go-amd64.edn`. The whole Go oracle: 21,969 of 21,978, the 9 known
  mismatches (8 before and this one).
- **Clojure's suite on Go**: 19,628 of 19,632 assertions (the 4 errors of `java.io`, expected),
  66 namespaces, test.generative 26 of 26, no regressions. **`bin/arbace-go --smoke`**: passes.
  **`bin/jrt test`**: passes on amd64 and arm64 (qemu), with `TestVhView` (the views' values,
  stores and bounds).
- **Coverage** (`bin/jrt-coverage`): java.base 9,032 of 17,546 members provided (51.5%; JAVA-BASE.md's
  last measurement 8,792, 50.1%), 606 classes in Go; `java.security` 199 of 1,307 (15.2%; the
  package itself 198 of 663, 29.9%), `javax.crypto` 37 of 407 (9.1%). Five protected members
  are stubs, reached only by a subclass the evaluator makes (`MessageDigest(String)`,
  `Provider(String, double, String)`, `Provider.removeService`, `SecureRandom(SecureRandomSpi,
  Provider)`, `SecureRandomSpi(SecureRandomParameters)`).

## Size

The executable (amd64, `bin/arbace-go --build`): **61,927,584 to 63,905,952 bytes (+1.98 MB,
+3.2%)**, against main's at `15018b1`. The executables are stripped (SZ1), so no per-symbol
split: the translated classes (about 80 more files, most of them the provider framework and
`KnownOIDs`), their member tables (the REPL can call every public member of `java.security`),
and `java.security` as resource data (75,186 bytes before compression). SC7 (the digests' blocks by Go's
`crypto`) adds 69,632 bytes (63,975,584: Go's block functions and their assembly). With main at
`7cc3637` merged (processes), the executable is 64,852,128 bytes.

## Deviations

- The providers are SUN and SunJCE alone, with the services above: `Security.getProviders()`
  has two entries where the JVM has twelve; `getInstance` of a signature, cipher, key store,
  key pair generator, key factory ... throws the JDK's `NoSuchAlgorithmException`
  ("... not available"); the engine classes `Signature`, `Cipher`, `KeyStore`, ... are not in
  the build.
- NativePRNG's three kinds read the same host source; `generateSeed` does not block on an
  initialized kernel (getrandom(2)).
- `java.security.debug` works but for the caller frames (`StackWalker`); `DRBG` with
  `securerandom.drbg.config` naming CTR_DRBG throws (`CtrDrbg` needs `Cipher`).

### The providers since jdk-providers-1211

(2026-12-11, branch `jdk-providers-1211`; the user's ruling on t04608, CheckSecurityProvider.) The list above is SC4's of
2026-10-10; providers joined one at a time since (SunRsaSign and SunEC with the JCA, F1; SunJSSE, F3; SunSASL, F23; SunJGSS,
java-design-1123; JdkLDAP, java-world-1129). jdk-providers-1211 adds java.security's providers 9, 11 and 12 with their modules
whole (`test/jrt/jrt_sources.ae`'s `provider-sources`, KIND `share:MODULE`): SunPCSC (java.smartcardio), JdkSASL (jdk.security.jgss:
`com.sun.security.jgss`'s extensions and SASL's GSSAPI mechanism over the world's GSS-API) and SunPKCS11 (jdk.crypto.cryptoki,
unconfigured as the JDK lists it). The shipped program's `Security.getProviders()` lists eleven, java.security's twelve but
XMLDSig (provider 8, java.xml.crypto's: java-design-1123 keeps XML in javac's tool world, whose `ProviderConfig` variant makes it,
so javac's tool lists all twelve).

The natives of PC/SC (libj2pcsc over libpcsclite) and of PKCS#11 (libj2pkcs11 over a module, j2secmod over NSS) are not ported:
jrt loads no native library. They answer as the JDK's on a host without libpcsclite and without a PKCS#11 library or NSS, the
derived overlays of `test/jrt/derive.ae`'s `provider-derivations` (`PlatformPCSC`, `PCSC`, `PKCS11`, `Secmod`): the JNI libraries'
`System.loadLibrary` dropped (they are the JDK's own, always present there), dlopen's failure in musl's words
(`jdk.internal.jrt.Dlopen`: "No such file or directory", "Exec format error"), every `C_` function and `SCard` call as on a
module never connected or a resource manager absent. So `TerminalFactory.getInstance("PC/SC")` fails with the JDK's
`NoSuchAlgorithmException` ("Error constructing TerminalFactory for PC/SC using SunPCSC", caused by "PC/SC not available on this
platform", caused by "No PC/SC library found on this system"), `TerminalFactory.getDefault()` is the JDK's "None" factory, and
`SunPKCS11.configure` fails as the JDK's: "Library ... does not exist" (Config's own check), "Initialization failed" over dlopen's
error for a file that is no library. Where the library is present the JDK would load it and jrt cannot: a file that is an ELF
object gets dlopen's form with "Arbace loads no native library (jrt: no JNI)" (Arbace's limitation, recorded in
doc/classes/JAVA-CONFORMANCE-SURVEY.md, "As built: jdk-providers-1211"). `test/java/jls/NativeProviders.java` checks each against
the JDK's run on such a host, with a control each that reaches the provider's own code past the missing library.

#### providers-fix-1212: the three regressions' causes, and the sweep

(2026-12-12, branch `providers-fix-1212` from `window3-1211` `b6dce6786`.) Window3's gate build (`2ccb10d3ec85`) found three
interp rows that passed before jdk-providers-1211 and failed after it. They have two root causes. Neither is in the providers'
own code.

- **t05304 (jdk/java/security/Provider/DefaultProviderList): jdk/provides.txt was stale.** j2g's service registry
  (`arbace.j2g.meta`, `jdk/provides.txt`) takes the world's module `provides` from `bin/jrt provides`. The new modules' three
  `provides java.security.Provider with ...` lines (SunPCSC, SunPKCS11, JdkSASL) were never generated into it, so
  `ServiceLoader.load(Provider.class)` found eight of the eleven providers `Security.getProviders()` lists. No step ran `bin/jrt
  provides --check`. Since this branch `bin/generated-check` (the essential `generated` step) does. Its negative control is the
  file less its last provider line, which must compare stale.
- **t08196 (MSOID) and t08197 (MechTokenMissing): the member table of GSSContextImpl.** With jdk.security.jgss in the world,
  `com.sun.security.jgss.Extender` is the `JgssExtender`. `GSSManagerImpl.createContext` wraps every context into
  `ExtendedGSSContextImpl`, whose constructor calls `GSSContextImpl(GSSContextImpl src)`. That constructor copies each non-static
  field `GSSContextImpl.class.getDeclaredFields()` gives, with `Field.get` and `Field.set`. j2g's member tables list a world
  class's public, serial (JCS167) and reflection-root fields only (`out/member-tables`). `GSSContextImpl` had none: 0 declared
  fields on the build, 19 instance fields on the JDK. So the copy copied nothing, and `acceptSecContext` met a null `gssManager`.
  `arbace.j2g.model/reflection-roots` (the user's short list of 2026-11-24) now takes `:all`, every field a class declares, and
  lists `sun.security.jgss.GSSContextImpl`. Field.get and Field.set themselves were right: the fields were simply not in the table.

The sweep: every `getDeclaredField(s)`, `getDeclaredMethod(s)` and `getDeclaredConstructor(s)` in the world's Java forms
(`jdk/forms`, `jdk/javac/forms`, overlays and variants included). The question was which calls are the world's own code reading a
world class's non-public members: the class itself, a class literal, or a constant `Class.forName`, not a class a caller passes.
The pattern is rare (43 sites, 8 of that kind), so a list fits and no general rule is needed:

| site | reads | state |
|---|---|---|
| `sun.security.jgss.GSSContextImpl.<init>(GSSContextImpl)` | its own fields | rooted (`:all`): t08196, t08197 |
| `com.sun.management.internal.GcInfoCompositeData.toCompositeData`, `GarbageCollectionNotifInfoCompositeData` | `GcInfo.builder`, `extAttributes` (private) | rooted: without them `toCompositeData` threw a NullPointerException on `builder` (shown on `2ccb10d3`), reached by jrt's GC notifications (n-java-thresh) |
| `jdk.internal.classfile.impl.verifier.VerificationType.toString` | its own static constants (package-private) | rooted (`:all`): without them a constant printed as its hexadecimal code, not its name |
| `java.util.Random`'s static initializer | `seed` | already a variant (`overlay/jdk/variants/Random.ae`: `Unsafe.objectFieldOffset(Class, String)`) |
| `java.net.HttpConnectSocketImpl`'s static initializer | `HttpURLConnection.http`, `doTunneling`, `NetworkClient.serverSocket` | already a variant (`overlay/jdk/variants/HttpConnectSocketImpl.ae`) |
| `sun.net.www.protocol.http.NTLMAuthenticationProxy` | `NTLMAuthentication`'s methods | the class is not in the world: `Class.forName` fails, and the code catches it as the JDK does without NTLM |
| `sun.nio.ch.DatagramChannelImpl$AbstractSelectableChannels` | `AbstractSelectableChannel.forEach` (a private **method**) | not rooted, because Linux never reaches it. The roots name fields and constructors, not methods. Its only caller is `repairSocket`, which `disconnect` calls when the local address after `disconnect(2)` is not the one before `connect` (an unbound channel is bound by `connect` first). Linux keeps it, so the workaround is macOS's. A probe of 30 cases (the default, INET and INET6 families; unbound, IPv4 and IPv6 loopback and both wildcards; IPv4 and IPv6 peers; each channel registered with a Selector, so `forEach` would have keys) gave the same lines on the JDK and on `2ccb10d3`. The 19 that connect keep their address and port, and none reaches `repairSocket`. No test of the corpora does either. On a host where it ran, the nested class's initializer would throw `InternalError` over `NoSuchMethodException`. A method root, or a variant of the nested class, would be the fix there |

The other sites take the class from a caller and are outside the pattern: serialization (`ObjectStreamClass`, JCS167's serial
members), `MethodHandles` and `DirectMethodHandle`, the atomic field updaters, annotations (`AnnotationType`,
`AnnotationInvocationHandler`), `SerializedLambda`'s `$deserializeLambda$`, `StandardMBean`, and the factories that make a named
class through its public constructor (`URL`, the SSL socket factories, `HttpServerProvider`, `FileSystems`, `ResourceBundle`,
XSLTC's `Parser` (`reflection-root-ctors`), XML security's `JavaUtils`, javac's `SourceLauncher`). Also outside it: build tools'
`PrintCharacterRanges`, whose `Character` methods are public, and `UnparseableExtension`, whose `NAME` is public.
`test/java/jls/ReflectedOwnFields.java` (t10706) holds the three roots against the JDK's run on this host. It checks the classes'
fields, an initiator context's state after the copy (isInitiator, the lifetime, the mechanism and the peer, which are not the
fields' defaults), and a GC notification's data. On `2ccb10d3` it fails with `NoSuchFieldException: builder`.

## Amendments (accepted by the user 2026-10-10)

Numbered SC (security). SC1-SC6 were accepted on 2026-10-10 and folded into J2G-SPEC (§16,
"Security") and JRT-SOURCES.md; SC7 was the user's request of the same day. Each says where.

- **SC1 (J2G-SPEC §8.5, VarHandles)** A constant handle may also be
  `MethodHandles.byteArrayViewVarHandle(int[].class or long[].class, ByteOrder.BIG_ENDIAN or
  LITTLE_ENDIAN)`, with or without `.withInvokeExactBehavior()`: its plain `get` and `set` are
  jrt's `VhView{Get,Set}{Int,Long}{BE,LE}`, with the view's bounds check and message (the index
  below the length less the element's size less one, else `ArrayIndexOutOfBoundsException` with
  that reduced length); its other access modes remain operation-level stubs.
  (`sun.security.provider.ByteArrayAccess`, `SHA3`; `jdk.internal.util.ByteArray`'s variant could
  now go: not done, `overlay/jdk/variants/ByteArray.ae` and `ByteArrayLittleEndian.ae` stay, a
  cleanup for after the freeze.) *Accepted 2026-10-10: J2G-SPEC §8.5.*
- **SC2 (J2G-SPEC §4.4, the rename table)** `sun/security/provider/SecureRandom` →
  `Sun_SecureRandom` (java.security's `SecureRandom` is `SecureRandom`). *Accepted 2026-10-10: J2G-SPEC §4.4.*
- **SC3 (J2G-SPEC §4.2, Go packages)** Classes of `com/sun/` are the JDK's: jrt's package (they
  went to `arbace/lang`, an import cycle); likewise the reflected marker interfaces. *Accepted 2026-10-10: J2G-SPEC §4.2.*
- **SC4 (J2G-SPEC §4.1, the closed world; JRT-SOURCES.md)** `java.security`'s basics are in the
  world, as listed above, with the variants and jrt's own Java above; the providers are SUN and
  SunJCE with the services the build implements; `UUID`'s variant (M7's part of §4.6) is gone. *Accepted 2026-10-10: J2G-SPEC §4.1, §4.6; JRT-SOURCES.md "Security".*
- **SC5 (J2G-SPEC §10.3, RD1; JRT-SOURCES.md, RD4)** The resource data include the image file
  `conf/security/java.security`, made by `bin/jrt-convert` as `make/modules/java.base/Gendata.gmk`
  makes it (`build.tools.makejavasecurity.MakeJavaSecurity` for `linux x86 unlimited`) and
  compared byte for byte with the image's `jdk/conf/security/java.security` (the same);
  `Security` reads it as the resource `/conf/security/java.security`. *Accepted 2026-10-10: J2G-SPEC §10.3; JRT-SOURCES.md "Security".*
- **SC6 (J2G-SPEC §9.4, the host interface)** `OSHost.RandomBytes` (Go's `crypto/rand`) is in
  the Linux-tagged `hostrand_linux.ae`; the `Host` interface is unchanged. *Accepted 2026-10-10: J2G-SPEC §9.4.*
- **SC7 (J2G-SPEC §4.1, §4.6; jrt's `digests.ae`)** The translated digests' whole blocks run
  Go's `crypto` block functions on the Java object's chaining state, through Go's marshaled
  digest state, as the JVM's intrinsics replace `implCompressMultiBlock0`: variants of
  `DigestBase` (`compressBlocks`, false by default) and of `MD5`, `SHA`, `SHA2`, `SHA5`, `SHA3`
  (their natives `*_GoBlocks_*_native`). *The user's request of 2026-10-10; folded into J2G-SPEC
  §4.1, §4.6.*

## Sources

https://github.com/openjdk/jdk26u at `baf63fb`: the files of `security-sources` above;
transcribed in part: `src/java.base/share/classes/javax/crypto/JceSecurity.java.template`,
`sun/security/provider/SeedGenerator.java`, and the replaced members of `Provider.java`,
`Security.java`, `ProviderConfig.java`, `SunEntries.java`, `SunJCE.java` (LICENSE.md);
`src/java.base/share/conf/security/java.security` and
`make/jdk/src/classes/build/tools/makejavasecurity/MakeJavaSecurity.java`,
`make/modules/java.base/Gendata.gmk`; the view bounds of
`src/java.base/share/classes/java/lang/invoke/X-VarHandleByteArrayView.java.template`.

# Text and locales: java.text and jdk.localedata's locales in the Go build

Branch `gotext` (2026-10-10, the user's decision): `java.text` translated from jdk26u, and the
CLDR locale data of more locales than java.base's root and English (amendment TM4's
deviation), generated as the JDK build generates it. Sources and their origins:
JRT-SOURCES.md, "Text and locales"; licences: LICENSE.md (CLDR's Unicode License V3, jdk26u's
GPLv2 with the Classpath Exception for the rest).

## What was done

**java.text, translated whole.** `Format` and its field and position classes (`FieldPosition`,
`ParsePosition`, `ParseException`, `Format.Field` and its kin, `CharacterIteratorFieldDelegate`,
`DontCareFieldPosition`, `AttributedString`, `AttributedCharacterIterator`, `Annotation`,
`StringCharacterIterator`), the number formats (`NumberFormat`, `DecimalFormat`,
`DecimalFormatSymbols`, `DigitList`, `CompactNumberFormat`, `ChoiceFormat`), the date formats
(`DateFormat`, `SimpleDateFormat`, `DateFormatSymbols`, `CalendarBuilder`), `MessageFormat`,
`ListFormat`, the collator (`Collator`, `RuleBasedCollator` with `RBCollationTables`,
`RBTableBuilder`, `MergeCollation`, `PatternEntry`, `EntryPair`, `CollationKey`,
`RuleBasedCollationKey`, `CollationElementIterator`, `sun.text`'s `CollatorUtilities`,
`ComposedCharIter`, `IntHashtable`, `UCompactIntArray` and the JRE's collation rules), the break
iterators (`BreakIterator`, `sun.text.RuleBasedBreakIterator`, the character instance over
regex's grapheme clusters, the rule data generated by the JDK build's tool) and `Bidi` (ICU's
`BidiBase`, `BidiLine`, `BidiRun`, `UBiDiProps` with `ubidi.icu`); the six `java.text.spi`
provider classes and jdk26u's implementations of them (`DecimalFormatSymbolsProviderImpl`,
`NumberFormatProviderImpl`, `DateFormatSymbolsProviderImpl`, `DateFormatProviderImpl`,
`CollatorProviderImpl`, `BreakIteratorProviderImpl`), and `java.util.Currency` (its
`currency.data` generated) with `CurrencyNameProviderImpl`. Only `Bidi` over an
`AttributedCharacterIterator` with java.desktop's text attributes (numeric shaping, run
direction) is out: `jdk.internal.access.JavaAWTFontAccess` is outside the world, as on a JVM
without java.desktop it is null. `DateTimeFormatter.toFormat` works (it threw: `java.text.Format`
was outside); `Formatter`'s `%tB %tb %tA %ta %tp %tc ...` and its grouping, decimal separators
and digits follow the locale (`DateFormatSymbols`, `DecimalFormatSymbols`, `DecimalFormat`'s
grouping size); `String.format(Locale, ...)` with them.

**java.util.Locale is jdk26u's.** jrt's hand-written `Locale` (language, country, variant;
no scripts or extensions; the root locale's data) could not carry the locales: Chinese needs
scripts (`zh_TW` reads `zh_Hant`'s bundles), CLDR's parent locales and language aliases are
keyed by language tags (`Locale.forLanguageTag`), and `NumberFormat` and the calendars read
Unicode extensions (`-u-nu-arab`, `-u-cf-account`, `-u-fw-mon`, `-u-rg-...`). With jdk26u's
`Locale` come `sun.util.locale` (`BaseLocale`, `LanguageTag`, `InternalLocaleBuilder`,
`LocaleExtensions`, `UnicodeLocaleExtension`, `LocaleMatcher`, `LocaleUtils`, ...),
`LocaleISOData`, `LocaleEquivalentMaps` (generated from the language subtag registry),
`Locale.Builder`, `LanguageRange`, `filter`, `lookup`, the display names (`LocaleNameProviderImpl`
over CLDR's `LocaleNames`), and what they compute with: `jdk.internal.util.StaticProperty` (the
default locale from `user.language`, `user.country`, ...), the referenced-key caches
(`ReferencedKeyMap`, `ReferencedKeySet` and their keys, over jrt's references; jrt's
`SoftReference` gains the constructors a translated subclass calls), `java.lang.LazyConstant`
and `jdk.internal.lang.LazyConstantImpl` (over `Unsafe`), and `jdk.internal.misc.CDS` (its
natives jrt's: no archive). jrt's `Locale` and `Locale.Category` remain as stand-ins for jrt's
own build and tests (`standin_locale.ae`); an j2g program drops them. jrt's hand-written
`DecimalFormatSymbols` is gone. The default locale is en_US: jrt's system properties gain
`user.language=en`, `user.country=US` (and `stdin.encoding`), which `JAVA_TOOL_OPTIONS`' `-D`
overrides as on the JVM.

**String's case mapping with a locale**: jrt's `toLowerCase(Locale)` and `toUpperCase(Locale)`
now apply Turkish and Azerbaijani's dotted and dotless i (ConditionalSpecialCasing's `tr` and
`az` entries: `I` to `ı` unless a combining dot above follows, which goes; `İ` to `i`; `i` to
`İ`); Lithuanian's rules are still the root locale's (a deviation for `lt`), and the dot above
is looked for right after the `I` (the JDK skips other combining marks between them).

**The locale providers** stay jrt's own Java (`overlay/jdk`, TM4), extended:

- `LocaleProviderAdapter`: the one adapter (of type CLDR) answers every type and provider class,
  with jdk26u's provider implementations for java.text, `Currency` and `Locale`'s names
  (`getLocaleServiceProvider` by the provider class's simple name, as `JRELocaleProviderAdapter`),
  `isSupportedProviderLocale` and `toLocaleArray` as jdk26u's, and the language tags of
  java.base's CLDR data, the root locale and the selected locales of jdk.localedata
  (`jdk.internal.jrt.LocaleDataIndex.TAGS`). Its candidate locales are the CLDR adapter's:
  `sun.util.cldr.CLDRParentLocales` (jrt's own, in that package for
  `CLDRBaseLocaleDataMetaInfo`'s package-private parent and likely-script maps) transcribes
  `CLDRLocaleProviderAdapter.getCandidateLocales` with its language aliases and parent locales;
  `CLDRBaseLocaleDataMetaInfo`'s variant (its static initializer cut) is gone, `Locale.forLanguageTag`
  being there.
- `LocaleServiceProviderPool` is jdk26u's, translated (over the one adapter; the logger of its
  error paths is outside the world).
- `sun.util.resources.LocaleData` (jrt's own): a locale's bundle of a kind is the chain of the
  bundles of its candidate locales (CLDR's for `FormatData`, `TimeZoneNames`, `CurrencyNames`,
  `LocaleNames`, `CalendarData`; `ResourceBundle.Control`'s for the JRE's `CollationData`,
  `BreakIteratorInfo`, `BreakIteratorResources`), as one bundle, made from the classes the build
  has: java.base's (by name) and jdk.localedata's (`LocaleDataIndex.bundle`, a factory
  bin/jrt-convert generates). One instance per bundle, one chain per base name and locale.
  The typed getters return the chain as a `ResourceBundle` (the JDK's are an
  `OpenListResourceBundle`, a `TimeZoneNamesBundle`; only jrt's own Java reads them).
- `LocaleResources` gains jdk26u's `getBreakIteratorInfo`, `getBreakIteratorResources`,
  `getCollationData`, `getDecimalFormatSymbolsData`, `getCurrencyName`, `getLocaleName`,
  `getDateTimePattern(int, int, Calendar)`, `getCNPatterns` and `getListPatterns`, over
  `LocaleData` (its own bundle chaining is gone).
- `ResourceBundle` (jrt's own) gains `ResourceBundle.Control`: the formats, the candidate
  locales (jdk26u's `createCandidateList` and `getDefaultList`, the Norwegian and Chinese special
  cases included; cached per `BaseLocale` in a `ConcurrentHashMap` where the JDK's cache has weak
  keys), the fallback locale, `toBundleName`, `toResourceName`; still no `getBundle`.
- `CalendarDataUtility`: `findRegionOverride` (the `rg` extension) and the `fw` extension of the
  first day of the week, transcribed; `TimeZoneNameUtility` and `JavaTimeDateTimePatternImpl`
  take the CLDR adapter's candidate locales where jdk26u's do.
- jrt's own `Calendar` (phase 2B "Dates") takes the locale's week parameters
  (`setWeekCountData`, over `CalendarDataUtility`) and its display names (`getDisplayName`,
  `getDisplayNames` as jdk26u's: `CalendarDataUtility` and `DateFormatSymbols`), where it had
  en_US's and English for every locale. jrt's `Calendar` and `GregorianCalendar` stay (no
  Buddhist or Japanese calendar): jdk26u's need the package-private `TimeZone.getOffsets` that
  TM7's variant cuts.

**The locales: jdk.localedata's CLDR data, generated as the JDK build generates it.**
`bin/jrt-convert`'s generate step runs `CLDRConverter` a second time as
`make/modules/jdk.localedata/Gensrc.gmk` does (`-baselocales en-US`, without `-basemodule`: every
locale's bundles, 1,531 files), and takes the selection: `JRT_LOCALES` (unset or `default`:
`text-locales` of `test/jrt/jrt_sources.ae`; `all`; `none`; or comma-separated language tags; since the user's decision of 2026-10-11 the
default is `none`, and `text-locales` is the named set `common`).
The selection is expanded in the generate step (`expand-locales`): each tag's candidate
locales, with CLDR's parent locales read from the generated `CLDRBaseLocaleDataMetaInfo` (en-GB
takes en-001's, es-MX es-419's, zh-TW zh-Hant's), and of each the generated bundles that exist
(`FormatData_X`, `TimeZoneNames_X`, `CurrencyNames_X`, `LocaleNames_X`; KIND
`gensrc:jdk.localedata` in `sources.txt`, compiled into java.base's tree); the JRE collation
rules of jdk.localedata for the same locales (`CollationData_X`, hand-written sources, KIND
`share:jdk.localedata`); and jrt's index of them, `jdk.internal.jrt.LocaleDataIndex` (KIND
`jrtgen`, generated): the language tags of `CLDRLocaleDataMetaInfo` whose bundles are all in,
and a factory of the bundles by name. **All generated bundles are byte-identical to the JDK
build's** `support/gensrc/jdk.localedata` (`generated.edn`; 113 files by default, 1,531 with
`all`), java.base's `CurrencyNames`, `CurrencyNames_en`, `LocaleNames`, `LocaleNames_en` and
`LocaleEquivalentMaps` to its `support/gensrc/java.base`, and the new resource data
(`java/util/currency.data`, `sun/text/resources/WordBreakIteratorData`, `LineBreakIteratorData`,
`SentenceBreakIteratorData`, ICU's `ubidi.icu`) to its image.

The set `common` (`JRT_LOCALES=common`; the default until 2026-10-11), 27 locales (and their parents): the languages `ar de es fr hi id it ja ko nl pl
pt ru sv tr uk zh` and the regions `en-GB en-CA en-AU en-IN fr-CA de-CH es-MX pt-PT zh-TW ar-EG`,
which cover the JDK's locale constants (`FRANCE`, `GERMANY`, `ITALY`, `JAPAN`, `KOREA`, `CHINA`,
`TAIWAN`, `UK`, `CANADA`, `CANADA_FRENCH`) and the most used languages; ar-EG for its Arabic
digits (`ar` alone has Latin ones). A locale outside the selection takes the data of its
nearest candidate locale that is in (`fr-BE` French's, `sw` the root locale's), where the JVM
has its own: the remaining deviation, which `JRT_LOCALES=all` removes.

**The default selection is `none`** (the user's decision of 2026-10-11, for the shipped
executables and the freeze): java.base's root and English data alone, java.text whole. Every
other locale takes the root locale's data (another English region `en`'s), as under TM4; the
oracle's locale-dependent cases are recorded as one group of known mismatches
(`test/oracle/known-go-amd64.edn`), which `JRT_LOCALES=common` or `all` make pass.

**Constant arrays as data (j2g, TL1).** The generated bundles are `getContents` methods whose
bodies are array initializers of string literals, thousands of rows each; translated as code
(`RefArrayOf` calls of literal variables) the default selection cost 74 MB more (the
executable 136 MB: 22 MB of bundle code, 48 MB of Go's function tables for it, 3 MB of literal
initialization). j2g now writes a reference array initializer whose elements are, to any
depth, string literals, `null`, nested such initializers and immutable locals, with at least 4
strings, as one call of jrt's `ConstRefArray` (`go/arbace/jrt/constarray.ae`): the tree
encoded in a Go string (arrays as `[class,count,`, strings length-prefixed, `n`ull, locals as
`h`oles passed in order), decoded when the method runs, its strings interned as literals are
(the same objects as the literals'). The default selection then costs 7.7 MB, `all` 67 MB.

## Found on the way (j2g, jrt)

- **A record's `boolean` component in its derived `hashCode`** was written as an `if`
  expression, which Go does not have (`MessageFormat`'s local record `Qchar`); it is jrt's
  `J2g_BoolHash` now.
- **A call of an interface's private method** from its default methods (`MatchResult.start(String)`
  calling `groupNumber`) was written as a call of an `Impl_` method on nil; it is the method's
  function with the receiver first, as a default method's.
- **`System.getProperties()` from translated code** (`StaticProperty`'s initializer) was an
  operation-level stub ("jrt lacks"): jrt cannot name `Properties`. j2g writes
  `System_GetProperties__Properties` (over `J2g_SystemGetProperties`, which the reflection table
  had) and counts it as jrt's (TL3).
- **String's `chars()` and `codePoints()`** from translated code (`CompactNumberFormat`,
  java.time's text) were stubs too, though j2g's support code forwards them to `CharSequence`'s
  default methods; the check now knows the forwarders (TL3).
- **Eager initialization of replaced stand-ins** (C3) ran `Locale`'s static initializer from Go's
  package initialization, before the translated classes' own `init`s (it reads the system
  properties, the caches' `Unsafe` offsets): an `ExceptionInInitializerError` at start. `Locale`
  and `Locale.Category` initialize on first use like other translated classes (TL2): jrt's
  hand-written code reads none of their statics (its tests do, on the stand-in).
- The shape check: `Locale.getDisplayKeyTypeExtensionString`'s switch expression of `String`
  arms, an argument of a varargs call, is checkcast to `String` by javac and not by the class
  forms (its arms are strings): a known, harmless difference (`known-differences`).
- `java.text.Annotation` collides with the cut `java.lang.annotation.Annotation` in Go: the
  rename table makes it `Text_Annotation`.

## Results

- **`bin/jrt-convert`**: 867 Java files (738 before the locales: 672 of `share`, 3 `unix`, 30
  generated, 31 of jrt's own, 2 of `java.sql`; then 113 bundles, 13 collation files, the index),
  all converted, compiled to javac's class shapes: 862 identical and the 5 known differences,
  2,144 classes; 144 of 144 generated sources and 9 of 9 data files equal to the JDK build's.
  With `JRT_LOCALES=all`: 2,310 files, 1,562 generated, all equal to the JDK build's; the shape
  check then failed on `LocaleDataIndex.bundle` alone (one switch of 1,569 cases: "Method too
  large" for a class file), which the generator now splits into switches of 250 cases (checked
  by its generate step; the `all` conversion was not run again).
- **`bin/j2g --program`**: 2,970 classes, 26,955 methods reached (main: 2,456 and 22,123 at
  "Time"), 410 with missing parts; the new ones are serialization's, `System.Logger` in the
  provider pool's error paths, `Bidi`'s java.desktop attributes, the Thai dictionary break
  iterator, `JapaneseChronology`.
- **The oracle**: the new forms `test/oracle/forms/text.ae` (160 cases, recorded on the JVM,
  deterministic: two records equal): `Locale` (tags, extensions, the builder, display names,
  ISO data, filter and lookup), `DecimalFormatSymbols` and `NumberFormat` of 26 locales (the
  Arabic digits of ar-EG included), compact numbers, `DecimalFormat` patterns, rounding modes,
  parsing and field positions, `ChoiceFormat`, `MessageFormat` (numbers, dates, choices,
  `dtf_` formats), `DateFormatSymbols`, `SimpleDateFormat` and `DateFormat` styles in 26 locales
  with zone names, parsing in French and German, week years, `Calendar`'s week data and names,
  `Formatter`'s locale conversions, `DateTimeFormatter.toFormat`, java.time's text and localized
  styles in 26 locales, `Currency`, `ListFormat`, `Collator` (5 locales, strengths,
  decomposition, keys, rules), `BreakIterator` (character, word, sentence, line), `Bidi`,
  `AttributedString`, Turkish case mapping: **160 of 160 on Go**. The whole oracle on Go:
  **21,955 of 21,960**, the 5 known mismatches; the 3 locale cases of TM4 (`time.ae:377`,
  `382`, `383`) pass and are gone from `test/oracle/known-go-amd64.edn`. With `JRT_LOCALES=none`
  42 of `text.ae` and `time.ae`'s 490 cases fail (the other locales), with `all` none.
- **Clojure's suite on Go**: 19,628 of 19,632 (the 4 errors of `java.io`, expected), 66
  namespaces, test.generative 26 of 26, no regressions against `test/arbace-go-results.edn`.
- **`bin/arbace-go --smoke`**, **`bin/jrt test`** (amd64, after `bin/jrt testdata`): pass.
- **Coverage** (`bin/jrt-coverage`): java.base 9,453 of 17,546 members provided (53.9%; 8,792,
  50.1% before), 617 classes in Go (568); **`java.text` 575 of 580 (99.1%; was 50, 8.6%)**, the
  5 others protected serialization and `Attribute.getName`; `java.util` 2,203 of 2,695 (81.7%;
  2,089, 77.5%) with `Locale`, `Currency` and the SPIs.
- **After merging main** (`6cbed45`: processes, resources by URL, java.security; the test
  build): `bin/jrt-convert` 961 files (956 identical, the 5 known differences), the executable
  74,051,744 bytes; the whole oracle on Go 22,274 of 22,278, its 4 known mismatches; `text.ae`
  160 of 160 on Go and on the JVM; Clojure's suite on the test build (`arbace-tests`) 20,506 of
  20,520 assertions, 76 namespaces, no regressions against `test/arbace-go-results.edn`,
  test.generative 27 of 27; the smoke test and `bin/jrt test` pass; coverage 9,807 of 17,546
  (55.9%).
- **The default `none`** (2026-10-11, main at `6cbed45` merged): `bin/jrt-convert` 835 files
  (830 identical, the 5 known differences); the executable **66,355,360 bytes** (main's of the
  same day 65,077,408: +1.28 MB for java.text, `Locale`, `Currency` and the providers; `common`
  74,051,744, +7.70 MB more); start (`-e nil`) 0.20-0.21 s, as main's; the smoke test passes; the
  whole oracle on Go 22,232 of 22,278 with `--expected`: the 4 known mismatches and one new group
  of 42, the locale-dependent cases of `text.ae` and `time.ae` (the 3 of TM4 among them),
  recorded with the decision as their reason in `test/oracle/known-go-amd64.edn`; Clojure's suite
  on the test build without regressions (it has no locale-dependent assertions).
- **Start** (amd64, `-e nil`, the `common` build): 0.22-0.26 s (main 0.21-0.23 s). First uses: a French
  `NumberFormat` 1.7 ms, a German `SimpleDateFormat` 2.5 ms, a French `Collator` 1.5 ms.

## Size

amd64, built by `bin/arbace-go --build` (stripped, with the image of prepared namespaces),
against main at `15018b1` (61,898,912 bytes):

| locales (`JRT_LOCALES`) | bundles | executable | over main |
|---|---:|---:|---:|
| `none` (java.base's root and English) | 0 | 63,148,192 | +1.25 MB |
| `default` (27 locales and their parents) | 113 | 70,828,192 | +8.93 MB |
| `all` (every CLDR locale of jdk.localedata) | 1,531 | 130,388,128 | +68.5 MB |

java.text, `Locale`, `Currency` and the providers cost 1.25 MB; **a locale costs about 0.28 MB**
(7.68 MB for the default 27, 113 bundles: 68 KB a bundle, a language having four large ones
and a region a few small ones); all of CLDR 67.2 MB (1,531 bundles, 44 KB a bundle). Without
TL1 the default set (then 26 locales) cost about 74 MB with java.text. What remains of a bundle is mostly its `TimeZoneNames`'
`getContents` (about 0.12 MB each: the calls of `ConstRefArray` for its 140 metazone arrays and
the hole arguments of its table), Go's function tables for them, and the encoded strings.

## Decisions

- **jdk26u's `Locale` translated** rather than jrt's extended: scripts, extensions, tags,
  aliases, the builder and the display names exactly the JDK's, at the cost of a stand-in for
  jrt's own build and of `StaticProperty`, the caches, `LazyConstant` and `CDS` in the world.
- **The providers stay jrt's own Java** (TM4's choice), now with jdk26u's provider classes and
  pool: the JDK's adapters load bundles by class name through modules and service loaders; jrt's
  `LocaleData` chains the classes the build has by name, through a generated index.
- **The bundles generated, not dumped**: the JDK build's tool, byte-identical outputs; the
  locale selection a build switch (`JRT_LOCALES`), the default a measured compromise (+7.7 MB).
- **jrt's `Calendar` kept** (with the locale's week data and names) rather than jdk26u's
  `GregorianCalendar`: TM7's cut of `TimeZone.getOffsets` would leave its non-`ZoneInfo` paths
  stubbed, and the oracle's dates pass with it.
- **Constant arrays as data in j2g** (TL1) rather than turning the bundles into resource files:
  the bundles stay the JDK's generated sources, translated as any class; every constant array of
  the world benefits (the JDK's tables too).

## Amendments (accepted by the user 2026-10-11)

Numbered TL (text and locales). All eight were accepted on 2026-10-11 and folded into J2G-SPEC
(§16, "Text and locales") and JRT-SOURCES.md; each says where below. With them the user chose
`none` as the default locale selection of the shipped executables and the freeze (below,
"The default selection").

- **TL1 (J2G-SPEC §7, arrays; §5.9)** A reference array initializer whose elements are, to any
  depth, string literals, null, nested such initializers and immutable locals, with at least 4
  strings, is written as one call of jrt's `ConstRefArray(enc, classes, holes...)`: the tree
  encoded in a Go string, decoded when the expression is evaluated; its strings are interned as
  literals, the locals are evaluated in order before the call. *Accepted 2026-10-11: J2G-SPEC §5.9.*
- **TL2 (J2G-SPEC §4.3, stand-ins, C3)** `java.util.Locale` and `Locale.Category` are translated
  from jdk26u; jrt's hand-written ones become stand-ins (`standin_locale.ae`, for jrt's own
  build), and jrt's `DecimalFormatSymbols` is removed. Replaced stand-ins whose statics jrt's
  hand-written code does not read (j2g's `lazy-standins`: `Locale`, `Locale.Category`) are not
  initialized eagerly. *Accepted 2026-10-11: J2G-SPEC §4.3, §12 (R17).*
- **TL3 (J2G-SPEC §9.1, the manifest; §4.3)** A static or instance method of a hand-written
  class that the program's support code provides counts as jrt's: `System.getProperties()`
  (j2g writes `System_GetProperties__Properties` when `Properties` is translated) and String's
  `chars()` and `codePoints()` (j2g's forwarders to `CharSequence`'s default methods). *Accepted 2026-10-11: J2G-SPEC §9.1.*
- **TL4 (J2G-SPEC §4.1, the inputs; JRT-SOURCES.md, RD4, TM3)** The world takes java.text, its
  providers, `Currency`, `Locale` with `sun.util.locale` and `LocaleEquivalentMaps` (generated),
  `StaticProperty`, the referenced-key caches, `LazyConstant`, `CDS` (natives jrt's: no archive),
  `MatchResult`, the SPIs; and jdk.localedata's CLDR bundles of the selected locales (KIND
  `gensrc:jdk.localedata`, generated by `CLDRConverter` as `make/modules/jdk.localedata/Gensrc.gmk`
  does and compared with the build's), their JRE collation data (KIND `share:jdk.localedata`)
  and jrt's generated index `jdk.internal.jrt.LocaleDataIndex` (KIND `jrtgen`); the selection is
  `JRT_LOCALES` (default 27 locales, `all`, `none`, or tags). The resource data gain
  `currency.data`, the break iterators' rule data and `ubidi.icu`. *Accepted 2026-10-11: J2G-SPEC §4.1, §10.3, JRT-SOURCES.md "Text and locales".*
- **TL5 (J2G-SPEC §4.1, jrt's own Java, K1; TM4 revised)** The locale data are java.base's and
  the selected locales of jdk.localedata, not the root and English alone: jrt's
  `LocaleProviderAdapter` hands out jdk26u's provider implementations; jrt's own
  `sun.util.resources.LocaleData` chains a locale's bundles; `sun.util.cldr.CLDRParentLocales`
  gives the CLDR candidate locales; jrt's `ResourceBundle` gains `Control` (without loading);
  jrt's `Calendar` takes the locale's week data and names. `CLDRBaseLocaleDataMetaInfo`'s
  variant is removed. *Accepted 2026-10-11, the default selection `none`: J2G-SPEC §4.1.*
- **TL6 (J2G-SPEC §4.6, variants)** `sun.util.resources.BreakIteratorResourceBundle`'s
  `handleGetObject` reads the rule data through `Class.getResourceAsStream` (absolute) where the
  JDK reads them from its module. *Accepted 2026-10-11: J2G-SPEC §4.6.*
- **TL7 (jrt; JRT-NOTES.md "Charsets, locales, dates")** jrt's system properties gain
  `user.language=en`, `user.country=US` and `stdin.encoding`; String's Locale overloads apply
  Turkish and Azerbaijani's i (not Lithuanian's rules); jrt's `SoftReference` has the
  constructors a translated subclass calls. *Accepted 2026-10-11: J2G-SPEC §12 (R17).*
- **TL8 (`bin/jrt-convert`'s shape check)** `java/util/Locale.ae` is a known difference: one
  checkcast javac emits for a switch expression of strings and the Java forms do not. *Accepted 2026-10-11: JRT-SOURCES.md "Text and locales".*

## Sources

https://github.com/openjdk/jdk26u at `baf63fb`: `src/java.base/share/classes/java/text/` (the files
JRT-SOURCES.md, "Text and locales", lists), `java/text/spi/`, `java/util/Locale.java`,
`LocaleISOData.java`, `Currency.java`, `java/util/spi/`, `sun/util/locale/`,
`sun/util/locale/provider/` (the provider implementations, `LocaleServiceProviderPool.java`,
`JRELocaleConstants.java`, `CollationRules.java`), `sun/text/`, `sun/text/resources/`,
`sun/util/resources/BreakIteratorResourceBundle.java`, `jdk/internal/icu/text/Bidi*.java`,
`jdk/internal/icu/impl/UBiDiProps.java` and `data/icudata/ubidi.icu`,
`jdk/internal/util/StaticProperty.java`, `Referenced*.java`, `*ReferenceKey.java`,
`java/lang/LazyConstant.java`, `jdk/internal/lang/LazyConstantImpl.java`,
`jdk/internal/misc/CDS.java`, `java/util/regex/MatchResult.java`;
`src/jdk.localedata/share/classes/sun/text/resources/ext/CollationData_*.java`; transcribed in
part: `java/util/ResourceBundle.java` (`Control`), `java/util/Calendar.java`,
`sun/util/resources/LocaleData.java`, `sun/util/locale/provider/LocaleProviderAdapter.java`,
`JRELocaleProviderAdapter.java`, `LocaleResources.java`, `CalendarDataUtility.java`,
`ResourceBundleBasedAdapter.java`, `sun/util/cldr/CLDRLocaleProviderAdapter.java`,
`java/lang/ConditionalSpecialCasing.java` (followed for tr and az); `make/modules/jdk.localedata/Gensrc.gmk`,
`make/modules/java.base/Gensrc.gmk` (`GENSRC_LSREQUIVMAPS`), `Gendata.gmk` (currency data),
`gendata/GendataBreakIterator.gmk`, `make/ToolsJdk.gmk`, `make/CompileToolsJdk.gmk`,
`make/jdk/src/classes/build/tools/{cldrconverter,generatecurrencydata,generatebreakiteratordata,generatelsrequivmaps}/`,
`make/data/cldr/common` (CLDR 48), `src/java.base/share/data/currency/CurrencyData.properties`,
`src/java.base/share/data/lsrdata/language-subtag-registry.txt`. The JDK build's outputs
compared against: `build/linux-x86_64-server-release/support/gensrc/java.base/`,
`support/gensrc/jdk.localedata/` and `jdk/modules/java.base/`.

# Modules: `java.lang.Module` and `Class.getModule` (branch `jrt-module-rps55`)

RPS55 (a) (doc/FULL-SUPPORT-SURVEY.md, "As built: RPS55"): Clojure's `arbace.java.javadoc`
(embedded since REAP4's SL5) fills `*core-java-api*`'s `%s` with `(.getName (.getModule klass))`,
and jrt had no `java.lang.Module`: `Class.getModule` was not in the manifest, so the compiled
namespace's call was j2g's operation-level stub and the evaluator's a missing method.

**What is built.** `go/arbace/jrt/module.ae`: `Module`, a hand-written leaf class (public final,
no interfaces: `AnnotatedElement` is cut with annotations, §12), in the manifest
(`test/jrt/manifest.ae`'s `hand-written`) with four of the JDK's 69 members: `getName`,
`isNamed`, `getClassLoader`, `toString` (the JDK's text: `module java.base`, `unnamed module @`
and the identity hash in hexadecimal). Two instances exist: **java.base**, of the bootstrap loader
(`getClassLoader` null), and the application loader's **unnamed module**. `Class.getModule`
(`GetModule__Module`, beside `getClassLoader`, phase 2b) answers by `classPlace`, the rule
`ClassCastException`'s messages and `getClassLoader` already follow: java.base for the primitive
types and the classes whose names start `java.`, `javax.`, `jdk.`, `sun.`, the unnamed module for
the rest (Arbace's, the compiled namespaces', the run time's); an array is in its element type's.
The rule is exact for the shipped world: every JDK source it translates is java.base's
(`jdk/sources.txt`, 839 of 839) and jrt's own Java (`overlay/jdk/java.base`) is too. Cut classes
(registered by name, no members) are placed by the same prefix rule.

**Not built.** `getDescriptor` (`java.lang.module.ModuleDescriptor`), `getLayer` (`ModuleLayer`),
`getPackages` (a `Set`), `getResourceAsStream`, `canRead`, `isExported`, `isOpen`, `addReads`,
`addExports`, `addOpens`, `addUses`, the annotations: their types are outside jrt or their meaning
is the module system's, which the closed world does not have. A use in translated code is j2g's
stub (`UnsupportedOperationException("j2g: ...")` when reached); at the REPL, Reflector's "No
matching method". **javac's tool world** shares jrt: there `Class.getModule` places
`javax.tools`, `javax.lang.model` (java.compiler's), `javax.xml` (java.xml's) in java.base and
`com.sun.tools.javac` in the unnamed module, not as `jdk/javac/sources.txt` lists them. Its uses
of `getModule` are in plugin, annotation-processor and source-launcher paths
(`BasicJavacTask.initPlugin`, `JavacProcessingEnvironment`, `JavacFileManager.getServiceLoader`'s
`addUses`, `JavacRoundEnvironment`, `MemoryContext`), each followed by a `Module` member jrt
does not have, so they throw as before, one call later; its `ToolProvider` is a variant that does
not ask (`overlay/jdk/javac/variants/ToolProvider.ae`). A table by the sources' lists is RPS80 (b).

**The generated files.** `bin/jrt manifest` regenerated `manifest.edn` (`Class` 58 of 170 JDK
members, `Module` 4 of 69), `manifest_test.ae` and `reflect_tables.ae` (Module's table, Class's
`getModule` entry). `reflect_test.ae`'s `TestClassLoaders` checks both modules (names, loaders,
texts, primitives and arrays).

**RPS80 (b): javac's tool world by a package table (`v2-small-b`, 2026-10-27).** `go/arbace/jrt/module_table.ae` is
generated by `bin/jrt modules` (`--check` compares) from `jdk/sources.txt` and `jdk/javac/sources.txt`: one line
"package module" for each package of a named module but java.base (java.compiler 6 packages, java.xml 35, jdk.compiler
22, jdk.internal.opt 1; 64 lines), read at `init` into a map of packages to `Module` instances, one per module
(`buildPackageModules`, `module.ae`). `Class.getModule` looks the class's package up first (an array's element
class), then falls back to the prefix rule as before: javac's tool world now answers `javax.tools` and
`javax.lang.model` with java.compiler (loader: platform), `javax.xml` and `org.xml.sax` with java.xml (bootstrap),
`com.sun.tools.javac` with jdk.compiler (application loader); the build tools (`buildtools`) are in no table, the
unnamed module as before. The shipped world has none of these packages, so its answers are unchanged.
`classPlace` (the ClassCastException messages) is unchanged. `TestClassLoaders` checks one class of each module.

**CDR4 (b): java.sql and a slice of java.desktop in the shipped world (branch `clojure-cdr`, 2026-11-06;
doc/CLOJURE-DESIGN-REVIEW.md, the user's decision of 2026-11-05).** `test/jrt/jrt_sources.ae`'s
`added-module-sources` (compiled into java.base's tree, KIND `share:MODULE`) gains the java.sql interfaces
`java.sql.Connection` reaches (31 more files with `Date`, `Timestamp`), `javax.xml.transform`'s `Source` and
`Result` (`SQLXML`'s; java.xml), and java.desktop's `java.awt.Point`, `java.awt.geom.Point2D`,
`java.awt.Transparency`, `java.beans.Transient`; jrt's own variants in `overlay/jdk/java.base`: `java.sql.DriverManager`
(no `ServiceLoader`, no caller: `jdk.internal.reflect.Reflection` is not in the world; the `jdbc.drivers` property's
and `registerDriver`'s drivers only), `java.sql.Driver` (no `getParentLogger`: `java.util.logging` is not in the
world), `java.sql.SQLException` (no `AtomicReferenceFieldUpdater`: `setNextException`'s compare-and-set under a
lock), `java.awt.Color` (sRGB only: no `ColorSpace`, no `Paint` but its `Transparency`, no `@ConstructorProperties`).
`bin/jrt modules` now maps a `share:MODULE` file to MODULE (jdk.localedata's excepted), so `Class.getModule`
answers java.sql (platform loader), java.xml and java.desktop (bootstrap) for them as the JDK does: java.sql's
`Date` and `Timestamp` move from java.base to java.sql. Checked light (the conversion is a night's): javac on Arbace
compiles the 42 files patched into java.base against the platform, and repr/java reads them (`Date` and
`Timestamp` byte for byte the committed forms). For Clojure's suite: java.javadoc's `javadoc-url-test`
(`java.sql.Connection`'s module) and java-interop's `test-dot` (`Point`) and `test-bean` (`Color`).

# java.io, zip and jar (JC6b, branch `java-check-jc6b`)

The user's decisions JCS92 (c) and JCS93 (c) (doc/classes/JAVA-CONFORMANCE-SURVEY.md, "Decided
(2026-10-26): JCS90-JCS99", "As built: JC6b"): java.io's classes jrt lacked, then zip and jar, in the
shipped program's world. The rule as elsewhere: jdk26u's own Java into the closure where it is plain
Java over classes jrt has (`test/jrt/jrt_sources.ae`'s `io-sources`, `zip-sources`), variants where
a member reaches what is cut, jrt's own Java where jdk26u's class is mostly native glue, and jrt's
Go only for natives.

## java.io

**Translated from jdk26u** (`io-sources`): `RandomAccessFile`, `DataOutput`, `DataOutputStream`,
`UTFDataFormatException`, `PipedInputStream`, `PipedOutputStream`, `PipedReader`, `PipedWriter`,
`StreamTokenizer`, `PushbackInputStream`, `LineNumberInputStream`, `SequenceInputStream`,
`CharArrayWriter`, `StringBufferInputStream`, `FilterWriter`, the serialization API's
`OptionalDataException`, `NotActiveException`, `WriteAbortedException`, `ObjectInputValidation`,
`InvalidClassException`, `SyncFailedException` (serialization itself stays out, J2G-SPEC §12), and
`DataOutputStream.writeUTF`'s `jdk.internal.util.ModifiedUtf` and
`java.lang.runtime.ExactConversionsSupport`. `DataOutput`, `DataOutputStream`,
`UTFDataFormatException`, `FilterWriter`, `ModifiedUtf` and `ExactConversionsSupport` were javac's
world's (`bin/javac-vendor`'s `base_files`, JN3) and leave its list: javac's tool build has them
from the program's world now.

**`RandomAccessFile`** (variant `overlay/jdk/variants/RandomAccessFile.ae`): its natives read the
descriptor's field through JNI; each is a method over jrt's file table, `jdk.internal.jrt.HostFiles`,
whose `open` gains the modes `READ_WRITE` ("rw": `O_RDWR|O_CREAT`), `READ_WRITE_SYNC` ("rws") and
`READ_WRITE_DSYNC` ("rwd"; both `O_SYNC`: Go's `os` has no `O_DSYNC`, the stronger guarantee is
kept), and `position`, `seek`, `length` and `setLength` (`files.ae`: `length` by the file's `Stat`
when the host's file has one, so a concurrent read's position is untouched as by the JDK's fstat;
`setLength` truncates through the file's `Truncate` and moves a position past the new end to it, as
jdk26u's `setLength0`). The results are the JDK's: a directory refused as "Is a directory" in every
mode, `readBytes0`'s and `writeBytes0`'s null and bounds checks before the descriptor's, "Stream
Closed", "Negative seek offset"; an error's text is the system's reason first letter upper case, as
the C library's `strerror` writes it (`lastErrorText`). The writes take no `Blocker` (a goroutine
blocked in a write pins no carrier); `close` has no channel to close; `getChannel` stays an
operation-level stub (`FileChannel` is NIO's, JCS92 (b)). jrt's `FileDescriptor` gains jdk26u's
`attach` and `closeAll` (the streams sharing a descriptor closed with it), and `FileCleanable` is
jrt's own, registering nothing (no cleaner: a file is closed when its stream is).

**`InputStreamReader`** (jrt's own): the end of the input is seen anew by each read, as jdk26u's
`StreamDecoder` sees it, so a file read to its end that grows is read on (GrowAfterEOF).

## zip

**`Inflater`: zlib's inflate ported to Java** (jrt's own, `overlay/jdk/java.base/java/util/zip/
Inflater.java`), as JN7 ported deflate for `Deflater`: inflate.c's state machine and inftrees.c's
`inflate_table` line by line for the paths jdk26u's `Inflater` takes (the zlib format with window
bits 15 and the check value validated, the raw format, a preset dictionary; not gzip, which
`GZIPInputStream` parses itself, and not `inflate_fast`, whose output and consumption are the slow
path's), each call zlib's `inflate(Z_PARTIAL_FLUSH)` with its result read as jdk26u's `Inflater.c`
reads it (the input used, the output written, finished, the dictionary needed; a data error a
`DataFormatException` with zlib's message, the bytes used before it counted). The alternative the
task named, Go's `compress/flate` behind natives, was not taken: Go's reader pulls its input and
keeps an error, while `Inflater` is pushed input in pieces, says `needsInput` and `getRemaining`
exactly and must stop where its input ends and go on when more is given; that would need a
goroutine per inflater and still differ in when output appears (Go's flate hands output out when
its window fills or a block ends) and in the messages. The port gives zlib's behaviour byte for
byte.

**`Deflater`** moves from `overlay/jdk/javac/java.base` (JN7) to the shipped program's
`overlay/jdk/java.base`, and gains the paths jdk26u's `Deflater` takes that JN7 left out: level 0
(`deflate_stored`), `HUFFMAN_ONLY` (`deflate_huff`), a preset dictionary
(`deflateSetDictionary`, with `PRESET_DICT` and the dictionary's Adler-32 in the zlib header), a
change of level or strategy (`deflateParams`, which jdk26u's glue calls instead of `deflate` while
`setParams` is pending, flushing with `Z_BLOCK` when the compress function or strategy changes),
`deflateReset` keeping the configuration, `_tr_flush_block`'s forced stored block at level 0, and
`ByteBuffer` input and output (through their arrays, else copied; no direct buffers in the Go
build). Checked against the system's zlib 1.3.2 (Python's `zlib`, the same release jdk26u bundles):
the compressed bytes of a 56,904-byte input at levels 1, 3, 6, 9 with each strategy, and at level 0
with the same call pattern, are zlib's byte for byte, and every level and strategy inflates back by
the port (`.tmp/jc6b/z1.ae`, `z2.ae`, `z3.ae`).

**Translated from jdk26u** (`zip-sources`): `Adler32` and `CRC32C` (variants: their bulk updates
are jrt's natives, `checksum.ae`: zlib's adler32, and Go's `hash/crc32` with the Castagnoli table;
the direct buffers' paths cut), `CheckedInputStream`, `CheckedOutputStream`, `DataFormatException`,
`DeflaterInputStream`, `DeflaterOutputStream` (javac's world's until now, `closure.txt`),
`GZIPInputStream`, `GZIPOutputStream`, `InflaterInputStream` (replacing jrt's own of "The JDK's
resource data", which inflated the whole input through Go's `compress/zlib` at its first read; its
native is gone: `CharacterName`'s `uniName.dat` is now read through the port), `InflaterOutputStream`,
`ZipCoder` (variant: its UTF-8 coder's strict decoding and encoding are jrt's own
`jdk.internal.jrt.Utf8Coder`, JavaLangAccess's `newStringOrThrow`/`getBytesUTF8OrThrow` in the JDK),
`ZipConstants`, `ZipConstants64`, `ZipEntry`, `ZipError`, `ZipInputStream`, `ZipOutputStream`,
`ZipUtils` (variant: no `JavaNioAccess`), with `java.nio.file.attribute.FileTime` (ZipEntry's
times) and `java.nio.charset`'s `CharacterCodingException`, `MalformedInputException`,
`UnmappableCharacterException`.

**`ZipFile`** (jrt's own, jdk26u's transcribed, `overlay/jdk/java.base/java/util/zip/ZipFile.java`):
no `Cleaner` (a zip file, its `Source` and its inflaters' streams are released when closed, not
when unreachable), no `PerfCounter`, a `Source`'s key the file's canonical path and modification
time (the JDK's: its file key and attributes, through `java.nio.file`'s attribute views, which jrt
does not have; a missing file is `NoSuchFileException` as there), no Windows branch, and the access
objects of `SharedSecrets` kept by `jdk.internal.jrt.ZipAccess` (jrt's `SharedSecrets` holds
`JavaLangAccess` alone).

**Deflater's bytes** (2026-11-11, the Ghidra case study's A9; `bin/jrt deflate`, the essential step `jrt-deflate`):
the JDK's `Deflater` is jdk26u's libzip over the host's zlib 1.3.2 (`libzip.so` links `/usr/lib/libz.so.1`),
jrt's zlib 1.3.2's deflate ported, so a program's deflated output (Sleigh's `.sla`, through
`DeflaterOutputStream` at the default level) should be the JDK's byte for byte. `test/jrt/deflate.ae` makes a
corpus of Arbace's own from a linear congruential generator (text, zeros, incompressible bytes, packed small
integers, runs up to 300, the sizes around 32 KiB and 64 KiB, 1 MB of text) and deflates it eleven ways
(`DeflaterOutputStream` whole, byte by byte, in chunks, a 64-byte buffer; levels 1 and 9; nowrap; filtered;
Huffman only; a sync flush midway; `GZIPOutputStream`), each row the output's size and SHA-256 and that it
inflates back; `--record` writes the frozen JVM's rows, `test/jrt/deflate-jdk26.edn` (171 rows); `bin/jrt deflate
[EXE]` holds an executable's to them, then the control (each row held to the next row's digest) must fail.
First run (stage 0, 2026-11-11): 171 of 171 equal, 3.7 s, 0.36 GB.

## jar

**Translated from jdk26u**: `Attributes`, `JarEntry` (variant: its copy constructor without the
certificates, java.security's), `JarException`, `JarInputStream`, `JarOutputStream`, `Manifest`,
`JavaUtilJarAccessImpl`; and the `jar:` URL's connection: `java.net.JarURLConnection`,
`sun.net.www.protocol.jar`'s `JarURLConnection` (j2g's rename table: `Jar_JarURLConnection`),
`JarFileFactory` (variant: no Windows branch) and `URLJarFile` (variant: opened at the base
version), `sun.net.util.URLUtil`. **`JarFile`** is jrt's own, jdk26u's transcribed: jars are read as
unsigned (no signature verification: `java.security`'s certificates, PKCS #7 and digests are JCS90's,
deferred), no `ScopedValue`, `Runtime.Version`'s feature numbers as ints (`java.lang.Runtime.Version`
is outside the world, so are the members naming it: `baseVersion`, `runtimeVersion`, `getVersion`,
the four-argument constructor), and `JarVerifier` and `sun.security.util.ManifestEntryVerifier` are
jrt's own, verifying nothing, so that `Manifest` and `JarInputStream` run jdk26u's code.

## Not done

`FileChannel` and `getChannel` (NIO, JCS92 (b)); the cleanup of unreachable streams, zip files and
inflaters (Go's collector, JCS96 (b)); signed jars (JCS90 (b)); the `jrt:` URL (the run-time image);
a multi-release jar opened at the runtime's version; MIME types of `URLConnection.getFileNameMap`
("Files"); `FileInputStream.skip` of a negative count (`:jrt-io`, JCS96 (b)).


# Serialization (CDR10, branch `clojure-cdr`, begun 2026-11-06)

The user's decision of 2026-11-06 (doc/CLOJURE-DESIGN-REVIEW.md, CDR10 (a)): Java serialization in the shipped world,
after CDR5's measurement. Serialization's core is jdk26u's java.io (`ObjectOutputStream`, `ObjectInputStream`,
`ObjectStreamClass`, `ObjectStreamField`, their interfaces and exceptions: 21 files, 12,052 lines); what it needs outside
the world, and jrt's answer to each:

| jdk26u's | used for | jrt's |
|---|---|---|
| `ReflectionFactory.newConstructorForSerialization` | an object made by the first non-serializable superclass's no-argument constructor | `jdk.internal.jrt.SerialAlloc` over `ClassInfo.SerialNew`, which j2g writes per class (below) |
| `Unsafe`'s field offsets | `ObjectStreamClass.FieldReflector`'s reads and writes of fields | `java.lang.reflect.Field`'s `get`/`set` (`setAccessible(true)`) |
| `MethodHandles` | records' deserialization constructors (`RecordSupport`) | the canonical `Constructor`, each component's value taken from the stream by an extractor (`RecordSupport.Ctr`) |
| `ClassValue` and soft references | `ClassCache`, the descriptors' and reflectors' caches | a `ConcurrentHashMap` (the closed world unloads no class) |
| `SharedSecrets`, `JavaLangAccess` | ASCII counts of modified UTF-8; ObjectInputStream's accessors | the loops of `StringCoding`'s; the accessors not set |
| JFR's `DeserializationEvent`, `SerializationMisdeclarationEvent` | events | not raised |
| `Unsafe.storeFence` | `freeze` | none: the graph is handed to another goroutine by a synchronization, which publishes it |

**Staged, checked light (2026-11-06).** `test/jrt/serialization/`: jrt's own Java (`java/io/ClassCache.java`,
`jdk/internal/jrt/SerialAlloc.java`), the variants' maker `variants.py` (jdk26u's `ObjectStreamClass`, `ObjectInputStream` and
`ObjectOutputStream` edited as the table says: `python3 test/jrt/serialization/variants.py /root/jdk26u OUT`, replayable on
jdk26u's next revision) and the natives' Go forms `serial.ae`. javac on Arbace compiles the five files patched into
java.base against the platform (40 classes) and repr/java reads them (7 forms files). They are not in the world yet: the
overlay takes every file of `overlay/jdk/java.base`, and the world would take them before j2g writes `SerialNew`.

**Left (the night's build proves each).** (1) j2g, written (2026-11-06) and inert until `java/io/ObjectStreamClass` is translated (`arbace.j2g.model/serial-super`, `arbace.j2g.decls/serial-new-forms`, the class's init in `arbace.j2g.out`; the namespaces load on stage 0): for each concrete class C of the world that is
Serializable (`m/all-supertypes` has `java/io/Serializable`) and not an enum or a record (they are written by name and
by their canonical constructor), its first superclass S that is not Serializable; when S has a no-argument constructor
accessible to C (public or protected, or package-private in C's package; ReflectionFactory's rule), a function
`C_SerialNew` (`(let [t (addr (lit C))] (.Ctor <S's embedded struct of t> t) t)`: S's constructor body, `this` the
object, as `ctor-forms` calls a super constructor; `Object`'s none), set in `C`'s init as `(.-SerialNew (.Info C_class))`,
written only when `java/io/ObjectStreamClass` is in the world. (2) jrt: `ClassInfo`'s field `SerialNew (func [] [any])`
(`class.ae`), `serial.ae` moved to `go/arbace/jrt`, `ClassInfo.Init` checked as `hasStaticInitializer`'s answer.
(3) The sources: `test/jrt/serialization`'s Java into `overlay/jdk/java.base`, the variants made into it by `variants.py`,
`java/io`'s core among `jrt_sources.ae`'s added sources, then `bin/jrt-convert update`, `bin/j2g-edge update`.
(4) Clojure's types: `arbace.lang`'s Serializable classes (`PersistentVector`, `Keyword`'s `readResolve`, `Var`'s
`writeReplace` and the rest) are Java forms translated as the runtime: their hooks are reached by reflection
(`getDeclaredMethod`), so the member tables must list their private `readObject`/`writeObject`/`readResolve`; a Dyn class
(deftype, defrecord, proxy) has no `SerialNew` (its fields are slots): a defrecord's serialization is the case to build
next (`Compiler$Dyn`'s allocation without constructor). Then Clojure's suite's `serialization` (9 tests) and
`test-proxy-non-serializable`, and Java's `serialization` class.

**In the world (JCS167 (a), the user's decision of 2026-11-07; branch `java-serial`, 2026-11-08).** The staging's
(1)-(3) are built: the Java in `overlay/jdk/java.base` (the variants made by `variants.py`, which now keeps jdk26u's
JavaLangAccess and SharedSecrets calls and leaves ObjectOutputStream unvaried), `serial.ae` in jrt with
`ClassInfo.SerialNew`, the sources in `jrt_sources.ae`'s `serial-sources`; and beyond it, jrt's `Field` writes a final
instance field made accessible (the JDK's rule) and has the typed accessors, j2g's tables list a Serializable class's
serial members, RTA reaches the hooks, `serial-super` follows ReflectionFactory's rule entire, SharedSecrets'
serialization accessors are j2g's, and an interpreted class's allocation is the interpreter's
(`Compiler$CF$Rt.serialPlan`) with j2g's `cfSerialFor` for the world's part. The design, its table of the JVM's
services and jrt's answers, the checks and the night's commands: doc/classes/JAVA-DEFERRED-TRIAGE.md, "As built:
JCS167 (write-ahead)". (4), Clojure's types, is its slice 8.

# The Ghidra demo's unreached sites (branch `ghidra-job4-1203`, 2026-12-03)

Job 3's j2g report (SleighCompile, jrt-gaps-1202's night of 2026-12-02) listed ten members jrt lacked at sites the
program does not run; job 4 (SoftwareModeling's tests) exercises more of the same modules, so they were looked at
before its night. jdk26u (baf63fbe4) is the reference for each.

Filled, each with its test:
- `System.loadLibrary(String)` and `Runtime.loadLibrary(String)` (Arbace's `RT.loadLibrary`): jrt loads no native
  library, so every call fails as jdk26u's `Runtime.loadLibrary0` and `ClassLoader.loadLibrary` fail for a library
  found nowhere: `UnsatisfiedLinkError` "Directory separator should not appear in library name: NAME" for a name
  with a `/`, else "no NAME in java.library.path: PATH" (an application class loader's caller), the property as the
  program set it; `NullPointerException` for null. `UnsatisfiedLinkError` is a stand-in (`test/jrt/standins.ae`).
  The JDK's first restricted call from a module also prints a native access warning naming the caller's class and
  code source (`Module.ensureNativeAccess`); jrt has no caller class there and prints none. `TestLoadLibrary`.
- `ForkJoinPool.helpAsyncBlocker(Executor, ManagedBlocker)` (`CompletableFuture`'s `waitingGet` and `timedGet`, so
  `get` and `join`; `SubmissionPublisher`'s `awaitSpace`): nothing. The JDK's runs the asynchronous tasks queued in
  the caller's work queue before the caller blocks, and does nothing when there is no queue; jrt's pools keep no
  queue (J2G-SPEC §8.4), so there is never a task to help with. `TestHelpAsyncBlocker`.
- `VM.getFinalRefCount()` (`MemoryMXBean.getObjectPendingFinalizationCount`): the objects queued for the thread
  "Finalizer" and not yet taken (`finalize.ae`'s queue), as jdk26u counts the `FinalReference`s enqueued and not yet
  polled. `TestVMFinalRefCount`.
- `VM.geteuid()` (the Kerberos replay cache's `DflCache`): geteuid(2) on Linux, -1 in the box. `CDS.isSingleThreadVM()`:
  false (no archive is dumped). `CDS.keepAlive(Object)` (`ReferencedKeyMap.prepareForAOTCache`, which only an archive
  dump calls): the object kept for the program's life, as jdk26u's list keeps it. `TestVMGeteuidAndCDS`.

Left, and why:
- `System.console()` (log4j's `%highlight` and `%style` converters, Ghidra's `CertTool` and `HeadlessClientAuthenticator`):
  the sites also need `java.io.Console`, which is outside the world. jdk26u returns null unless both standard input and
  output are terminals (the default provider module `java.base` has no `JdkConsoleProvider`, so the built-in
  `JdkConsoleImpl`), and that one needs the console's class with `ProxyingConsole`, `JdkConsoleImpl` and its echo
  native: `java.io.Console` into the world (`jdk/sources.txt`, `bin/jrt-convert update`) is the work, not jrt's
  `System`. Ghidra's test configuration (`generic.log4jtest.xml`) uses neither converter.
- `ForkJoinPool.commonQueue()` (the public hint `CountedCompleter.helpComplete(int)`): its result type
  `ForkJoinPool$WorkQueue` is outside the world as well. jrt's answer would be null (no queues, as the JDK's answer for
  a caller with no external queue), but declaring a `WorkQueue` changes how j2g translates `ForkJoinWorkerThread`
  (its `workQueue` field and constructor), which only a whole-program run checks; the hint does nothing in jrt anyway.
  Since jrt-lacks-1206 `CountedCompleter`'s variant ("The Ghidra demo's G2: three gaps of jrt closed or refused (branch `jrt-lacks-1206`, 2026-12-06)").
- `SharedSecrets.getJavaLangInvokeAccess()` (the foreign memory API's `Utils.makeRawSegmentViewVarHandleInternal`):
  moot; the same site needs `java.lang.invoke.VarHandle`, which is outside the world, so nothing could use the access.
  Since jrt-lacks-1206 a refusal of the overlay's own ("The Ghidra demo's G2: three gaps of jrt closed or refused (branch `jrt-lacks-1206`, 2026-12-06)").
- `SharedSecrets.setJavaUtilConcurrentTLRAccess(..)` (`ThreadLocalRandom$Access`'s static initializer): moot.
  jdk26u runs that initializer only from `SharedSecrets.getJavaUtilConcurrentTLRAccess`, which loads the class by
  `Class.forName`; its callers are `Striped64`, whose variant calls `ThreadLocalRandomProbes` instead
  (`overlay/jdk/java.base/java/util/concurrent/ThreadLocalRandomProbes.java`), and `ScopedValue`, outside the world.
  So nothing in jrt's world runs it, and its interface `JavaUtilConcurrentTLRAccess` is outside the world too.
  Since jrt-lacks-1206 the interface is in the world and the accessors are j2g's ("The Ghidra demo's G2: three gaps of jrt closed or refused (branch `jrt-lacks-1206`, 2026-12-06)").

# The Ghidra demo's G4: the jrt verifications (branch `g4-jrt-1203`, 2026-12-03)

G4 (`analyzeHeadless`'s work on Arbace's Go build; the demo's `plan/G4.md`, §6 and §7 step 3) lists five light verifications of
generic runtime support, A29, A33, A34, A35 and A36. Each is a Java fixture of this repository's own, `test/jrt/g4/`, run by
`test/jrt/g4/check`: repr/java reads it without javac (`bin/repr-java read --no-javac`) and the Arbace executable (stage 0, the
interpreter over the runtime's classes, which are jrt's Go and the JDK's Java translated) runs it; `check --jdk` compiles and runs the
same fixtures on jdk26u's JDK, the reference (each passes there). Seconds each, light. The fixtures judge themselves ("ok" and status
0), as the jtreg tests of `bin/java-check` do.

## As built: G4's A29, a class-path scanner over real jars

**Present.** `test/jrt/g4/ScanJars.java` does what Ghidra's `ClassJar.scanJar` and log4j's and Reflections' scanners do, over jars on
disk, and passes on stage 0 unchanged: a jar the program writes (`JarOutputStream` with a manifest, a directory entry, deflated
classes, a 70,000-byte entry, a stored resource) read back by `new JarFile(File)` (`getName`, `size`, `entries()` in the order written,
`stream()`, `getEntry` with and without the directory's slash, `getJarEntry`, method and sizes, the inflated and the stored bytes, the
manifest's main attributes); `java.class.path`'s split into a jar, an absent jar and a directory, and the control that an absent jar
is the JDK's `NoSuchFileException` and a file that is no zip `ZipException: zip END header not found`; the `jar:` URL over a file URL
(`JarURLConnection`: entry name, jar file URL, content length, the bytes, `getJarEntry`, `getMainAttributes`, the whole jar's URL with no
entry, an absent entry `FileNotFoundException`, and a package's entries listed through the connection's `JarFile`); a directory walk
(`Files.walk`, `File.listFiles`); and a real jar made by the JDK's tools, junit 4.13.2's (389 entries, 730,261 bytes): every entry's
name equal to `unzip -Z1`'s in order, every entry read through `getInputStream` and its CRC-32 and size checked against the central
directory. jdk26u restricts the names in a `JarURLConnection`'s "JAR entry not found" message by default
(`jdk.internal.util.Exceptions`), so the fixture checks its start only. Nothing built.

## As built: G4's A33, thread pools and daemon threads at the end of a program

**Present.** `test/jrt/g4/Daemons.java` leaves what Ghidra leaves at the end of an analysis: a `ThreadPoolExecutor` of named daemon
threads never shut down (eight tasks, a task's uncaught exception ending its worker, the next task served), a
`ScheduledThreadPoolExecutor` of daemon threads running a periodic task and a one-shot, a `java.util.Timer("daemon-timer", true)`, a daemon
thread blocked forever on a queue, a `CompletableFuture`'s common pool (daemon threads), a fixed and a cached pool of non-daemon threads shut
down by their owner and not awaited, and a non-daemon thread still sleeping when `main` returns, with a shutdown hook. It runs as a
program's main does (`arbace -e` calling `Daemons/main`, so `RunMain` is what ends it, not the interpreter's script runner, whose
`System.exit(0)` would hide it) and prints, on stage 0 as on the JDK, the same ten lines in the same order, "main returns", then "non-daemon
done", then "hook ran", status 0, in 1.7 s: the process waits for the non-daemon thread, runs the hook and does not wait for any
daemon (`RunMain`: `WaitNonDaemon`, `runShutdownHooks`; `TestRunMain`'s unit test and `bin/arbace-go --smoke`'s "non-daemon threads at
main's end" are the same mechanism). jdk26u's `ThreadPoolExecutor`, `ScheduledThreadPoolExecutor`, `Executors` and `FutureTask` are
translated (JC5), so their behaviour is the JDK's. Nothing built. What the fixture does not show: the same program with its main
translated by j2g (the executors and `RunMain` are the shipped ones either way).

## As built: G4's A36, the charsets a program meets without jdk.charsets

**Present.** `test/jrt/g4/Charsets.java` does what `CharsetInfoManager` does and more, and passes on stage 0 unchanged: the standard set (US-ASCII,
ISO-8859-1, UTF-8, UTF-16, UTF-16BE, UTF-16LE, UTF-32, UTF-32BE, UTF-32LE) by `forName` (case-insensitive and cached, the aliases `latin1`,
`utf8`, `ascii`), the bytes of a text with a surrogate pair and a euro sign in each (UTF-16's big-endian BOM, a little-endian BOM read),
`getBytes`, `new String`, `encode`, `decode`, `OutputStreamWriter` and `InputStreamReader` with a charset and by name, malformed and
unmappable input replaced and reported (`MalformedInputException`, `UnmappableCharacterException` with their lengths),
`UnsupportedCharsetException`, `IllegalCharsetNameException`, `UnsupportedEncodingException`, and the loop over
`Charset.availableCharsets()`: 68 names, sorted ignoring case, each found by `forName` and its aliases, each with a decoder, each that can
encode with an encoder and a round trip of "A", the single-byte ones decoding all 256 byte values. The world lists 68 charsets, the JDK
limited to `java.se` 60 and the full JDK 173; the eight extra are the ones jdk.charsets' share files compile into java.base here
(ISO-2022-JP, ISO-2022-JP-2, x-PCK, x-eucJP-Open, x-windows-50220, x-windows-50221, x-windows-950, x-windows-iso2022jp), a superset of
the narrow JDK's, on which G4's export is equal (§4's narrow-JDK control). jdk.charsets is not needed. Nothing built.

## As built: G4's A34, a program's own database files

**Present but for one message; built.** `test/jrt/g4/FileStore.java` keeps a store as Ghidra's db package keeps its buffer files
(LocalBufferFile: `RandomAccessFile` "rw" and "r", a header, fixed-size blocks, `setLength` growing and shrinking, `seek`, `readFully`,
the file pointer after a truncation) and LocalFileSystem's index files: the file's `FileChannel` (`getChannel`: positional `read` and
`write` that leave the position alone, `size`, `truncate`, `force`, gather `write`, closing the file closes the channel),
`FileChannel.open` with `Channels.newOutputStream`, `FileOutputStream` appending, `File.renameTo` and `Files.move` over an existing name,
`createTempFile`'s names, `deleteOnExit` (the file is gone when the program ends), a truncated header refused with
`EOFException`. On stage 0 all of it matched the JDK but one text: a write to a file opened read-only said Go's "write PATH: bad file
descriptor" where the JVM's native says "Bad file descriptor" (`java.io.IOException`, the message Ghidra shows a user and a test may
compare). `ioError` (files.ae) now gives `lastErrorText`'s, as `fileErrorText` and the open natives already did (the system's reason,
operation and path dropped, first letter upper case). `TestHostFilesErrorText` (filesystem_test.ae) holds it: a write to a read-only
handle, a read from a write-only one, an absent path, a directory. The fixture passes on the JDK; on stage 0 it passes once an executable
is built with the change (the seed's stage 0 predates it and still prints Go's text).

## As built: G4's A35, generic signatures and final-field writes as gson uses them; Unsafe.allocateInstance built

**Present but for one native; built.** `test/jrt/g4/Binder.java` binds data to classes as gson's reflection does: the generic types of
fields and methods (`getGenericType`, `getGenericReturnType`, `getGenericParameterTypes`: `ParameterizedType` with owner and raw type,
`TypeVariable` with its bounds, `WildcardType` upper and lower bounds, `GenericArrayType`), a type token (an anonymous subclass's
`getGenericSuperclass`, as `TypeToken` captures `List<Map<String,int[]>>`), `getGenericInterfaces`, `toGenericString`, a runtime
annotation read (`@Named`), writes to fields through `Field.set` (a private final instance field after `setAccessible(true)`: written, as
JDK 26 does, with its warning on stderr; a static final and a record's field refused with `IllegalAccessException` and the JDK's text).
All of it passed on stage 0 unchanged. What was missing is the last step of gson's `UnsafeAllocator`, a class without a no-argument
constructor: `sun.misc.Unsafe.allocateInstance` ("jrt lacks jdk.internal.misc.Unsafe.allocateInstance", the jrt manifest had no entry).
Built: `ClassInfo.Alloc` (class.ae), a `func() any` making the class's zero struct, which j2g writes as `C_Alloc` for each instantiated
concrete class (`m/alloc-new?`: not an interface, abstract class, enum or annotation; arbace.j2g.model, decls, out, names) only when the
program reaches `sun.misc.Unsafe.allocateInstance` (RTA's reached set, `:alloc?` in main.ae), so no other program grows;
`Unsafe.AllocateInstance_Class__O` (unsafe.ae) runs the class's initializer, then Alloc, with HotSpot's refusals (null: NullPointerException;
`Class`: IllegalAccessException; a primitive, an array, an interface, an abstract class or a class without Alloc:
InstantiationException of its name); the manifest, its test and the reflect tables regenerated (`bin/jrt manifest`). Tested at the unit
level: `TestAllocateInstance` (reflect_test.ae: a struct made with no constructor, its fields at their defaults, the initializer run
once, each refusal) and j2g's `bin/j2g-unit` case `alloc` (test/j2g/unit/alloc: a class with final fields and a two-argument
constructor, an abstract class and an interface; seven checks: C_Alloc written for the first and not for the others, written
only when the world reaches the method). Not covered: a class the interpreter defines (the REPL's Java forms) has no C_Alloc, so
allocateInstance of it is an InstantiationException there; and no whole-program run of a gson-like program (a build of several
minutes; test/programs/databind's data binder is the natural host, for the translation tier).

## As built: G4's A28, reflective roots by rule

**Built.** Ghidra's `ClassSearcher` finds its 213 extension points by their names (the suffixes of each module's
`data/ExtensionPoint.manifest`: Plugin, Analyzer, ...) and `Class.forName`s them; nothing in the code names the classes, so j2g's reach prunes
them. `program.edn :java :roots-by [RULE ...]`, RULE `{:subtype-of CLASS-or-[CLASS ...] :name-suffixes GLOB-or-[GLOB ...] :concrete BOOL}`
(`test/java/project.ae` checks it: a missing or empty `:subtype-of` or `:name-suffixes`, a fourth key, a non-boolean `:concrete` are errors, with controls
in `test/java/project/controls/roots-by-{bad,key}.edn`), travels as one `roots-by` line of `bin/java-project plan` (only when there are rules, so no
other plan changes) and as `--roots-by RULE` pairs in the read's `WORK/outside.args` (which `bin/arbace-go --build-program` appends to j2g's
arguments and keys the program by). In j2g (`arbace.j2g.meta`: `glob-regex`, `rule-suffixes`, `rule-roots`; main.ae: `--roots-by`, `program-meta`'s
`:rule-suffixes`, `meta-roots`): a rule's suffixes are the lines (trimmed, blank lines and `#` comments dropped) of every resource of the
program (the modules' resources, the JDK's data too) whose path a glob matches (`*` not across a slash, `**` across, `?`); every class of the
program's own (`nm/own-class?`) that is a subtype of one of the `:subtype-of` classes (`env/all-supertypes`), concrete unless `:concrete false`, and whose
simple name (the binary name after the last slash, `Outer$InnerPlugin` whole) ends with a suffix, is rooted with its no-argument constructor and
its initializer: the spec `CLASS#<init>()V`, which `root-keys` takes since A28 (a method named with its descriptor, besides the name alone), the plan's
"no-argument constructor" where the metadata's `CLASS#<init>` roots all of them. The rooted classes are unconditional roots, as the reflective sites' are, and
`report.edn`'s `:roots-by` lists each rule with its suffixes and classes (`--analyze-only`'s `:meta-roots` too). A suffix is a plain suffix, not the
regular expression `ClassSearcher` makes of a manifest line (`Pattern.compile`): a line with a regex metacharacter would not select as there; the manifests in
Ghidra's tree are plain names (a check at the G4 input when the modules' manifests are listed). Tested light: `bin/j2g-unit`'s `roots-by` (the pure
functions and the controls: a class that is abstract, of no listed suffix, not a subtype, no suffix at all) and `roots-by-world` (a world loaded from
`test/j2g/unit/rootsby`, the suffixes read from its `res/data/ExtensionPoint.manifest`, FooPlugin and BarAnalyzer rooted with their no-argument constructors, the
rest not, no rule no root), and `test/java/project/test.bash` (the plan's line, outside.args' pairs, the two controls). Not built: the plan's whole program
`test/programs/plugins` (a scanner loading two plugins by name from its jar, with its unlisted-suffix control): a build of several minutes, left to the
program tier; the reach itself (a rooted class's methods kept) is j2g's existing `root-keys` path, the same as the A6 metadata roots'.

## As built: G4's A37, AtomicReference's updates and accumulations

**Built.** G2's analysis found `AtomicReference.getAndUpdate(UnaryOperator)` missing ("No accessible method": commons-lang3's `ClassUtils$1`
calls it). `AtomicInteger` and `AtomicLong` had the family since n-java-net (their functions are jrt's stand-ins of `IntUnaryOperator`
and its three kin), the arrays (`AtomicIntegerArray`, `AtomicLongArray`, `AtomicReferenceArray`) and the field updaters are jdk26u's own
Java over `VarHandle`, translated; `AtomicReference`, hand-written, had not. `getAndUpdate`, `updateAndGet`, `getAndAccumulate` and
`accumulateAndGet` (atomic.ae) are jdk26u's loops over compareAndSet (the function called again only when the value changed
meanwhile). `UnaryOperator` and `BinaryOperator` are translated interfaces jrt's forms cannot name, so they are stand-ins (test/jrt/standins.ae,
standin_lang.ae: `Apply_O__O`, `Apply_O_O__O`, as `Supplier` and `IntUnaryOperator` are; j2g replaces them by the translated interfaces; the reflect
tables name a parameter's class, which a bare `any` parameter did not satisfy: the first Go test run failed on it); null is a NullPointerException
before anything is called. The four are in `AtomicReference_I` (a subclass's struct promotes them); the manifest, its test and the reflect tables regenerated.
`TestAtomicUpdates` (concurrent_test.ae) holds them, under contention too; `test/jrt/g4/Atomics.java` checks the whole family, the arrays and
the updaters, the adders and accumulators and the marked and stamped references, on the JDK (passes) and on an executable built with the
change (stage 0 predates it: it stops at "No accessible method getAndUpdate").

## Left, designed: the headless java.desktop subset (G4's coordinator list, 2026-12-03; built in part 2026-12-05, below)

Not built on this branch; the reason is the cost of the step it needs, not its difficulty. (java.io.Console, designed here first, is built: "As built:
java.io.Console" below.)

**A32, the headless java.desktop subset.** As G4.md designs it (`:jdk-extra [{:module "java.desktop" :closure {:roots [...]}}]`, A15's mechanism as
java.xml took it), with G2's classes added to G4's 51 initialized: `java.awt.Graphics`, `BufferedImage`, `Desktop`, `javax.swing.Timer`, `SwingUtilities`,
`javax.swing.event.ChangeListener`, `FileNameExtensionFilter` (reached from AbstractGenericTest, SystemUtilities, ClassSearcher, PKIUtils, FileUtilities:
declarations only on 124 of G2's 140 runs). Its cost is the closure (the roots' cut over java.desktop's `src/java.desktop/{share,unix,linux}/classes`, read by
read-jdk with both fronts and nread equal), the variants for the natives (`Toolkit.loadLibraries`, `Color`'s and `Font`'s static initializers, `GraphicsEnvironment`
headless by `java.awt.headless=true`), and a program that exercises it (`test/programs/beans`), each a build of several minutes; the first step is the closure's
report (`bin/java-project read` over a plan of `:jdk-extra` alone, light) to see how much of `BufferedImage`'s and `javax.swing.Timer`'s reach the cut keeps.

**A32, as built in part (branch `g4-a30-1205`, 2026-12-05).** The closure's report answered the question: A3's cut is no
subset of java.desktop. From the 55 roots (G4's 51 initialized as their top-level classes, the value classes, beans editors
and listeners its run loads, G2's seven) javac's type closure over jdk26u's share, unix and linux layers keeps 1,910 of the
module's 2,496 files in one round (X11's peers, Swing's synth and basic look and feels, imageio's TIFF and JPEG plugins,
print, sound), and so does any one root alone: `java.awt.Color` 1,908, `java.awt.Insets` 1,908,
`java.beans.PropertyEditorManager` 1,909 (`bin/java-project sources`, 99 s, 2.6 GiB). So the subset is a measured set, as
java.xml's for Clojure's suite (A15's `:classes`): `test/java/project/jdk-extra/java-desktop-classes.txt`, the 110
java.desktop classes G4's JDK run loaded (census/g4.edn) and G2's seven as their top-level files, less the shipped world's
(`Color`, jrt's variant, `Transparency`, `PropertyChangeEvent`, javax.swing.table's two: CDR4 (b)) and the generated
`sun.awt.resources.awt` (its `awt.properties` a resource), plus the two the sample's JDK run loads beyond them
(`com.sun.beans.finder.ClassFinder`, `sun.swing.SwingAccessor`): 91 files, read by read-jdk with 0 failures (52 s, 1.66
GiB). The rest of java.desktop is declared outside (`:outside [:platform]`, A8): a call into it a stub naming java.desktop.
The plan `test/java/project/jdk-extra/java-desktop.edn` and its variants `java-desktop/` (read by j2g alone, per program:
the shipped world and `gate_key` unchanged): `Toolkit` (`loadLibraries` loads nothing, `initIDs` sets nothing: jrt's
`System.loadLibrary` throws, and every java.desktop static initializer calls `Toolkit.loadLibraries` first), `Font`'s
`initIDs`, `BufferedImage`'s static initializer cut (`ColorModel.loadLibraries`, `initIDs`), `Window.applyResourceBundle(String)`
(jrt's `ResourceBundle` has no `getBundle(String, Module)`) and `TransferHandler`'s two property accessors
(`sun.reflect.misc.MethodUtil` is not in jrt's world: `Method.invoke`, which it is without a security manager). The program
sets `java.awt.headless=true` (`:properties`), so `GraphicsEnvironment.isHeadless` reads the property and the natives the
others guard (`Component`, `Container`, `Window`, `Frame`, `AWTEvent`, `Dimension`, `Insets`: `if (!isHeadless()) initIDs()`)
are never called. The sample `test/programs-pending/beans` (property editors by type, `Dimension`, `Insets`,
`AffineTransform`, a `KeyStroke`, a `FileNameExtensionFilter`; `runs/main.out` the JDK 26 run with
`-Djava.awt.headless=true`) waits for its build. Checked light (`bin/j2g --analyze-only`, the gate's executable of next,
3.1 GiB): with the extension 9,103 classes analyzed, the five variants applied, 0 analysis failures (3 before Window's and
TransferHandler's: `getBundle(String, Module)`, `MethodUtil`), the sample's own code no stub; 575 operations in the set's
classes are stubs into the rest of java.desktop (accessibility, `Rectangle`, `UIManager`, the AWT events, ...), and A14's
ranking over the sample's JDK class list (948 classes, `-Xlog:class+load`) finds stubs only in classes it loads (the
over-approximation: `GraphicsEnvironment`'s font manager, `Toolkit`'s default toolkit, `AWTKeyStroke`'s `KeyEvent` texts),
none on a path the sample's output depends on as read. The control, the sample's forms with java.desktop outside: 0 failures and
every java.desktop use of `Main` a stub naming java.desktop (8: `PropertyEditorManager`, `Dimension`, `KeyStroke`, ...).

The sample's third build (2026-12-05, n2-1205's base `ed6c40ee`) stopped at Go's compile: the guarded natives are never
called but still named, and j2g writes a native method as a call of jrt's Go function (`AWTEvent_InitIDs__V_native`, ...),
which jrt has not for java.desktop's. So the variants give every native method of the set's classes an empty body, as the
JDK's headless library leaves them: the ten `initIDs` (`AWTEvent`, `Component`, `Container`, `Dimension`, `Frame`, `Insets`
and `Window` beside the earlier three), `AWTEvent.nativeSetSource(ComponentPeer)` (no native event to retarget: no peer)
and `SunToolkit.closeSplashScreen` (no splash screen); the source scan of the 91 files finds no other `native`. A plan names
the directory `java-desktop/` (java-project takes its `.ae` files), so a new variant reaches every program. Its other error,
`e.CopyPrivateDataInto_AWTEvent__V` on Go's `any`, was j2g's (doc/go/J2G-SPEC.md): `((AWTEvent) e).copyPrivateDataInto(...)` on a
`MouseWheelEvent`, a class outside the world.

**A32-edt, the event dispatch thread (branch `a32-edt-1206`, 2026-12-06).** G2's round 2 (787 of 793 methods as on the JDK)
left five methods to the subset: ExpiringSwingTimerTest's four (`javax.swing.Timer`'s listener, Ghidra's `GhidraSwingTimer`,
is an `ActionListener`, which the 91 lacked: `EventListenerList.add`'s `ActionListener.class.isInstance(l)` was false, and a
timer that fires needs `ActionEvent`, `TimerQueue` and the dispatch thread) and ThreadedXmlParserTest's
`testDisposeInAnotherThread` (`SwingUtilities.invokeAndWait` reached `Toolkit.getDefaultToolkit`'s
`sun.awt.PlatformGraphicsInfo`, outside). The set takes what the JDK loads for them: the sample
`test/programs-pending/edt` (a `Timer` whose listener is the program's own class fires three times and stops, a one-shot
timer, `invokeAndWait` and `invokeLater` in order, an exception back through `invokeAndWait`, `invokeAndWait` refused on
the dispatch thread) run by the JDK 26 build with `-Xshare:off -Xlog:class+load -Djava.awt.headless=true` loads 92
java.desktop classes, 34 files beyond the 91 (the list's header names them): the dispatch thread, the events, `TimerQueue`,
and the toolkit as the JDK makes it headless: `PlatformGraphicsInfo.createToolkit()` constructs the platform's
`sun.awt.X11.XToolkit` (its X11 part guarded by `isHeadless()`, its `fcManager` a `FontConfigManager`) and
`Toolkit.getDefaultToolkit` wraps it in a `HeadlessToolkit`; `XToolkit`'s static initializer asks for the local graphics
environment, an `X11GraphicsEnvironment` (headless: nothing) in a `HeadlessGraphicsEnvironment`; `Toolkit`'s desktop
properties are a `PropertyChangeSupport` (its subclass `Toolkit$DesktopPropertyChangeSupport` was refused without it, so
that the toolkit's construction was a stub). 125 files. Five variants more: `InputEvent`'s `initIDs` empty (guarded, never
called headless); `X11GraphicsEnvironment.initStatic` without `System.loadLibrary("awt")` (jrt loads none: the JDK's
headless run needs nothing of libawt on this path), headless nothing, else `InternalError` (the JDK: `AWTError`, which is
outside); the natives of `XToolkit` (10), `UNIXToolkit` (8), `X11GraphicsEnvironment` (9) and `FontConfigManager` (3),
X11's, GTK's and fontconfig's, which a headless JDK never calls (libawt_xawt is not loaded), throwing
`UnsatisfiedLinkError` with HotSpot's message, as an unlinked native. Not taken: a variant of `PlatformGraphicsInfo`
returning a toolkit of the subset's own (not the JDK's code), and empty bodies for the X11 natives (a call would answer
silently where the JDK's headless run cannot reach them). `UNIXToolkit`'s static initializer, on a host whose
`WAYLAND_DISPLAY` is set, makes a `WindowAdapter`, outside: a stub there (the JDK's headless run on such a host loads
it). The first symptom was also j2g's, generic (doc/go/J2G-SPEC.md, "Cut classes"): a class of the world implementing an
interface outside it listed the interface's superinterfaces in its place, so `isInstance`, `isAssignableFrom`, `instanceof`
and casts of the interface answered false or threw; they now answer as the JVM. Checked light: gonames 0 over the
sample's world (282 classes of the inputs, 650 cut classes) and the shipped and javac's tool worlds; `bin/j2g
--analyze-only` of the sample, 9,165 classes, the 17 variants applied, 0 analysis failures (3.1 GiB, 6 min); the sample's
own code no stub. The build is the night's.

## The Ghidra demo's G3 items A23-A25 (g3-jrt-1203, 2026-12-03)

Three pieces of generic runtime support the Ghidra demo's G3 plan (A23-A25) asks of jrt, checked in the code first, then
built where missing. None is Ghidra's.

**A23, a library's own service files (a pre-Java 6 SPI): present, a fixture added.** A program's resources reach
`ClassLoader.getResources`/`getResourceAsStream`/`getSystemResourceAsStream` as one entry a `--resources` directory (A5,
`test/programs/resources`), in the class path's order. The same directories' `META-INF/services/S` files are what j2g's
registry (`arbace.j2g.meta/services`, J2G-SPEC §4.1) roots the providers from: once the service interface S is reached
(any use of the class, not a `ServiceLoader` site), each named provider's constructors and static `provider()` are
roots, so a library that reads the file itself and calls `Class.forName(NAME).newInstance()` (relaxngDatatype's
`DatatypeLibraryLoader`, isorelax's `VerifierFactoryLoader`) finds the translated class by name, as a `ServiceLoader` does.
A name no file lists is not translated (`Class.forName` of a constant-less name: `ClassNotFoundException`), and a listed
name no class has is a `ClassNotFoundException` at the loader's call, as the JDK. Nothing needed building.
`test/programs/spi-legacy` is the fixture: two jars with `META-INF/services/legacy.Greeter` (both found by
`getResources`, in order, a comment, a blank line, a duplicate and a missing class in the second), each line instantiated
by `Class.forName(NAME).newInstance()`, an entry no jar has (`legacy.Nothing`: no URL, the negative control) and a
provider no file names (`legacy.Unlisted`: absent). Its Java is in `source/`, converted by `bin/repr-java read`.

**A24, `FileChannel.tryLock` and `lock`: the process's own table only, now the host's lock too.** jrt's
`FileChannelImpl` (overlay/jdk/java.base/sun/nio/ch) kept a table of the process's locks of a file
(`HostFileChannels`, `OverlappingFileLockException` as jdk26u's `FileLockTable`) and no lock of the host: another process
was never refused (its header said so). Built: `HostFiles.tryLock(h, pos, size, shared)` and `unlock(h, pos, size)`,
natives `HostFiles_Lock0_I_J_J_Z__Z_native` and `HostFiles_Unlock0_I_J_J__V_native` (`go/arbace/jrt/filelock_linux.ae`),
the system calls of jdk26u's `FileDispatcherImpl.c` `lock0`/`release0`: `fcntl` with `F_RDLCK` (shared) or `F_WRLCK`, the
range `[pos, pos + size)`, `l_len` 0 for the range to Long.MAX_VALUE, `EAGAIN` and `EACCES` the answer "held by another
process" (`tryLock` gives null, jdk26u's `NO_LOCK`), any other error an `IOException`. `tryLock` takes the table's entry,
then the host's lock, and removes the entry when the host refuses; `release` and a channel's close (`implCloseChannel`,
before the descriptor closes) unlock; `lock` asks the host's lock without waiting and waits itself in 1 to 50 ms
sleeps while the channel is open, so that an interrupt (which closes the channel, `AbstractInterruptibleChannel`) or a
close from another thread ends it as `FileLockInterruptionException` or `AsynchronousCloseException`, where the JDK's
blocking `F_SETLKW` is woken by a signal. One departure under the interface: the locks are open file description locks
(`F_OFD_SETLK`, Linux 3.15), not the process's (`F_SETLK`), so that closing another descriptor of the file (a stream
opened for a read) does not drop the lock, which the JDK's own caveat says it does; a kernel without them (`EINVAL`) is
asked for the process's, as the JDK. Both kinds conflict with the other's locks in another process, so a real JVM and an
Arbace program exclude each other. On TamaGo (the box, `filelock_other.ae`) the host's lock is always free: the guest is
the only process of its files. `AsynchronousFileChannel` (`SimpleAsynchronousFileChannelImpl`) keeps the table alone,
unchanged. The overlay's forms, `jdk/forms/sun/nio/ch/FileChannelImpl.ae` and `jdk/forms/jdk/internal/jrt/HostFiles.ae`,
are `bin/jrt-convert predict`'s read of the two files (16 and 39 lines differ from the committed ones).
Tests: `TestHostFileLock` (`go/arbace/jrt/filelock_test.ae`, `bin/jrt test --package jrt -run TestHostFileLock`): this
process's locks asked by a second process (the test binary run again as the child): an exclusive whole-file lock refused to
exclusive and shared requests, kept when a second descriptor of the file closes, free after the unlock; a shared
range shared by the child and refused to an exclusive request over it, an exclusive range beside it, ranges apart free;
free after the close. `test/programs/file-lock` is the Java level on the shipped build: `tryLock`, the table's
`OverlappingFileLockException`, another process (the executable run again through `ProcessHandle.current().info()`)
getting null, sharing a shared range, waiting in `lock()` until the release, and finding the file free after a release or
a close.

**A25, `ProcessHandle.current().pid()`: present.** `overlay/jdk/variants/ProcessHandleImpl.ae` makes the current handle of
`ProcessHandleImpl.getCurrentPid0` (`os.Getpid`, `go/arbace/jrt/hostproc_linux.ae`) and `isAlive0`; `TestProcessHandles`
(process_test.ae) holds the native to `os.Getpid()` and its parent to `os.Getppid()`, and `info()` (command from
`/proc/PID/exe`, arguments, start time) is the same file's. `test/programs/file-lock` holds the Java level: `pid()`
equal to the kernel's name of the process (`/proc/self`), positive, `isAlive()`.

## As built: java.io.Console (jrt-1203, 2026-12-03)

`System.console()` was `Method not found` for a program (G2's analyze: 140 Ghidra test runs call it). Built as designed in jdk26u's terms, the
JDK run without JLine: **null unless standard input and standard output are both terminals, and then jdk26u's own `JdkConsoleImpl` behind
`ProxyingConsole`**.

- **Natives** (`go/arbace/jrt/console_linux.ae`, `console_other.ae` for the TamaGo and box builds: no terminal): `HostFiles.ttyStatus0()` is the bits of
  `isatty(0)`, `isatty(1)`, `isatty(2)` (1, 2, 4; isatty is `ioctl TCGETS` succeeding), `HostFiles.echo0(on)` sets or clears `ECHO` of descriptor 0's
  termios (`TCGETS`, `TCSETS`) and returns whether it was on, an `IOException` when the attributes cannot be read or set: `Console_md.c`'s
  `ttyStatus` and `echo`. jdk26u's `Console.ttyStatus()` and `JdkConsoleImpl.echo(boolean)` are Java methods over them in the overlays.
- **Overlays** (derived by test/jrt/derive.ae, `bin/jrt-convert derive`; added with `JdkConsole` and `JdkConsoleProvider` to `added-sources`):
  `java/io/Console.java` without the `ServiceLoader.load(ModuleLayer.boot(), JdkConsoleProvider.class)` loop (nothing can provide: the
  `jdk.internal.le` module is not there) and without the `SharedSecrets.setJavaIOAccess` block, replaced by `Console.arbaceConsole()`;
  `JdkConsoleImpl.java` with `isStdinTty` read from `ttyStatus0`, `echo` over `echo0`, and the echo-restoring shutdown hook through
  `Runtime.addShutdownHook` (jrt's `JavaLangAccess` has no `registerShutdownHook`).
- **`System.console()`** is j2g's support function `J2g_SystemConsole` (out.ae; `m/support-call-helpers`, with `m/support-call-roots` for
  `Console.arbaceConsole()`), as `System.getenv()` and `inheritedChannel()` are: jrt's hand-written `System` cannot name the translated `Console`,
  so the call is translated to `Console.arbaceConsole()`, and the REPL's reflection reaches it through an init entry of `System_class`'s
  methods. No stand-in was needed (nothing of jrt's Go names `Console`), and `SharedSecrets` has no `JavaIOAccess` accessor: only the
  Console's own overlay, and `JdkConsoleImpl.passwordConsole()` (sun.security.util.Password), which reads `ttyStatus0` and `System.console()`.
- **Tests.** `TestIsTerminal` (filelock_test.ae: `/dev/null` is not a terminal, `/dev/ptmx`'s master is); the fixture `test/jrt/g4/Consoles.java`,
  run by `test/jrt/g4/check` as `console-null` (stdin and stdout redirected: `System.console() == null`, the same answer twice) and
  `console-tty` (under `script(1)`, both a pseudo-terminal: a console with a writer, a reader, a charset, `printf`, `format` and `flush`
  working), both passing on jdk26u's JDK (`--jdk`) as the reference. `bin/jrt-convert update` wrote jdk/ with the new classes (6 forms files added, java/io.ae and HostFiles.ae changed, 4272 of 4280 equal to the committed forms), read by the 12-01 javac tool javac-9ca3867c (next 7ee3e80f4: see the journal, 2026-12-03).

## As built: IBM-Thai in the extended charsets (jrt-1203, 2026-12-03)

The rule for jrt's extended charsets (jdk.charsets' charsets the Go build holds: `sun.nio.cs.ext.ExtendedCharsets` in overlay/jdk/java.base, 86e39a3fd) widened
by the user on 2026-12-03 from "the charsets jdk26u's tests name" (2026-11-24) to **"those plus the charsets a demo program's own tests name"**. Today that adds
exactly one: **IBM838**, canonical name `IBM-Thai` (aliases `cp838`, `ibm838`, `ibm-838`, `838`; single-byte; `make/data/charsetmapping/charsets` and `IBM838.map` of
jdk26u), which Ghidra's `CharDataTypesRenderTest` asks by `Charset.forName("IBM-Thai")`. Generated as the others are: `ext-charset-gensrc` (test/jrt/jrt_sources.ae)
gains `IBM838`, the extcs step of `bin/jrt-convert`'s generate step makes `sun/nio/cs/ext/IBM838.java` (KIND `gensrc:jdk.charsets`), and `ExtendedCharsets`'
`NAMES` and `newCharset` name it. Fixture: test/jrt/g4/Charsets.java's IBM-Thai block (name, aliases, Thai text's bytes, the 256 bytes decoded: hash and Thai count),
equal to jdk26u's JDK's (`test/jrt/g4/check --jdk charsets`).

## As built: Bundles in the java.properties format (jrt-rbprops-1206, 2026-12-06)

The last non-pass of the Ghidra demo's G2 (792 of 793 methods as on the JDK): `ThreadedXmlParserTest.testBadXml` parses a malformed document and
expects its ErrorHandler's `fatalError`; on Go the handler got nothing, `hasNext()` threw a `RuntimeException` caused by `MissingResourceException:
Could not load any resource bundle by com.sun.org.apache.xerces.internal.impl.msg.XMLMessages`: Xerces formats the message before it calls the handler
(`XMLScanner.reportFatalError` → `XMLErrorReporter.reportError` → `XMLMessageFormatter.formatMessage` → `jdk.xml.internal.SecuritySupport.getResourceBundle`,
which tries the default locale, then en_US, then throws). jrt's own `ResourceBundle` (overlay/jdk/java.base/java/util/ResourceBundle.java) found bundles
in the java.class format alone; `XMLMessages.properties` and its siblings were among the executable's resources (jdk/data, the program's `:jdk-extra`
resources), unread. Every Xerces message, and any library's or program's `.properties` bundle, failed on Go.

**`getBundle(baseName)` and `getBundle(baseName, locale)` now take the default Control's two formats in its order** (`FORMAT_DEFAULT`), in
`newBundle(String)`: the java.class format as before (a class of the bundle name that is a `ResourceBundle` with a public no-argument
constructor), then, when it finds none or fails, the java.properties format, transcribed from jdk26u's `Control.newBundle0` (baf63fb): the
resource `toResourceName(bundleName, "properties")` (`toResourceName0`'s refusal of a name with `://` kept), its stream read by
`new PropertyResourceBundle(stream)` and closed. The resource is found as `Class.getResourceAsStream` finds an absolute name (j2g's support
method over `jrt.ResourceOrPath`: the executable's embedded resources, then `ARBACE_PATH`'s directories), the class path the JDK's `newBundle`
asks the caller's loader for (`loader.getResource`, the application loader for an unnamed module's caller). An `IOException` or
`Properties.load`'s `IllegalArgumentException` (a malformed `\u` escape) answers no bundle, as the JDK's `loadBundle` catches them. The
candidate locales, the parent chain and the fallback-locale rule are unchanged (jdk26u's, transcribed earlier). Not here, as before: the cache,
the other overloads, `Control.newBundle`'s public API and `needsReload`, `Bundles.toOtherBundleName` (he/iw, id/in, yi/ji), and module
encapsulation: a named module's bundle is found by any caller (RD1), where the JDK hides `com.sun.org.apache.xerces.internal.impl.msg` from an
unnamed module's `getBundle`. `PropertyResourceBundle` (jdk26u's, with F16's variant `overlay/jdk/variants/PropertyResourceBundle.ae`: the
stream decoded as UTF-8, else ISO-8859-1), `Properties`, `sun.util.ResourceBundleEnumeration` and `ByteArrayInputStream` were in the shipped
world already (n2's executable a864ac6e5 reads a `PropertyResourceBundle` from a stream), so no class enters the world and `jdk/edge.edn` asks
nothing new (`Class.getResourceAsStream` is the call `BreakIteratorResourceBundle`'s variant makes, TL6). javac's tool world keeps its own
variant of `newBundle` (`overlay/jdk/javac/variants/ResourceBundle.ae`, JN7: the same two formats, the text read as UTF-8), which replaces this
one there.

**The forms.** `jdk/forms/java/util/ResourceBundle.ae` is the overlay read as `bin/jrt-convert` reads it (`bin/repr-java read-jdk --check
--no-javac --origins`, java.base patched, on javac's tool javac-9ca3867c, the one `jdk/provenance.edn` names), the file alone: the same read of
HEAD's overlay (a864ac6e5) gives the committed form byte for byte, so the file needs no context; 1.2 GB, 17 s. `bin/jrt-convert verify`
(`--full`) holds it to a whole conversion. j2g's analysis of the world with it (`bin/j2g --analyze-only`, `J2G_MISSING` on the class): no
failure, no stub, and the questions it asks of the edge (`edge-asked.edn`) the same as over HEAD's form.

**Tests.** `bin/jrt rbprops [EXE] [--copy]` (`make jrt-rbprops`; `test/jrt/rbprops.ae`, its bundles `test/jrt/rbprops/`): eight cases held to
the JDK's answers (a bundle by base name, a locale without its file falling back to the base bundle, the parent chain `Chain_en` → `Chain`, the
fallback locale fr → en_US's, `Locale.ROOT`, a class bundle before a `.properties` file of its name, a missing bundle's exception and message,
`XMLMessages` from the embedded resources); the first five and the missing bundle's are the JDK 26's own run on the same files, the other two
the JDK's rule for a caller that sees the class and the resource. `--copy` proves the logic before a build: the committed
`jdk/forms/java/util/ResourceBundle.ae`'s `getBundle(String, Locale)` and `newBundle`, as the forms have them, interpreted on any executable as a
class `java.util.RbCopy` (three mechanical replacements, as the interpreter reaches only the compiled classes' public members:
`Control.INSTANCE` is `Control.getControl(FORMAT_DEFAULT)`, the same instance; `newBundle` the copy's; the protected `setParent` a link the
descriptions walk). Negative controls: the cases on HEAD's executable (n2 a864ac6e5) fail 6 of 8 (the class bundle and the missing bundle
pass, as they must); `--copy --cut` (newBundle's java.properties format cut, HEAD's behaviour) must fail, and fails; each case held to the next
case's answer must fail, and fails. The build's proof is the pending sample `test/programs-pending/rbprops` (its program's own bundles from
`res/`, a class bundle, a missing one, then Xerces' fatal error on `<a><b>text</a>` through a SAX `ErrorHandler`: "The element type "b" must be
terminated by the matching end-tag "</b>"."; `runs/main.out` the JDK 26's run) and `bin/jrt rbprops` on the shipped executable a build of the
change makes.

**review-1206 (2026-12-06).** `newBundle`'s java.class format finds the class as jdk26u's `Control.newBundle0` does, by `loader.loadClass`,
which does not initialize it: `Class.forName(name, false, null)` (jrt's registry, the built-in loaders' class) in place of `Class.forName(name)`,
so a class of a bundle's name that is no `ResourceBundle` stays uninitialized and its `.properties` file is the bundle; a bundle class is
initialized by its construction, as on the JDK. A ninth case holds it (`rbtest.Init`, defined by the interpreter, whose initializer sets a
property, and `test/jrt/rbprops/rbtest/Init.properties`; the JDK 26: `PropertyResourceBundle`, the class uninitialized); with HEAD's form
(`--copy` of a864ac6e5..0e0931edf's `ResourceBundle.ae`) it fails, `initialized="yes"`. The check pins the default locale to en_US, the JDK
run's (jrt's default is en_US whatever the host's; the JDK's follows the host's, and the fallback cases depend on it): `--default-locale TAG`
sets another, and `bin/jrt rbprops` runs the cases under fr_FR as a third negative control, which must fail (8 of 9 pass: the fallback
locale's case). The form is the overlay read alone as before (`read-jdk --check --no-javac --origins`; HEAD's overlay so read gives HEAD's
form byte for byte); the only change is `(Class/forName name false nil)`.

**jvm-lookup-1224 (2026-12-24).** The loader first. `newBundle(name, loader, cause)` is the default Control's `newBundle0` of the two formats
through the loader given, else the caller's (`callerLoader`, by `StackWalker`; the overloads with a Control too, which passed the system
loader); what it fails with is kept and is the `MissingResourceException`'s cause, as the JDK's (`CacheKey.setCause`). Only what the loader
does not find is asked of the runtime: a class of the registry whose loader is the bootstrap one, then `Class.getResourceAsStream`'s resource.
The registry was asked first, so of two loaders each with a class `Msg` the second got the first one's bundle, in silence. Four cases more in
`test/jrt/rbprops.ae`: a loader's own class of a name another has defined, another loader's class asked of one that does not find it (both fail on an
executable built before), and, `--copy` alone, the two overloads with a Control by their caller's loader. `--copy` now takes `getBundle0`,
`newBundle`, `keepCause` and `throwMissingResourceException` from the forms, and passes 13 of 13. javac's tool world has `StackWalker` (its executable holds the class: `com.sun.org.slf4j.internal.Logger`
uses it); its variant of `newBundle` takes the cause and still asks the registry.

# The Ghidra demo's G2: three gaps of jrt closed or refused (branch `jrt-lacks-1206`, 2026-12-06)

The G2 program's j2g runs (rounds 2 and 3 of n2-1205's night, `.tmp/night/junitg2-3/jrt-lacks.txt`) listed three methods whose
missing parts include a "jrt lacks": each would throw `UnsupportedOperationException` "j2g: ..." (J2g_Missing) if reached. Job 4's
notes above had left them as unreached hints; here each is closed as jdk26u (baf63fb) answers, or refused on purpose. j2g's
`:unavailable` (the report's methods with missing parts) is what the G2 tooling filters for "jrt lacks".

## As built: CountedCompleter.helpComplete(int), a variant

`overlay/jdk/variants/CountedCompleter.ae`: `helpComplete(maxTasks)` does nothing. jdk26u's takes the caller's work queue (a
`ForkJoinWorkerThread`'s `workQueue`, else `ForkJoinPool.commonQueue()`, the common pool's external queue for the caller's probe) and
runs up to `maxTasks` of the queued tasks this task's completion waits on, and does nothing when there is no queue. jrt's pools keep no
queue (J2G-SPEC §8.4: a task given from outside runs in a worker of its own, a forked task in a new worker or the forking thread), so
the JDK's answer for a caller with no queue is the only one: the same reasoning as `ForkJoinPool.helpAsyncBlocker` (job 4).
`ForkJoinPool$WorkQueue` stays outside the world, and jrt's `ForkJoinPool` gets no `commonQueue()` (its result type would need the
queue's declaration, which changes `ForkJoinWorkerThread`'s translation). The hint's callers (`CountedCompleter`'s users that help
before joining) then join as before; the result is the same, the caller only does not run the tasks itself.

## As built: ThreadLocalRandom$Access, the access in the world

`jdk.internal.access.JavaUtilConcurrentTLRAccess` (jdk26u's interface, three methods) joins the closure (`test/jrt/jrt_sources.ae`'s
`tlr-access-sources`; `jdk/forms/jdk/internal/access/JavaUtilConcurrentTLRAccess.ae`, `jdk/sources.txt`), and
`arbace.j2g.model/serial-accessors` maps it to `java/util/concurrent/ThreadLocalRandom$Access`: j2g writes SharedSecrets'
`setJavaUtilConcurrentTLRAccess` and `getJavaUtilConcurrentTLRAccess` in the program's support code, the getter initializing
`ThreadLocalRandom$Access` first when the access is not set (jdk26u's `Class.forName("java.util.concurrent.ThreadLocalRandom$Access",
true, null)`), as for `JavaNioAccess` and the serialization accessors. `ThreadLocalRandom$Access`'s initializer and its anonymous access
are translated as jdk26u wrote them. `Striped64`'s variant keeps calling `ThreadLocalRandomProbes` (the same three package-private
methods); `ScopedValue`, the other caller, is outside the world.

## As built: Utils.makeRawSegmentViewVarHandleInternal, a refusal

Not faithful, and not possible: the foreign memory API's layouts' var handles (`ValueLayout.varHandle()`, `MemoryLayout.varHandle(...)`,
`LayoutPath`'s) are `java.lang.invoke.VarHandle`s made by `JavaLangInvokeAccess.memorySegmentViewHandle` (the `VarHandleSegmentAs*`
classes, LambdaForms), and `VarHandle` is outside the Go build: j2g turns only the constant var handles of §8.5 into atomic operations.
The derived overlay of `jdk.internal.foreign.Utils` (test/jrt/derive.ae; java-design-1122's static initializer as before) now replaces
the method's body with `throw new UnsupportedOperationException("a memory segment's var handle (java.lang.invoke.VarHandle is not in
the Go build)")` (its combinator branch's refusal folded into it), so a program that asks a layout for its var handle gets that message
rather than j2g's "jrt lacks jdk.internal.access.SharedSecrets.getJavaLangInvokeAccess()". The method's descriptor still names
`VarHandle`, so j2g still lists it (and `Utils$1VarHandleCache`) as missing `java.lang.invoke.VarHandle`, which is the class this
refusal names; no "jrt lacks" remains. The segments' own accessors at a value layout (`MemorySegment.get/set`, java-design-1122's
`AbstractMemorySegmentImpl` overlay) need no var handle and are unchanged.

## Checks

- `bin/j2g-unit`'s `test-jrt-lacks-1206` (`J2G_UNIT_ONLY=jrt-lacks-1206`, about 50 s, under 1 GB): the TLR accessor's entry and its
  `j2g-static?` with its control (not j2g's without the interface); `CountedCompleter`'s form translated with the variant, `helpComplete`
  with no missing part, and without it (control) J2g_Missing at `ForkJoinPool$WorkQueue`; `ThreadLocalRandom$Access` with the interface
  in the world: no missing part, its initializer calling the support setter, and without it (control, HEAD's world) J2g_Missing at the
  interface; Utils' method cut from the committed form and reached from `makeRawSegmentViewVarHandle`: only its descriptor's classes
  missing, and HEAD's form (control, the fixture `test/j2g/unit/jrtlacks/Utils-jdk26u.ae`) missing "jrt lacks ...
  getJavaLangInvokeAccess()". Each control is HEAD's behaviour.
- `bin/jrt-convert predict jdk/internal/foreign/Utils.java jdk/internal/access/JavaUtilConcurrentTLRAccess.java` (under the big lock at
  6 GiB, 18 min): its read gives the committed forms byte for byte; vet: every variant (153, `CountedCompleter`'s among them) and the
  changed classes ok but SHA3.ae (refused as on HEAD's forms, not this change's); j2g's analysis 0 failures, the only stubs of
  J2G_MISSING's three classes the two `VarHandle` signatures above, where the same analysis of HEAD's tree (0e0931edf) has five
  (`ForkJoinPool$WorkQueue` in CountedCompleter, `JavaUtilConcurrentTLRAccess` in ThreadLocalRandom$Access, `VarHandle` and
  `JavaLangInvokeAccess` in Utils, `VarHandle` in Utils$1VarHandleCache).
- The edge: the two analyses' `edge-asked.edn` differ by one line, `jdk/internal/access/JavaUtilConcurrentTLRAccess` no longer asked (now
  translated), which `jdk/edge.edn` answers (the gate builds' runs ask it today): `bin/j2g-edge verify` will differ until `bin/j2g-edge
  update` after a gate build of the change (it also rewrites javac's edge, whose world may still ask the interface).
