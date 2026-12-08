# java.base complete: survey and plan (JB0)

Status: survey and plan, 2026-12-07 (JB0, the measure and survey that open the plan). This is a design document with its
measurements. No code under `arbace/`, `go/`, `overlay/` or `jdk/` changed. The files written are this one, the two coverage
records (`doc/go/java-base-coverage.edn` regenerated, `doc/go/java-base-coverage-program.edn` new), JB0's scripts
(`test/jrt/jb0/`) and a journal entry. Nothing here is adopted: the decisions are the user's, as proposals JBS1-JBS12 (§7).
The milestones are JB1-JB8 (§6).

## The user's decisions (2026-12-07)

- **API complete first, then behaviourally complete.** JB1-JB5: every public member of java.base's 58 exported packages is
  provided, or is in a recorded by-design class. JB6-JB7: every java.base-area jtreg test the JDK passes also passes on Arbace,
  or is classed.
- **Only JB0 starts now.** JB1 onward waits until the current goal (doc/AGENDA.md, "The goal") and RISC-V's RV9 land.

Naming: the milestones JB0-JB8 and the proposals JBS1-JBS12 are this plan's. The amendments "JB1"-"JB5" of 2026-10-10
(doc/go/JAVA-BASE.md, "java.util completed"; J2G-SPEC §16) are an older, unrelated series; where this document means them it
says "the amendment JB1 of 2026-10-10".

Base: branch `jb0-1207` from `mac/n3-1206` `0968371e5`. Stage 0 the main checkout's, hard-linked (`bin/seed --kept`, `--link`).
The shipped build measured is the gate's build at n3's key, `.tmp/gate-exe/5a068f151ea39a525a78/amd64` (commit `0968371e5`).
jdk26u is `/root/jdk26u` at the platform's pin (`baf63fbe42b8`, JDK 26.0.2.1), read only.

## Summary

- **The API.** java.base's 58 exported packages hold **1,636 API classes** (1,392 top-level) with **17,546 members**. The Go
  build has **1,556 classes** (1,487 translated, 46 of them from jrt's own Java; 69 hand-written); **80 are not in Go** (12 cut
  names, 68 absent), 55 of them top-level.
- **The members.** A program that names the API gets **16,744 members (95.4%)**: 98.9% of the classes in Go. The shipped
  build provides 16,724 (95.3%): the 20 more are protected members nothing in the shipped world reaches, which the program's
  roots translate without a failure. **802 members are not provided**: 614 of the 80 classes not in Go, 168 absent from classes
  in Go (six hand-written classes hold 80 of them: `ForkJoinPool`, `ForkJoinTask`, `ClassLoader`, `Module` and the two
  reentrant locks), 20 of outside type, 10 partial. About **45 are by design** (§5.7), so JB1-JB5 must provide about **757**.
- **The record.** `doc/go/java-base-coverage.edn` (2026-10-11: 55.9%) is regenerated on the same terms (95.3%), and
  `doc/go/java-base-coverage-program.edn` added beside it (95.4%): the REPL's availability and a program's (§2.3).
- **Natives.** The 696 native methods of java.base's class files are all accounted for: 49 jrt's natives, 92 given Java bodies
  by jrt's own Java or variants, 191 in jrt's hand-written classes, 192 replaced with their class by jrt's own Java (most of
  them now `jdk.internal.jrt.Host*` natives), 12 cut by variants, 4 unreachable (`CDS`'s dump side), 156 of absent classes
  (31 of them `VarHandle`'s). Of the 79 API natives every one of a class in Go is provided but `System.mapLibraryName`.
- **The top gaps** (members): the non-ISO calendars 210; the module system 178 (`java.lang.module` 148, `ModuleLayer`,
  `Module`'s 11); `VarHandle` and the rest of `java.lang.invoke` about 140 (G5's most named missing class, 54 references);
  the hand-written concurrent classes' monitoring members 58; structured concurrency 31; reflection's annotation members 24;
  the cut errors and annotations, `ClassValue`, the SPI interfaces, PEM, `java.lang.runtime`'s bootstraps, Java 26's helpers
  (`LazyCollections`, `CharBufferSpliterator`), JFR's events (the 10 partial members' causes) as closed-world trivia.
- **Behaviour.** The java.base area (`test/jdk/java/{io,lang,math,net,nio,security,text,time,util}`, `javax/{crypto,net,
  security}`) has about **4,800 jtreg tests**. The conformance check runs **1,607** of them today (the plain-run categories);
  **1,591 pass interpreted, 1,594 compiled** (99%), every other one classed. About 2,450 need TestNG, JUnit or `/test/lib`
  (JB6, JC7's frameworks), and up to about 600 more need VM options or a second VM.
- **Plan.** JB1-JB5 (API complete) **13.5-22 days**, JB6-JB8 (behaviourally complete and in the gate) **14-26 days**; JB1
  and JB2 independent, JB4 alone (it changes j2g's translation of calls), three runtime merges and one re-seed (JBS10).
- **Recommended:** JBS1 (a) the exported API alone; JBS2 (a) six by-design classes recorded as data; JBS3 (a) VarHandle over
  jrt's Go atomics, j2g translating access modes; JBS9 (a) the boot layer as data j2g writes from the platform's descriptors.

## 1. Method

Four measurements, each reproducible from the checkout and jdk26u (the scripts in `test/jrt/jb0/`, Python 3 with no
dependencies, and `bin/jrt-coverage`):

1. **The API from the class files** (`test/jrt/jb0/classfiles.py`). java.base's exploded class files in jdk26u's build tree
   (`build/linux-x86_64-server-release/jdk/modules/java.base`, 7,432 classes) read without a JVM; the exported packages from
   `src/java.base/share/classes/module-info.java` (58 unqualified `exports`). An API class is a public top-level class of an
   exported package or a public or protected member class of an API class (protected only in a non-final outer class), not
   synthetic, anonymous or local; an API member is public, or protected in a non-final class, neither synthetic nor a bridge.
   These are `test/jrt/jrt_coverage.ae`'s rules (it reads them by reflection on the running JDK 26); both give **1,636 API
   classes**, of which **1,392 are top-level**.
2. **The coverage records** (`bin/jrt-coverage`, on the frozen JVM by hand as its header says): every API class and member
   classified by what a j2g output provides (doc/go/JAVA-BASE.md, "Method"): once on the shipped build's j2g output (the gate's
   build at n3's key), once on the whole-java.base program's (below).
3. **The whole-java.base program** (`test/jrt/jb0/program.py`, then j2g). A user's program (doc/go/BUILD.md, "A user's
   program") whose entry `jb0.Main` prints a line and whose native-image metadata (`resources/api/META-INF/native-image/jb0/
   reflect-config.json`; J2G-SPEC §4.1, "Roots from a program's metadata") roots every one of the 1,636 API classes: its
   initializer, every public method and constructor, by name every protected method and constructor (j2g's `root-keys` roots a
   named method whatever its access), its API fields registered. Translated by `bin/j2g --program --entry jb0.Main --input java
   --java-namespaces java --resources resources/api`, as `bin/arbace-go --build-program` calls j2g for a program of Java forms,
   but without `--input $base_aot` (the base's compiled namespaces): those are Arbace's own namespaces compiled to Java forms,
   which reach java.base only through its public members, which every `--program` run roots anyway (J2G-SPEC §10.6, the REPL's
   world); leaving them out keeps the run at 8.1 GiB peak (8 minutes: 8,832 classes analyzed, 8,691 classes and 74,175 methods reached) rather than a gate build's 20 GiB, with the same jrt. The program's Go was **not built**: the host's disk stood at 93% (15 GB free) when j2g finished, with a gate and four
other heavy jobs running, and a build of the jrt package (the program's 418 MB of forms printed, Go's objects for it) would have
taken several GB more; JB8 makes the Go build part of the weekly step (JBS4). What the build would check is that j2g's output
compiles; every method of the program but the 104 with missing parts (below) is j2g's ordinary translation, the same
translation the shipped build compiles daily for 15,435 of these members.
4. **The natives** (`test/jrt/jb0/natives.py`): every native method of java.base's class files (696), classified against the
   forms (`jdk/forms`, with jrt's own Java), the variants (`overlay/jdk/variants`), jrt's hand-written classes and natives
   (`go/arbace/jrt`, its manifest) and the program's stubs (§3).

The jtreg counts of §4 are from the conformance records (`test/java/check-{interp,compiled}.edn`) and a scan of jdk26u's
`test/jdk` (each `@test` block's `@run` and `@library` tags).

## 2. The measured inventory

### 2.1 Types

java.base exports **1,636 API classes** in 58 packages: **1,392 top-level** and 244 public or protected member classes. Per
class, what the Go build has (the shipped record; the program record is the same per class, §2.3: rooting members adds no
class):

| | top-level | member classes | all |
|---|---:|---:|---:|
| translated from jdk26u's source | 1,245 | 196 | 1,441 |
| translated from jrt's own Java (`overlay/jdk/java.base`) | 35 | 11 | 46 |
| hand-written in jrt (`go/arbace/jrt`, its manifest) | 57 | 12 | 69 |
| **in Go** | **1,337** | **219** | **1,556** |
| cut (a name the evaluator needs, no members) | 12 | 0 | 12 |
| absent | 43 | 25 | 68 |
| **not in Go** | **55** | **25** | **80** |

The main session's count this morning (1,385 public top-level types from the sources; 1,270 forms or overlay, 54 hand-written
only, 61 neither) differs by a few classes, a difference of method: sources against class files (the build's generated sources
among them), and here the 12 cut names are counted as not in Go, as `bin/jrt-coverage` counts them.

The 80 classes not in Go, by package (members in parentheses):

| package | classes | members | the classes |
|---|---:|---:|---|
| `java.time.chrono` | 12 | 210 | the Hijrah, Japanese, Minguo and Thai Buddhist `Chronology`, `Date`, `Era` |
| `java.lang.module` | 19 | 148 | all of it: `Configuration`, `FindException`, `InvalidModuleDescriptorException`, `ModuleDescriptor` and its 11 member classes, `ModuleFinder`, `ModuleReader`, `ModuleReference`, `ResolutionException`, `ResolvedModule` |
| `java.lang.invoke` | 7 | 109 | `VarHandle` (cut), `VarHandle$AccessMode`, `VarHandle$VarHandleDesc`, `ConstantBootstraps`, `MethodHandleProxies`, `SwitchPoint`, `MethodHandles$Lookup$ClassOption` |
| `java.lang` | 15 | 55 | cut: `BootstrapMethodError`, `ClassCircularityError`, `ClassValue`, `EnumConstantNotPresentException`, `LayerInstantiationException`, `ModuleLayer`, `NoSuchFieldError`, `Override`, `SuppressWarnings`, `UnknownError`, `UnsupportedClassVersionError`; absent: `Enum$EnumDesc`, `IO`, `ModuleLayer$Controller`, `System$LoggerFinder` |
| `java.util.concurrent` | 9 | 31 | `StructuredTaskScope` and its 6 member classes, `StructureViolationException`, `ForkJoinPool$ForkJoinWorkerThreadFactory` |
| `java.lang.foreign` | 4 | 25 | `FunctionDescriptor`, `Linker`, `Linker$Option`, `SymbolLookup` |
| `java.security` | 3 | 17 | `PEMDecoder`, `PEMEncoder`, `SecureClassLoader` |
| `java.net.spi` | 3 | 6 | `InetAddressResolverProvider` (+ `Configuration`), `URLStreamHandlerProvider` |
| `java.util.spi` | 3 | 6 | `AbstractResourceBundleProvider`, `ResourceBundleControlProvider`, `ResourceBundleProvider` |
| `java.lang.runtime` | 2 | 3 | `ObjectMethods`, `SwitchBootstraps` |
| `java.io` | 2 | 2 | `CharConversionException`, `Serial` |
| `java.lang.reflect` | 1 | 2 | `InaccessibleObjectException` |
| **all** | **80** | **614** | |

The Ghidra demo's G5 build (58,700 classes reached) named 51 classes of java.base that its world lacked (`:missing` of its
`report-build2.edn`): 33 of them API classes of this list (`VarHandle` 54 references, `CharConversionException` 15, `ModuleLayer`
3, `VarHandle$VarHandleDesc` 3, seven of the calendars, the cut errors and annotations, `java.lang.module`'s `ModuleDescriptor`,
`ModuleFinder`, `Configuration`, `ModuleReference`, `ModuleDescriptor$Builder` and `$Modifier`, FFM's four, `ClassValue`,
`Enum$EnumDesc`, `ConstantBootstraps`, `VarHandle$AccessMode`), and 18 internal ones (`jdk.internal.invoke.MhUtil` 19,
`ForkJoinPool$WorkQueue` 5, `jdk.internal.event.FileReadEvent` 5 and `FileWriteEvent` 4, `jdk.internal.reflect.Reflection` 5,
`jdk.internal.util.Architecture` 5, `java.util.LazyCollections` 2 and `$LazyList`, `sun.nio.ch.DirectBuffer` 2,
`java.nio.CharBufferSpliterator`, `jdk.internal.access.JavaUtilConcurrentTLRAccess` 2 and `JavaLangInvokeAccess`,
`jdk.internal.reflect.ReflectionFactory`, `sun.net.InetAddressCachePolicy`, `sun.net.dns.ResolverConfiguration`,
`sun.security.provider.VerificationProvider`, `sun.text.DictionaryBasedBreakIterator`, `jdk.internal.icu.text.BidiWriter`).

### 2.2 Members

**17,546 API members** (13,649 methods, 1,597 constructors, 2,300 fields). The program record (the shipped record differs only
in its 20 stubs, §2.3):

| | members | of the classes in Go |
|---|---:|---:|
| translated with their bodies | 15,455 | 15,455 |
| hand-written in jrt | 1,279 | 1,279 |
| partial (translated; an operation names a class outside the world and throws when reached) | 10 | 10 |
| **provided** | **16,744 (95.4%)** | **16,744 of 16,932 (98.9%)** |
| outside type (the descriptor names a class outside the world: `VarHandle`, `ModuleLayer`) | 20 | 20 |
| absent from a class in Go | 168 | 168 |
| of a class not in Go (cut 84, absent 530) | 614 | |
| stub | 0 | 0 |
| **not provided** | **802** | **188** |

By kind: methods 12,965 of 13,649 (95.0%), constructors 1,546 of 1,597 (96.8%), fields 2,233 of 2,300 (97.1%).

By package family (the program record; every package in `doc/go/java-base-coverage-program.edn`):

| family | classes | in Go | members | provided | % | not provided |
|---|---:|---:|---:|---:|---:|---:|
| `java.util` (with `jar`, `zip`, `spi`, `random`) | 180 | 177 | 2,695 | 2,672 | 99.1% | 23 |
| `java.lang` | 129 | 114 | 2,226 | 2,117 | 95.1% | 109 |
| `java.util.concurrent` (with `atomic`, `locks`) | 111 | 102 | 1,719 | 1,628 | 94.7% | 91 |
| `java.lang.classfile` | 220 | 220 | 1,628 | 1,628 | 100.0% | 0 |
| `java.time` | 70 | 58 | 1,565 | 1,355 | 86.6% | 210 |
| `java.security` | 206 | 203 | 1,307 | 1,290 | 98.7% | 17 |
| `java.io` | 86 | 84 | 922 | 920 | 99.8% | 2 |
| `java.net` | 71 | 68 | 774 | 765 | 98.8% | 9 |
| `java.text` | 41 | 41 | 580 | 580 | 100.0% | 0 |
| `javax.crypto` | 62 | 62 | 407 | 407 | 100.0% | 0 |
| `java.nio.file` | 74 | 74 | 405 | 405 | 100.0% | 0 |
| `java.nio` | 14 | 14 | 365 | 365 | 100.0% | 0 |
| `java.lang.reflect` | 34 | 33 | 347 | 324 | 93.4% | 23 |
| `javax.net` | 45 | 45 | 338 | 338 | 100.0% | 0 |
| `java.lang.invoke` | 25 | 18 | 331 | 196 | 59.2% | 135 |
| `java.nio.channels` | 62 | 62 | 323 | 323 | 100.0% | 0 |
| `java.util.stream` | 21 | 21 | 300 | 300 | 100.0% | 0 |
| `java.lang.foreign` | 25 | 21 | 261 | 233 | 89.3% | 28 |
| `javax.security` | 43 | 43 | 209 | 209 | 100.0% | 0 |
| `java.math` | 4 | 4 | 177 | 177 | 100.0% | 0 |
| `java.lang.constant` | 12 | 12 | 168 | 168 | 100.0% | 0 |
| `java.lang.module` | 19 | 0 | 148 | 0 | 0.0% | 148 |
| `java.nio.charset` | 13 | 13 | 109 | 109 | 100.0% | 0 |
| `java.util.regex` | 4 | 4 | 82 | 82 | 100.0% | 0 |
| `java.util.function` | 43 | 43 | 79 | 79 | 100.0% | 0 |
| `java.lang.annotation` | 12 | 12 | 35 | 32 | 91.4% | 3 |
| `java.lang.runtime` | 3 | 1 | 24 | 21 | 87.5% | 3 |
| `java.lang.ref` | 7 | 7 | 22 | 21 | 95.5% | 1 |
| **java.base** | **1,636** | **1,556** | **17,546** | **16,744** | **95.4%** | **802** |

Of the 802, about 45 are by design (§5.7); the rest, about 757, are JB1-JB5's work: 210 the calendars, 148 + 30 the module
system (`java.lang.module`, `ModuleLayer` and its controller, `Module`'s 11, the module overloads), about 140 `java.lang.invoke`
and `VarHandle`'s users, 31 structured concurrency, and about 200 in many small gaps (§5).

### 2.3 The coverage records, old and new

`doc/go/java-base-coverage.edn` was last written on 2026-10-11 (the branch `gotext`, before the freeze): the shipped build's
j2g output, 9,807 of 17,546 members (55.9%). JB0 writes it again on the same terms (the shipped build, the gate's build at n3's
key; the same JDK and the same API rules) and adds the program-level record beside it:

| record | j2g output | classes in Go | members provided | % |
|---|---|---:|---:|---:|
| `java-base-coverage.edn` of 2026-10-11 | shipped build (`gotext`) | 666 (+79 cut) | 9,807 | 55.9% |
| `java-base-coverage.edn` (JB0) | shipped build (n3, `0968371e5`) | 1,556 (+12 cut) | 16,724 | 95.3% |
| `java-base-coverage-program.edn` (JB0) | the whole-java.base program | 1,556 (+12 cut) | 16,744 | 95.4% |

The difference between the two JB0 records is what a user's program that names the API gets beyond what the shipped program
translates: the shipped build roots every public member of every class (J2G-SPEC §10.6) but not the protected instance
members, which stay `j2g: not translated` stubs until a subclass reaches them; the program roots them by name. The two records differ in exactly those 20 members (`FilterWriter(Writer)`, `ObjectStreamException(Throwable)`,
`SecurityManager.getClassContext`, `CustomAttribute(AttributeMapper)`, `ConstantCallSite(MethodType, MethodHandle)`,
`DatagramSocket(DatagramSocketImpl)`, `DatagramSocketImpl.getFileDescriptor`, `AbstractSelector.cancelledKeys`, `AuthProvider`'s two
and `Signer()` constructors, `CompletionException(String)`, `ForkJoinWorkerThread`'s two constructors, `onStart` and
`onTermination`, the three `java.util.spi` providers' constructors, `SSLServerSocket(int)`): stubs in the shipped build,
translated in the program, every one without an analysis failure. Nothing else differs: the same 80 classes not in Go, the same
168 absent, 10 partial and 20 outside-type members. So the
shipped record measures availability to Arbace's REPL (what reflection finds), the program record availability to programs
(what a Java program that names a member gets). The member classification is otherwise the same (doc/go/JAVA-BASE.md,
"Method").

The jump since October is the closure's growth: java.lang.classfile, java.security and javax.* whole, java.nio's channels,
charsets and the rest of java.nio.file, serialization, java.lang.reflect's generic types and annotations, the field updaters,
jrt's own `MethodHandles`/`MethodType`, java.lang.constant, most of java.lang.foreign (the work of JC4-JC6, JN, JCS and the Ghidra
demo, 2026-10-24 to 2026-12-06).

## 3. Natives

java.base's class files declare **696 native methods** (309 in the exported packages, 387 in internal ones; 79 of them are API
members themselves, public or protected). How the Go build provides each (`test/jrt/jb0/natives.py`; a method is matched by
class, name and arity against the forms and variants, its jrt function by its Go name, J2G-SPEC §4.4, §9.1):

| status | natives | meaning |
|---|---:|---|
| jrt-native | 48 + 1 | the forms keep the native and jrt defines its function `C_M..._native` (hand-written Go): `Double`'s and `Float`'s bit conversions, `NullPointerException.getExtendedNPEMessage`, `ProcessHandleImpl`'s, `ProcessEnvironment.environ`, `TimeZone`'s two, `CRC32`'s and `Adler32`'s, `sun.nio.fs.UnixNativeDispatcher`'s 22 and `LinuxNativeDispatcher`'s 2, `LinuxWatchService`'s 3, `ObjectStreamClass`'s 2, `MethodHandle.invokeExact`/`invoke` (reflection only), `CDS`'s 2; and one, `CDS.getRandomSeedForDumping`, whose method function jrt defines itself (`CDS_GetRandomSeedForDumping__J`, 0: not dumping; J2G-SPEC §9.1, "Members the program's support code provides") |
| java-body | 92 | jrt's own Java (`overlay/jdk/java.base`) or a variant gives the method a Java body: `sun.nio.ch.Net`'s 23, `java.io.UnixFileSystem`'s 15, `NativeSocketAddress`' 12, `InheritedChannel`'s 9, `IOUtil`'s 6 ... over jrt's `jdk.internal.jrt.Host*` natives |
| hand-written | 191 | the class is one of jrt's hand-written classes, so the native is part of jrt's Go: `Unsafe` 68, `Class` 27, `reflect.Array` 21, `Thread` 20, `System` 9, `VM` 8, `ClassLoader` 7, `Object` 6, `Reference` 6 ... (the API ones provided as the coverage record says: every public native of a hand-written class is provided but `System.mapLibraryName`, by design §5.7) |
| not-in-forms | 192 | the class has forms (jrt's own Java replaced it, or the conversion's variant) that lack the method: the native's work moved to a `jdk.internal.jrt.Host*` native (`HostChannels`, `HostFiles`, `HostNet`, `HostDatagram`, `HostStore`, `HostManagement`: 331 `_native` functions in `go/arbace/jrt`, most of them these bridges) or is unused (`ConstantPool`'s 18, `MethodHandleNatives`' 12) |
| variant-cut | 12 | a variant cuts it (`CRC32.updateByteBuffer0` over a direct buffer's address, `Inflater`'s and `Deflater`'s address forms, ...) |
| missing | 4 | native in the forms, no jrt function, and nothing reaches it, in the program either (not even a stub is emitted): `jdk.internal.misc.CDS`'s private `logLambdaFormInvoker(String)`, `dumpClassList`, `dumpDynamicArchive`, `needsClassInitBarrier0` (class-data sharing's dump side: unreachable by construction, since `isDumpingClassList` and the rest are false) |
| class-absent | 156 | its class is in no world: `VarHandle` 31 (JB4), `jdk.internal.foreign.abi.fallback.LibFallback` 28 (FFM's linker, by design), `sun.nio.ch.UnixFileDispatcherImpl` 19 (replaced by `HostChannels`), `VirtualThread` 8, `Perf` 7, `Continuation` 6, `MappedMemoryUtils` 5, `CgroupMetrics` 4, the stack walker's 4, `NativeLibraries` and the loaders' 8, `Signal` 3, `VectorSupport` 3, `Shutdown` 2, `Finalizer` 2 ... |
| **all** | **696** | |

By package:

| package | natives | jrt-native (+ method) | java-body | hand-written | not-in-forms | variant-cut | missing | class-absent |
|---|---:|---:|---:|---:|---:|---:|---:|---:|
| `sun.nio.ch` | 133 | 0 | 57 | 0 | 56 | 0 | 0 | 20 |
| `java.lang` | 115 | 11 | 1 | 83 | 2 | 3 | 0 | 15 |
| `jdk.internal.misc` | 90 | 3 | 1 | 76 | 1 | 1 | 4 | 4 |
| `sun.nio.fs` | 64 | 27 | 0 | 0 | 37 | 0 | 0 | 0 |
| `java.lang.invoke` | 53 | 2 | 0 | 0 | 18 | 0 | 0 | 33 |
| `java.io` | 48 | 2 | 19 | 0 | 25 | 2 | 0 | 0 |
| `jdk.internal.foreign.abi.fallback` | 28 | 0 | 0 | 0 | 0 | 0 | 0 | 28 |
| `java.util.zip` | 27 | 2 | 0 | 0 | 23 | 2 | 0 | 0 |
| `java.net` | 25 | 0 | 9 | 0 | 12 | 4 | 0 | 0 |
| `java.lang.reflect` | 24 | 0 | 0 | 24 | 0 | 0 | 0 | 0 |
| `jdk.internal.reflect` | 22 | 0 | 0 | 0 | 18 | 0 | 0 | 4 |
| `jdk.internal.vm` | 11 | 0 | 0 | 0 | 0 | 0 | 0 | 11 |
| `java.lang.ref` | 10 | 0 | 0 | 8 | 0 | 0 | 0 | 2 |
| `jdk.internal.loader` | 9 | 0 | 0 | 0 | 0 | 0 | 0 | 9 |
| `jdk.internal.foreign.abi` | 7 | 0 | 0 | 0 | 0 | 0 | 0 | 7 |
| `jdk.internal.perf` | 7 | 0 | 0 | 0 | 0 | 0 | 0 | 7 |
| `java.nio` | 5 | 0 | 0 | 0 | 0 | 0 | 0 | 5 |
| `jdk.internal.platform` | 4 | 0 | 0 | 0 | 0 | 0 | 0 | 4 |
| `jdk.internal.vm.vector` | 3 | 0 | 0 | 0 | 0 | 0 | 0 | 3 |
| `java.util` | 2 | 2 | 0 | 0 | 0 | 0 | 0 | 0 |
| `jdk.internal.util` | 2 | 0 | 0 | 0 | 0 | 0 | 0 | 2 |
| `sun.net`, `sun.net.spi` | 4 | 0 | 4 | 0 | 0 | 0 | 0 | 0 |
| `jdk.internal.io`, `jdk.internal.jimage`, `sun.net.dns` | 3 | 0 | 1 | 0 | 0 | 0 | 0 | 2 |
| **all** | **696** | **49** | **92** | **191** | **192** | **12** | **4** | **156** |

So the natives hold no API gap of their own: of the present classes (in a world), every native is implemented by one of the four
ways (jrt-native, java-body, hand-written, not-in-forms through a Host bridge) or cut or unreached (the variants' 12, `CDS`'s
4), and the 79 API natives are provided but `VarHandle`'s 31 (JB4) and `System.mapLibraryName` (by design). The absent classes'
natives come with their classes: `VarHandle`'s with JB4, the rest are internals no API gap needs (virtual threads and
continuations: jrt's threads are goroutines; perf counters, cgroup metrics, the vector API's support: not java.base's API;
`LibFallback` and the native libraries: by design).

## 4. Behaviour: the jtreg tests

The java.base area, as this survey counts it: jdk26u's `test/jdk/java/{io,lang,math,net,nio,security,text,time,util}` and
`test/jdk/javax/{crypto,net,security}` (JBS11). A scan of each `@test` block's tags (a test with several blocks counts once a
block, as jtreg does; java.time's and java.util.stream's TestNG directories, which declare their tests in `TEST.properties`,
count once a test class):

| category (the block's tags) | tests | what runs them |
|---|---:|---|
| plain `@run main` or none | 1,738 | the conformance check's `:run-plain` and `:run-compile` |
| `othervm` | 509 | the check's `:run-jitopts` when the only options are JIT, heap and logging ones; the rest need options or a second VM |
| `@library` (`/test/lib` and the test's own) | 806 | JC7's libraries |
| TestNG or JUnit (`@run testng`, `@run junit`, the TestNG directories) | 1,648 | JC7's frameworks |
| `shell`, `driver` | 98 | a second VM, or the shell |
| **all** | **4,799** | |

By area: java/lang 1,224, java/util 969, java/net 815, java/io 438, java/nio 402, java/security 215, javax/net 201, java/text
192, java/time 153, javax/crypto 73, javax/security 63, java/math 54.

What the check runs today (the records `test/java/check-interp.edn` and `check-compiled.edn` at n3, rows of the tests the JDK
passes in the corpus `:jdk-run`'s categories): **1,607 tests** of the area, **1,591 pass interpreted** (99.0%) and **1,594
compiled** (99.2%); every other one is in a class of `test/java/divergences.edn` (the gate's judgment). By area (interpreted):
java/lang 348 of 354, java/util 371 of 375, java/io 254 of 256, java/net 150 of 154, java/nio 151 of 151, java/security 101 of
101, java/text 50 of 50, java/math 38 of 38, javax/crypto 48 of 48, javax/net 47 of 47, javax/security 33 of 33; java/time none
(its tests are TestNG). The main session's count this morning (1,482 of 1,495 interpreted, 1,485 of 1,498 compiled, of 4,123)
took the java/ directories alone and jtreg's own count of test files; the javax packages add 128 rows, all passing.

So about a third of the area runs, and passes. The other two thirds wait for the frameworks and libraries (2,454 tests: JB6),
for the options a plain run cannot give (`othervm` with system properties, security managers, `-Djava.security.manager`,
`--add-opens`: a part of the 509) and for a second VM (`ProcessTools`, shell and driver tests): JB7.

## 5. The gaps, each with its cause and its fix

Grouped by cause. "Members" are the API members the gap holds (the shipped record's statuses; the program record's where
they differ, §2.2). Each fix names its milestone (§6).

### 5.1 Classes left out of the closure though plain Java (JB1)

Nothing stops these but the closure's list (`test/jrt/jrt_sources.ae`) or a cut registration: jdk26u's Java translates as it
stands, or needs one small variant.

| class | members | cause | fix |
|---|---:|---|---|
| `java.io.CharConversionException`, `java.io.Serial` | 2 | never named by the shipped world; G5 names `CharConversionException` 15 times | add to the closure |
| `java.lang.BootstrapMethodError`, `ClassCircularityError`, `EnumConstantNotPresentException`, `LayerInstantiationException`, `NoSuchFieldError`, `UnknownError`, `UnsupportedClassVersionError`, `Override`, `SuppressWarnings` | 20 | **cut**: names RT's default imports and the evaluator need (J2G-SPEC §4.1, amendment M3), so `j2g_cut.go` registers them with no members; never translated | add to the closure: a cut is only for a class outside the world, and these are plain Java (the errors' constructors, the annotations' elements) |
| `java.lang.IO` (Java 25's console I/O), `Enum$EnumDesc`, `System$LoggerFinder`, `java.lang.reflect.InaccessibleObjectException`, `MethodHandles$Lookup$ClassOption`, `ForkJoinPool$ForkJoinWorkerThreadFactory` | 18 | not in the closure; `LoggerFinder` and `ForkJoinWorkerThreadFactory` are member classes of hand-written classes (`System`, `ForkJoinPool`), so jrt must declare them (manifest) or the outer class's forms must hold them | closure, or the manifest for the hand-written outers' member classes |
| `java.lang.ClassValue` | 4 | cut (RT's default import); jrt's own code uses a `ConcurrentHashMap` in its place (JRT-NOTES.md, "ClassValue and soft references") | jdk26u's `ClassValue` translates (its `ClassValueMap` is plain Java over `WeakHashMap`, `Class.classValueMap` a field jrt's `Class` would hold); or jrt's own Java over a map keyed by the class: the closed world unloads no class, so no weak entries are needed (JBS5) |
| `java.lang.runtime.ObjectMethods`, `SwitchBootstraps` | 3 | bootstrap methods of `invokedynamic`, which javac's records and pattern switches call; repr/java writes the forms without them (the Java forms have records and switches as forms), so no world named them | translate on jrt's own `MethodHandles` (F15's, doc/classes/JAVA-DEFERRED-TRIAGE.md, "As built: F15 (java.lang.invoke)"), which already serve `LambdaMetafactory` and `StringConcatFactory`; a reflective call of `bootstrap` then works as on the JVM |
| `java.net.spi.URLStreamHandlerProvider`, `InetAddressResolverProvider` (+ `Configuration`), `java.util.spi.ResourceBundleProvider`, `ResourceBundleControlProvider`, `AbstractResourceBundleProvider` | 12 | service interfaces nothing in the world asked for; the providers are found by `ServiceLoader`, which jrt has (J2G-SPEC §4.1, "the service registry") | closure; `AbstractResourceBundleProvider` needs `Module`'s resource lookups (JB3) for its `getBundle`, else a partial member |
| `java.security.PEMEncoder`, `PEMDecoder` (Java 25, preview API), `SecureClassLoader` | 17 | not in the closure; `SecureClassLoader` extends the hand-written `ClassLoader` | PEM: closure (plain Java over the translated providers); `SecureClassLoader`: jrt's own Java over jrt's `ClassLoader`, `defineClass` by design (§5.7) |

### 5.2 The non-ISO calendars (JB2)

`java.time.chrono`'s Hijrah, Japanese, Minguo and Thai Buddhist chronologies, dates and eras: 12 classes, 210 members, and G5
names 7 of them. Cut on purpose when java.time joined (JRT-NOTES.md, "Time": `AbstractChronology`'s variant registers
`IsoChronology` alone). Causes: the Japanese calendar needs `sun.util.calendar.LocalGregorianCalendar` and its era properties
(`calendars.properties`), the Hijrah one its configuration file (`hijrah-config-Hijrah-umalqura_islamic-umalqura.properties`)
read as a resource, and `sun.util.calendar.Era` collides with `java.time.chrono.Era` in Go's one jrt package (JRT-NOTES.md:
the rename rule of J2G-SPEC §4.4 for a pair of simple names, already used elsewhere). Fix: add the twelve files and
`LocalGregorianCalendar`, `JapaneseImperialCalendar` (java.util's `Calendar.getInstance` with the Japanese locale), the two
resources; drop the variant's ISO-only registration; the chronology's `Chronology.of` and `getAvailableChronologies` become
the JDK's. Minguo and Thai Buddhist are plain arithmetic over ISO.

### 5.3 The module system's API (JB3)

`java.lang.module` (19 classes, 148 members, none in Go), `ModuleLayer` (cut) and `ModuleLayer$Controller`, `Module`'s 11
absent members (`getDescriptor`, `getLayer`, `isExported`, `isOpen`, `canRead`, `addOpens`, ...), `ServiceLoader.load(ModuleLayer,
Class)`, `Class.forName(Module, String)`, `ClassLoader`'s module-aware members. Cause: "no jars or modules in a static
executable" (doc/go/JAVA-BASE.md, "Cut, and why"); jrt's `Module` is hand-written with a name and little else. Fix: the boot
layer as data. j2g knows every class's module at build time (`jdk/edge.edn`, the platform's module descriptors, which javac on
Arbace already reads: `jdk/javac/platform.sha256`); it can write the boot layer's `ModuleDescriptor`s (java.base and the
modules the world holds, plus one unnamed module for the program's classes) as a resource, and jdk26u's `java.lang.module`
classes translate over it (`ModuleDescriptor` and its builder are plain Java; `ModuleFinder.ofSystem()` reads the resource
instead of the jimage; `Configuration.resolve` is plain Java over finders). `ModuleLayer.boot()` is then the JDK's view of that
layer, `Module.getDescriptor` its descriptor. Defining a new layer of classes (`defineModules*`, `Controller`) has no class to
define in a closed world: by design (§5.7), with `Configuration` and resolution kept (they are data).

### 5.4 VarHandle and the rest of java.lang.invoke (JB4)

`VarHandle` (cut; 46 members, 31 of them signature-polymorphic natives), `VarHandle$AccessMode` (35), `VarHandleDesc`,
`ConstantBootstraps`, `MethodHandleProxies`, `SwitchPoint`, and the 21 members of `MethodHandles` and `Lookup` whose types name
`VarHandle` (`findVarHandle`, `findStaticVarHandle`, `unreflectVarHandle`, `arrayElementVarHandle`, `byteArrayViewVarHandle`,
`byteBufferViewVarHandle`, the coordinate combinators, the invokers: 16, outside type) or that jrt's own `MethodHandles` does
not have yet (10: `countedLoop` twice, `iteratedLoop`, `doWhileLoop`, `whileLoop`, `loop`, `tableSwitch`, `dropArgumentsToMatch`,
`classData`, `classDataAt`), plus `MemoryLayout.varHandle`
and its two siblings. G5 names `VarHandle` 54 times (and `jdk.internal.invoke.MhUtil` 19, its helper). Cause: §8.5 of J2G-SPEC
compiles **constant** handles (a `static final VarHandle` made in a static initializer) straight to Go atomics, which is every
use in the JDK's own concurrent classes, so the class itself was never needed; a program that passes a handle around, makes one
outside an initializer or calls `findStaticVarHandle` gets an operation-level stub. Fix (JBS3): `VarHandle` as a jrt class over
the same Go atomics, made at run time from the reflection tables (`Field`'s offset-free accessors: jrt knows every field's Go
type and its volatile representation, §8.2), j2g translating a call of an access mode on a non-constant handle into a call of
the handle's typed method for the call site's descriptor (the polymorphic signature erased to the call's own types, as §8.5
already converts them), and `AccessMode`, `VarHandleDesc` and the factories plain Java or jrt's own. Fields a run-time handle can
name must be in their volatile representation: either every field reachable by `findVarHandle` (conservative: every non-final
instance field of a class a `Lookup` can see; too many) or the fields named by constant strings at the call sites plus those of
the program's metadata (as reflection's roots are: the closed world's rule, A6); the rest refuse with the JDK's
`IllegalAccessException`'s wording. The program's report also lists, among its 104 methods with missing parts, the static initializers of
`SelectionKey`, `AbstractSelectionKey`, `AbstractSelector` (`MhUtil.findVarHandle(MethodHandles.lookup(), "attachment",
Object.class)`, a form §8.5 compiles) and of `ChaCha20Cipher`, `GHASH`, `GaloisCounterMode` (byte-array views) as naming
`VarHandle` or `MhUtil`; whether these are the dropped constant stores' residue or a live stub is JB4's first check (the
selector and cipher tests pass today, so the access modes themselves are compiled). The loops and combinators are plain Java on jrt's `MethodHandles` once its
`MethodHandle` composes (F15 built `bindTo`, `asType`, the spreaders and collectors); `MethodHandleProxies` is `Proxy`
(hand-written in jrt) over a handle; `SwitchPoint` and `ConstantBootstraps` are plain Java on `MutableCallSite`.

### 5.5 Structured concurrency and FFM's data (JB5)

- `StructuredTaskScope` with `Configuration`, `Joiner`, `Subtask`, `Subtask$State`, `FailedException`, `TimeoutException` and
  `StructureViolationException`: 9 classes, 31 members, a preview API in Java 26. jdk26u's implementation stands on
  `jdk.internal.misc.ThreadFlock` and `ScopedValue`'s carrier bindings; jrt's threads are goroutines with Java's identity
  (J2G-SPEC §8.4), and `ScopedValue` is jrt's. Fix: translate it with `ThreadFlock` as jrt's own Java over jrt's thread
  registry (a flock is a set of threads and a wait for them).
- `java.lang.foreign.FunctionDescriptor` (9 members) and the `SymbolLookup` interface are data and translate; `Linker`,
  `Linker$Option` and the native lookups are by design (§5.7).

### 5.6 Members of the classes in Go (JB5)

The classes in Go lack 188 members in the program record (168 absent, 10 partial, 20 outside type, no stub; the shipped record
has the 20 stubs besides). The 20 outside type are §5.4's VarHandle members and `ServiceLoader.load(ModuleLayer, ...)`. The large ones:

| class | missing | cause | fix |
|---|---:|---|---|
| `ForkJoinPool` (hand-written) | 23 | jrt's own pool over goroutines (JRT-NOTES.md, "Concurrency", Decisions): no work queues to count or drain | the observers answer from jrt's counters (`getPoolSize`, `getActiveThreadCount`, `getQueuedTaskCount` ...), `drainTasksTo` and the factories kept; or JBS6 (b), jdk26u's `ForkJoinPool` translated now that VarHandle and `Unsafe` are jrt's |
| `ForkJoinTask` (hand-written) | 17 | the same | as `ForkJoinPool` |
| `ForkJoinWorkerThread` (translated) | 7 (4 stubs, 3 partial) | its constructor is protected (a stub until a subclass reaches it), its body calls the pool's `WorkQueue` | follows `ForkJoinPool` |
| `ClassLoader` (hand-written) | 13 | class loading reworked: no bytecode (D2) | `findResource(s)`, `getSystemResource*`, `resources`, `getClassLoadingLock`, `findLibrary` are data and translate; `defineClass` and `setSigners` by design (§5.7) |
| `Module` | 11 | §5.3 | JB3 |
| `ReentrantReadWriteLock` 10, `ReentrantLock` 6, `Semaphore` 1, `Condition` 1 (hand-written) | 18 | jrt's locks over Go's sync primitives keep no queue of waiting threads | a waiter list beside each lock (the monitoring members are diagnostics), or JBS6 (b): jdk26u's AQS-based locks, which translate (AQS is already translated, JRT-NOTES.md "Concurrency") |
| `MethodHandles` 21, `Lookup` 5 | 26 | §5.4 | JB4 |
| reflection's annotations: `AccessibleObject` 7, `Executable` 7, `RecordComponent` 1, `Annotation` 3, `Member` 3, `InvocationHandler.invokeDefault`, `Proxy` 2 | 24 | hand-written reflection over j2g's member tables, the annotations kept per class (R16's rule, since 2026-10 widened) | the default methods of `AnnotatedElement` (already translated) answer most; `Executable.getParameterAnnotations`, `getTypeParameters`, `toGenericString` from the generic signatures j2g keeps; `Member.accessFlags` from the modifiers |
| `Date` (hand-written) | 7 | the deprecated setters and `toLocaleString` were left out | jdk26u's `Date` translates now that `Calendar`, `TimeZone` and `sun.util.calendar` are in the world: retire the hand-written one |
| `ResourceBundle` 7, `ResourceBundle$Control` 2 (jrt's own Java) | 9 | `getBundle` by module, `clearCache(ClassLoader)` | after JB3: the module overloads over the boot layer |
| `Class` (hand-written) | 5 | `forName(Module, String)`, nests, permitted subclasses, signers | nests and permitted subclasses from the forms (javac's attributes are in them); `forName(Module, ...)` after JB3; `getSigners` null |
| `String` | 4 | Java 26's new members (`compareToFoldCase`, `equalsFoldCase`, `splitWithDelimiters`, `UNICODE_CASEFOLD_ORDER`) not yet hand-written | write them (folding tables exist in `Character`) |
| `Thread` 3, `Thread$Builder` 4, `$OfVirtual` 2, `ThreadGroup.list`, `System` 3, `Runtime` 2, `Object.finalize`, `Enum` 2, `Record.toString`, `Reference.clone`, `Package` 2 | 23 | hand-written classes whose newer or deprecated members were not written | write them; `System.load*`, `Runtime.load` by design (§5.7) |
| `URLClassLoader` 3 (jrt's own Java) | 3 | `findClass`, `definePackage`, `getPermissions` | `definePackage` and `getPermissions` translate; `findClass` of a class the world lacks throws `ClassNotFoundException` (§5.7) |
| the 20 stubs | 20 | protected constructors and methods nothing in the shipped world reaches | none: the program record translates them (§2.3) |
| the 10 partial | 10 | an operation names something outside the world (j2g's `:unavailable`): `RandomAccessFile`'s `read`, `readLine`, `write(int)` (JFR's `jdk.internal.event.FileReadEvent`/`FileWriteEvent`), `List.ofLazy`/`Map.ofLazy` (`LazyCollections`, Java 26's), `CharBuffer.chars` (`CharBufferSpliterator`), `DynamicConstantDesc.resolveConstantDesc` (the cut `BootstrapMethodError`), `ForkJoinWorkerThread`'s `run`, `getPoolIndex`, `getQueuedTaskCount` (`ForkJoinPool$WorkQueue`) | JFR's events as no-op classes (§5.7, JBS2); `LazyCollections`, `CharBufferSpliterator` and the errors into the closure (JB1); the pool's three with JBS6 |

Natives (§3) add no API gap of their own beyond `VarHandle`'s: every public native of a class in Go is provided.

### 5.7 By design

What a closed world without bytecode cannot mean, each kept as a name with the JDK's own failure (`UnsupportedOperationException`,
or the exception the JDK documents for the case: `ClassNotFoundException`, `UnsatisfiedLinkError`, `IllegalCallerException`), and
recorded as a class of its own (JBS2):

| class of by-design gaps | API | members (est.) |
|---|---|---:|
| defining classes from bytes | `ClassLoader.defineClass` (5), `SecureClassLoader.defineClass` (2), `Lookup.defineClass`, `defineHiddenClass*` (2), `MethodHandles.Lookup$ClassOption` used only by them, `Instrumentation`-adjacent nothing (java.instrument is not java.base) | 10 |
| native libraries | `System.load`, `loadLibrary`, `mapLibraryName`, `Runtime.load`, `loadLibrary`, `ClassLoader.findLibrary` | 6 |
| FFM's native linker | `Linker` (`nativeLinker`, `downcallHandle`, `upcallStub`), `Linker$Option`, `SymbolLookup.libraryLookup` and `loaderLookup` (`FunctionDescriptor` is data and translates; `SymbolLookup` the interface too) | ~12 |
| defining new module layers | `ModuleLayer.defineModules*`, `defineModulesWith*`, `ModuleLayer$Controller`'s `addReads`/`addExports`/`addOpens`/`enableNativeAccess` over a new layer (the boot layer's view stays, §5.3) | ~12 |
| finalization | `Object.finalize`, `Enum.finalize`, `Runtime.runFinalization` (deprecated for removal; the Go build never finalizes, V8) | 3 |
| JFR events | `jdk.internal.event.*` (not API, but G5 names `FileReadEvent`, `FileWriteEvent`): no-ops, their `isEnabled` false | 0 API |

About 45 members. Everything else above is to be provided.

## 6. The plan: JB1-JB8

The main session's draft, refined by the measure. Days are agent-assisted working days at this year's pace (the JC and JN
milestones' calibration); each milestone ends with the coverage records regenerated and its exit criteria checked by the
program of §1.3 (it is cheap: one j2g run of the jrt world, under 20 minutes beside a gate) and by the oracle and Java's
conformance check on the areas it touches.

| milestone | content | exit criteria | estimate |
|---|---|---|---:|
| **JB1** closed-world trivia | §5.1: the 9 cut errors and annotations, `CharConversionException`, `Serial`, `IO`, `Enum$EnumDesc`, `InaccessibleObjectException`, `LoggerFinder`, `ForkJoinWorkerThreadFactory`, `ClassOption`; `ClassValue`; `ObjectMethods`, `SwitchBootstraps`; the five SPI interfaces; PEM; `SecureClassLoader`; the closure's Java-26 helpers the partial members name (`LazyCollections`, `CharBufferSpliterator`); `String`'s four new members | the program record: every class of §5.1 in Go, their members provided or classed by design; the 20 stubs and 10 partial members gone or classed; the oracle's and Java's essential checks unchanged | 1.5-2 |
| **JB2** the calendars | §5.2: the four chronologies with `LocalGregorianCalendar`, `JapaneseImperialCalendar`, their resources, the `Era` rename | `java.time.chrono` 70/70 classes, 210 more members; java/time's and java/util/Calendar's jtreg tests that name a non-ISO calendar pass or are classed (today they fail at `Chronology.of`) | 1-2 |
| **JB3** the module system's API | §5.3: the boot layer as data written by j2g, jdk26u's `java.lang.module` translated over it, `ModuleLayer.boot()`, `Module`'s 11 members, the module overloads of `ServiceLoader`, `ResourceBundle`, `Class.forName`, `ClassLoader` | `java.lang.module` 19/19 classes, `Module` and `ModuleLayer` complete but the by-design layer definition; `java/lang/module` and `java/lang/ModuleLayer` jtreg plain runs pass or are classed; Arbace's own `bean` (`Class.getModule`, `Module.isExported`) answers as on the JVM | 3-5 |
| **JB4** VarHandle and the rest of j.l.invoke | §5.4: `VarHandle` as a jrt class over Go atomics with j2g translating access modes on any handle; `AccessMode`, `VarHandleDesc`; the 26 `MethodHandles`/`Lookup` members; `ConstantBootstraps`, `MethodHandleProxies`, `SwitchPoint`; `MemoryLayout.varHandle` | `java.lang.invoke` 25/25 classes; every member provided or by design (hidden classes); `java/lang/invoke/VarHandles`' 39 tests (TestNG and JUnit: they wait for JB6's frameworks, so JB4's own exit is a set of plain-run probes of every access mode, written beside the oracle's cases) pass or are classed; G5's 54 references to `VarHandle` translate (no `J2g_Missing` naming it) | 4-6 |
| **JB5** members and natives | §5.5 and §5.6: structured concurrency, `FunctionDescriptor`, `SymbolLookup`; the hand-written classes' missing members (the pool and its tasks, the locks' monitoring, reflection's annotation members, `Date` retired for jdk26u's, `ResourceBundle`'s module overloads, `Class`'s nests); the by-design classes recorded (JBS2) | **API complete**: the program record shows every API member provided or in a recorded by-design class; 0 unclassed | 4-7 |
| **JB6** the test frameworks | JC7 as surveyed (doc/classes/JAVA-CONFORMANCE-SURVEY.md §8): `/test/lib`'s plain parts and TestNG or JUnit 5 as Java forms in the test world, their runners as `main`s; java.base's area first | the framework and run-lib categories of §4 in the corpora (`test/java/corpora.edn`), their JDK records made, every test pass or classed | 3-5 |
| **JB7** the remaining tests | the java.base-area tests not yet in the check: about 2,400 (framework 1,650, library 800, othervm 510 with options beyond JIT and heap, shell and driver about 100; §4), each passing or classed; the fixes the failures find | **behaviourally complete**: every java.base-area jtreg test the JDK passes passes on Arbace (interpreted and compiled) or is in a class of `test/java/divergences.edn` | 10-20 |
| **JB8** gate and records | the program of §1.3 as a weekly gate step (its record compared, a member lost is a failure, with a negative control); the coverage records, doc/go/JAVA-BASE.md rewritten from them; the essential subsets of JB6-JB7's corpora | the step passes at the tag; the records name the tag | 1 |

Total: JB1-JB5 (API complete) **13.5-22 days**, JB6-JB8 **14-26 days**. The main session's draft had JB1 1-2 and JB5 5-10:
JB1 grows by the Java-26 helpers and `String`'s members that the program found partial or absent; JB5 shrinks because the
measure shows the members of the classes in Go are 98.9% provided already (the 168 absent are concentrated in five hand-written
classes) and every API native of a class in Go is provided.

**Order and parallelism.** JB1 and JB2 are independent of the rest and of each other. JB3 before JB5's module overloads. JB4
alone touches j2g's translation of calls (the access modes) and jrt's field representations: it should land by itself. JB6 can
start beside JB3 (the test world, not jrt). JB7 needs JB1-JB6.

**The key windows** (JBS10). Every milestone but JB6 and JB8 changes the runtime: `jdk/forms`, `overlay/jdk`, `go/arbace/jrt`
(`arbace_runtime_key`), so `gate_key` moves, every heavy step reruns, and stage 0 evaluates nothing of it (the runtime is the
seed's until a re-seed). JB4 also changes j2g (`arbace/j2g/`), which moves `gate_key` and the javac keys. Batch them: JB1 and JB2
in one runtime merge (a day apart at most); JB3 and JB5's hand-written members in a second; JB4 alone in a third, with its j2g
change; then one re-seed window after JB5, so that stage 0 and the seed carry the complete API (the program build and the tools'
host then agree). Each merge goes to next with the gate's full tier, as the runtime merges of JC6b and JN did.

## 7. Proposals (JBS1-JBS12)

Each with options and a recommendation; the decisions are the user's.

- **JBS1 The scope of "API complete".** (a) The 58 exported packages' public API alone (1,636 classes, 17,546 members), with
  `jdk.internal.*` and `sun.*` provided only as far as they serve it; (b) also the qualified exports (`jdk.internal.*` exported
  to other JDK modules), so that the JDK's other modules translate unpatched; (c) (a) plus what Arbace's users' programs name
  (G5's 18 internal classes: `MhUtil`, `jdk.internal.event.*`, `Reflection`, `Architecture`, `ForkJoinPool$WorkQueue` ...).
  *Recommendation: (a)*, as the main session proposed: (b) is a moving target of thousands of internal members; (c)'s classes
  come with (a) where they serve it (`MhUtil` with JB4, `WorkQueue` with the pool) and are the programs' own business otherwise.
  Preview APIs (PEM, `StructuredTaskScope`) are in (a): they are public classes of the exported packages.
- **JBS2 The by-design classes.** (a) The six of §5.7 (defining classes from bytes, native libraries, FFM's native linker,
  defining new module layers, finalization, JFR events as no-ops), about 45 members, each recorded in a new
  `test/jrt/java-base-by-design.edn` (class, members, reason, the exception thrown) that the coverage record reads, a by-design
  member counted apart from absent; (b) also `java.lang.invoke`'s run-time method handles beyond what jrt's `MethodHandles`
  composes; (c) none: emulate even `defineClass` (an interpreter of class files: Arbace has `arbace.classes.interp` for Java forms,
  and repr/java reads class files natively). *Recommendation: (a)*, as the main session proposed; (c) is a separate line (a
  class-file interpreter is the JVM .class crop's reverse, parked: doc/AGENDA.md, "Future crops") and can lift a by-design class
  later without changing the plan.
- **JBS3 VarHandle.** (a) jrt's Go atomics, with j2g translating access modes directly: constant handles as today (§8.5), any
  other handle a jrt object whose typed methods the call site calls, fields made volatile when a constant string or the program's
  metadata names them; (b) port the JDK's generated VarHandle classes (`VarHandleInts`, `VarHandleReferences`... over `Unsafe`,
  with `invokedynamic`-style linkage through `MethodHandle`s); (c) (a), and every non-final field of a class a run-time `Lookup`
  can name in the volatile representation. *Recommendation: (a)*, as the main session proposed: (b) brings the JDK's whole
  linkage of polymorphic signatures (LambdaForms), which the evaluator replaced on purpose (D2); (c) slows every field of the
  world for a rare use.
- **JBS4 How the program is measured.** (a) `bin/j2g --program` on the jrt world alone (this survey's way: no compiled namespaces,
  about a fifth of a gate build's memory, the same jrt); (b) `bin/arbace-go --build-program` with the base's compiled namespaces
  (a user's program exactly, a gate build's memory and time); (c) (a) plus its Go build. *Recommendation: (c) for JB8's step*,
  weekly: the record needs only j2g's output, the Go build proves the API compiles, and (b) adds nothing of java.base.
- **JBS5 `ClassValue`.** (a) jdk26u's `ClassValue` translated, `Class` holding its `classValueMap`; (b) jrt's own Java over a
  concurrent map keyed by the class (the closed world unloads no class: no weak entries); (c) leave it cut. *Recommendation: (a)*
  if `Class`'s field costs nothing in jrt's hand-written `Class` (it is a pointer); else (b).
- **JBS6 The hand-written concurrent classes.** jrt's `ForkJoinPool`, `ForkJoinTask`, `ReentrantLock`, `ReentrantReadWriteLock`,
  `Semaphore`, `CountDownLatch`, `Condition` are Go-native shims (JRT-NOTES.md, "Concurrency", Decisions) missing 58 monitoring
  members. (a) Keep the shims and add the members over counters and waiter lists; (b) translate jdk26u's (AQS is already
  translated, the pool needs `Unsafe` and VarHandle, which JB4 gives); (c) (a) now, (b) as a measured follow-up. *Recommendation:
  (c)*: the shims are the tested path (Clojure's suite, the futures and agents of the runtime); (b) is exact Java semantics and
  should be measured against them (the oracle, the suite, Java's concurrency tests) before it replaces them.
- **JBS7 The cut names.** The 12 cut classes exist for the evaluator's default imports. (a) Translate those that are plain Java
  (the 7 errors, 2 annotations) and keep `ClassValue`, `ModuleLayer` and `VarHandle` for their milestones; (b) keep every cut until
  its milestone. *Recommendation: (a)*, in JB1.
- **JBS8 The calendars' data.** (a) jdk26u's `calendars.properties` and the Hijrah configuration as resources of jrt (as
  `tzdb.dat` is); (b) the Japanese eras and the Hijrah table compiled into jrt's own Java as constants. *Recommendation: (a)*: the
  JDK reads them so, and `jdk.calendar.japanese.supplemental.era` keeps working.
- **JBS9 The boot layer.** (a) j2g writes the boot layer's module descriptors (java.base and the modules the world holds, the
  program's unnamed module) as a resource, jdk26u's `java.lang.module` reads it (`ModuleFinder.ofSystem`); (b) jrt hand-writes a
  minimal `ModuleDescriptor` per module from `jdk/edge.edn`; (c) every class in the unnamed module, `ModuleLayer.boot()` empty.
  *Recommendation: (a)*: the descriptors are the platform's (already pinned), so `Module.getDescriptor()` is the JDK's byte for
  byte; (c) breaks every program that asks its module's name.
- **JBS10 The key windows.** (a) Three runtime merges (JB1+JB2, JB3+JB5, JB4) and one re-seed after JB5; (b) one merge per
  milestone; (c) one merge at JB5's end. *Recommendation: (a)*: each merge moves `gate_key` and reruns the heavy steps; (c) leaves
  months of work unmerged and conflicts with the Ghidra demo's jrt changes.
- **JBS11 The behavioural target's denominator.** (a) The java.base-area tests as this survey counts them (`test/jdk/java/{io,
  lang,math,net,nio,security,text,time,util}` and `javax/{crypto,net,security}`, about 4,800 tests), every one the JDK passes;
  (b) also `test/jdk/jdk/internal`, `sun/nio`, `sun/net`, `sun/security`, `sun/util` (about 1,300 more, many testing internals);
  (c) (a) less the tests that need a second JVM (`ProcessTools`-launched `java`), classed as such. *Recommendation: (a), with
  (c)'s class recorded rather than taken out*: a test that launches `java` can run Arbace's own launcher where one exists, and
  the rest is a class of its own in `test/java/divergences.edn`.
- **JBS12 The coverage record's place.** (a) Regenerate `doc/go/java-base-coverage.edn` (the shipped build) and keep the program
  record beside it, both at each JB milestone; (b) the program record alone. *Recommendation: (a)*: the shipped record is what
  the REPL's reflection finds, the program's what a program gets; their difference (the protected members) is itself informative.

## 8. Sources

- jdk26u (`https://github.com/openjdk/jdk26u`, the platform's pin `baf63fbe42b8`, `/root/jdk26u`):
  `src/java.base/share/classes/module-info.java` (the exports), the build tree's exploded `java.base` (the class files),
  `test/jdk/` (the tests).
- Arbace at `0968371e5` (`mac/n3-1206`): `jdk/forms`, `jdk/sources.txt`, `overlay/jdk/{java.base,variants}`,
  `go/arbace/jrt/` and its `manifest.edn`, `test/jrt/jrt_sources.ae`, `test/jrt/jrt_coverage.ae`, `test/java/check-*.edn`,
  doc/go/JAVA-BASE.md, doc/go/JRT-NOTES.md, doc/go/J2G-SPEC.md (§4.1, §8.5, §9.1, §10.6, §12),
  doc/classes/JAVA-CONFORMANCE-SURVEY.md (JC7).
- The Ghidra demo's G5 build report (`.tmp/night/g5-1206/report-build2.edn`, 2026-12-06): its `:missing` java.base classes.

## As built: JB5 (2026-12-07, VM, queue 621)

JB5's members of the classes already in Go (§5.6; §5.5's structured concurrency and FFM's data are not in it: StructuredTaskScope
waits for JB1's proposal, `FunctionDescriptor` and `SymbolLookup` are classes not in Go). The list: the program record's 178
absent and partial members of classes in Go (`doc/go/java-base-coverage-program.edn` at JB0, `:in-go` classes, statuses
`:absent` and `:partial`); the 20 outside type are JB4's (`VarHandle`) and JB3's (`ServiceLoader.load(ModuleLayer, ...)`).

**Where each member went.** Three places, by what the member names:

- *jrt's Go*, when the member names only jrt's types: the port of jdk26u's method, its doc string naming the source. The
  locks keep the threads blocked on them and on their conditions (`queued`, `waiters`: jrt's locks over Go's sync primitives
  kept none, the cause §5.6 gives), from which `getOwner`, `getQueueLength`, `hasQueuedThread(s)`, `hasWaiters`,
  `getWaitQueueLength` answer as AQS's do (the same exceptions in the same order: `NullPointerException`, "not owner",
  "Not owner", `IllegalMonitorStateException`); `ReentrantReadWriteLock`'s conditions are its write lock's
  (`newCondition`, `await*`, `awaitUntil`, `signal*`), `isFair` the constructor's flag (the policy stays non-fair: a
  divergence only `isFair` would show, and it answers as the JDK does). The pool and its tasks (JBS6 (c)): the counters jrt's
  pool has (`getPoolSize`, `getActiveThreadCount`, `getRunningThreadCount`; `getQueuedTaskCount`,
  `getQueuedSubmissionCount`, `hasQueuedSubmissions`, `pollSubmission`, `drainTasksTo` 0, null or false: a task goes to a
  worker at once, none waits in a queue), `awaitQuiescence`, `setParallelism`, `isTerminating`, `lazySubmit`,
  `externalSubmit`, `quietlyJoin(long, TimeUnit)`, `reinitialize`, `adaptInterruptible` (jdk26u's `InterruptibleTask`),
  the static polls (null outside a pool's worker, as jdk26u's). Reflection: `AccessibleObject()` and its annotation members
  (jdk26u's `AssertionError("All subclasses should override this method")`, reached only by a program's own subclass:
  `Method`, `Constructor` and `Field` have theirs), `AccessibleObject_I` an `AnnotatedElement` so that a call through an
  `AccessibleObject` reaches theirs; `Executable`'s abstract members in `Executable_I`; `Member.PUBLIC`, `DECLARED`;
  `Class.isNestmateOf`, `getNestMembers` (the host first, then the registry's classes of the nest by name: jdk26u gives
  the `NestMembers` attribute's order, which the forms do not keep), `getSigners` (a copy); `ClassLoader`'s constructor
  with a name, `findClass(String, String)`, `findLibrary` (null, the JDK's default), `getClassLoadingLock` (the loader, or
  one object per name for a parallel capable one), `setSigners`; `Package.isCompatibleWith`; `System.load`,
  `Runtime.load` (no library loads: jdk26u's `load0` errors), `System.mapLibraryName` (Linux's `libL.so`, jdk26u's
  "name too long" past 240), `Runtime.runFinalization`, `Enum.finalize` (no-ops, as the JDK's with finalization disabled);
  `Thread.checkAccess`, the builders' setters on both builders, `ThreadGroup.list` (to `StdoutPrint`, which j2g's support
  routes through `System.out`); `Date`'s deprecated setters (the date's fields in the default zone, one replaced,
  normalized as `Date(y, m, d, h, mi, s)`); `String`'s fold-case comparison (`FoldCaseCompare`: jdk26u's
  `StringLatin1.compareToFC`, `compareToFC_UTF16`, `StringUTF16.compareToFC`, over `CaseFolding.fold`, ß's "ss" kept).
- *j2g's support functions*, when the member names a translated class (jrt cannot name one): `m/jb5-support-calls` in
  `arbace/j2g/model.ae` (owner, member, function, the classes it needs, its roots) and `jb5-support-forms` in `out.ae`;
  written when the owner is hand-written and its needs are translated, a call of the member becomes `J2g_F(receiver,
  args)`, its roots reached only when the program makes the call, the owner's REPL table gets the member's entry. The
  members: the locks' and `Semaphore`'s `getQueuedThreads`, `getQueuedReaderThreads`, `getQueuedWriterThreads`,
  `getWaitingThreads` (an `ArrayList`, as AQS's); `Thread.join(Duration)`, `sleep(Duration)`
  (`TimeUnit.NANOSECONDS.convert`'s saturation, then jrt's `JoinNanos`, `SleepNanos`); `String.compareToFoldCase`,
  `equalsFoldCase`, `splitWithDelimiters` (`Pattern.splitWithDelimiters`); `Date.toLocaleString`
  (`DateFormat.getDateTimeInstance().format`); `Member.accessFlags`; `Enum.describeConstable`; `Package.isSealed(URL)`;
  `ForkJoinTask.invokeAll(Collection)`; `ForkJoinPool.drainTasksTo`; `ClassLoader.defineClass(String, ByteBuffer,
  ProtectionDomain)`, `findResource(String, String)`, `findResources`; REPL entries for `ClassLoader`'s resource
  helpers. A member a subclass may override (`Date.toLocaleString`, `Member.accessFlags`, `ClassLoader.findResource*`)
  calls the receiver's own override first.
- *the manifest's rules* (`test/jrt/manifest.ae`), for members Go already had that the manifest did not count: an
  interface's methods include its embedded interfaces' (`Annotation`'s `equals`, `hashCode`, `toString`, `Object_I`'s), and
  an abstract class's member its class interface declares is provided (`Record.toString`, `Executable`'s, `ForkJoinTask`'s
  abstract `exec`, `getRawResult`, `setRawResult`); `Object.finalize` counted (j2g's `J2g_Finalize` since JMS1 (a); the
  coverage's list had left it out since V8).

**By design** (JBS2 (a), `test/jrt/java-base-by-design.edn`, the coverage's status `:by-design`, counted apart whatever Go has
for the member): the native libraries (`System.load`, `loadLibrary`, `Runtime.load`, `loadLibrary`: named, jdk26u's
`UnsatisfiedLinkError`) and `Proxy`'s protected constructor and field `h` (a proxy class is made over j2g's Dyn, with no
Proxy struct to extend: not named). §5.7's other classes: defining classes from bytes is no gap since JD3 (the defineClass
family defines interpreted classes); finalization none since JMS1 (a); FFM's linker and new module layers are members of
classes not in Go (JB1, JB3 add them); Lookup's hidden classes JB4's.

**Measured** (the program record, `bin/j2g --program` over the jrt world as JB0 ran it, then `bin/jrt-coverage --api`):
of the 178, 116 provided, 4 by design, 58 left (48 absent, 10 partial);
java.base 16,744 to 16,858 of 17,546 members provided (96.1%), the 1,556 classes in Go 16,858 of 16,932 (99.6%), 6 by design
(`System.loadLibrary` and `Runtime.loadLibrary`, provided before, now by design: named, they fail as the JDK does for a
library found nowhere); the cross-check's mismatches 0. By package, the 116: `java.util.concurrent` 33 (`ForkJoinPool` 15,
`ForkJoinTask` 17, `Semaphore` 1), `java.util.concurrent.locks` 19 (`ReentrantLock` 6, `ReentrantReadWriteLock` 10 and its
locks' constructors 2, `Condition` 1), `java.lang` 36 (`ClassLoader` 13, `Thread` 3 and its builders 6, `Class` 3, `String` 3,
`Package` 2, `ThreadGroup`, `System`, `Runtime`, `Object`, `Enum`, `Record` 1 each), `java.lang.reflect` 17
(`AccessibleObject` 7, `Executable` 7, `Member` 3), `java.util` 7 (`Date`), `java.lang.annotation` 3 (`Annotation`),
`java.lang.ref` 1 (`Reference.clone`). Of the brief's two first groups: the concurrency classes' 58 (§5.6: the pool 23, its tasks 17,
the locks 18), 50 provided and the pool's 8 left (below), and the `ReadLock` and `WriteLock` constructors besides; reflection's annotations' 24, 20 provided, `Proxy`'s 2 by design,
`RecordComponent.getAnnotatedType` and `InvocationHandler.invokeDefault` left.

**Left open** (58: 36 other milestones', 22 JB5's own, each with a proposal):

| members | left to | why, and the proposal |
|---|---|---|
| `Module` 11, `Class.forName(Module, String)`, `ResourceBundle.getBundle(String, Module)`, `getBundle(String, Locale, Module)` | JB3 | the module system's API (§5.3) |
| `MethodHandles`' 8 combinators, `classData`, `classDataAt` | JB4 | queue 620 |
| the 10 partial (`RandomAccessFile` 3, `List.ofLazy`, `Map.ofLazy`, `CharBuffer.chars`, `DynamicConstantDesc.resolveConstantDesc`, `ForkJoinWorkerThread` 3) | JB1, JBS6 | JFR's events and the closure's Java-26 helpers (§5.6); the worker thread with the pool's follow-up |
| `Enum.describeConstable` | JB1 | its support function is written once `Enum$EnumDesc` is in the closure (JB1's list): nothing more to do here |
| `System.getLogger(String, ResourceBundle)` | JB1 | `LoggerFinder` (JB1's list) |
| `ForkJoinPool`'s factory family (2 constructors, `defaultForkJoinWorkerThreadFactory`, `getFactory`) | JB1, JBS55 | `ForkJoinWorkerThreadFactory` is not in the world |
| `ForkJoinPool.newTaskFor` 2, `submitWithTimeout`, `invokeAllUninterruptibly` | JBS55 | built in the second round (below); over translated types (`RunnableFuture`, `Consumer`, `List`): support functions over jrt's `InterruptibleTask`, which jrt has (its `NewTaskFor_*` and `SubmitWithTimeout`) |
| `Class.getPermittedSubclasses` | JBS54 | built in the second round (below); the forms' `permits` were not in `ClassInfo` |
| `InvocationHandler.invokeDefault` | JBS52 | a non-virtual call of a default method: JB4's `findSpecial` needs the same |
| `RecordComponent.getAnnotatedType` | JBS58 | `TypeAnnotationSupport` has no entry for a record component |
| `String.UNICODE_CASEFOLD_ORDER` | JBS51 | built in the second round (below): a `Comparator` (translated), jrt's overlay Java |
| `URLClassLoader`'s `definePackage`, `findClass`, `getPermissions`; `ResourceBundle`'s `clearCache` 2, `getBundle` with a `Control` 3, `Control`'s `needsReload`, `newBundle` | JBS57 | jrt's own Java (overlay): `bin/jrt-convert update` on the host |


**Proof.** On the VM (arm64): jrt's Go tests (jrt printed alone, TamaGo's go1.27.1) 169 of 182 pass and one skips, the others the 11 that read the frozen JVM's testdata and `TestRuntimeErrorMessages`, failing at the base too; the 11 `TestJB5*` pass; `bin/j2g-unit` 408 pass, its 2 failures and 2 skips the families that need the platform's class files; the arm64 build (`bin/arbace-go --build`, `ARBACE_AOT=0`) builds, 20 of JB5's 21 support functions written by j2g over the whole program and compiled (not `Enum.describeConstable`'s); `bin/java-check --essential` on it 428 of 428 pass, no regression. On the host, at the merge: the five programs' JDK runs (`bin/java-check --record-ref --only`) and their levels, the shipped build's record (`doc/go/java-base-coverage.edn`, from an amd64 gate build), and the manifest generated by `bin/jrt manifest` on the frozen JVM, which should equal the committed one.

**Proposals (JBS50-JBS58)**, each with its recommendation; the report (reports/621) carries them as DECISION blocks:

- **JBS50 What `:by-design` counts.** (a) A member the file lists is `:by-design` whatever Go has for it (a name that fails
  as the JDK documents, or none), its status in Go kept beside in `members.edn` (as built: `System.loadLibrary` and
  `Runtime.loadLibrary` leave "provided"); (b) only members not provided (a named one stays `:hand-written`). *Recommended:
  (a)*: "provided" then means the member works.
- **JBS51 `String.UNICODE_CASEFOLD_ORDER`.** (a) jrt's own Java, `jdk.internal.jrt.FoldCaseComparator` in `overlay/jdk`
  beside `CaseInsensitiveComparator` (its `compare` `a.compareToFoldCase(b)`, JB5's support function), converted by
  `bin/jrt-convert update` on the host, the field set by j2g's support as `CASE_INSENSITIVE_ORDER` is; (b) jdk26u's
  `String$FoldCaseComparator`, a variant of `String` translated (`String` is hand-written: no). *Recommended: (a)*, on the
  host (the VM has no javac on Arbace to convert with).
- **JBS52 `InvocationHandler.invokeDefault`.** (a) a non-virtual invoker in `MethodInfo` (`Special`: the declaring
  interface's default body, not the receiver's override), written by j2g for default methods, shared with JB4's
  `Lookup.findSpecial`/`unreflectSpecial`; (b) by design (`UnsupportedOperationException`). *Recommended: (a) with JB4.*
- **JBS53 `Proxy`'s constructor and `h`.** (a) by design, as recorded; (b) a jrt struct `Proxy` (`Object` and `h`) that a
  program's own subclass embeds and Dyn's proxy classes set. *Recommended: (a)* until a program needs (b).
- **JBS54 `Class.getPermittedSubclasses` and `isSealed`.** (a) j2g writes the analysis's `permits` (the forms have them)
  into `ClassInfo` (`Permits`), `getPermittedSubclasses` the classes of the world among them; (b) by design. *Recommended:
  (a)*, a change of j2g's `ClassInfo` writer, in the JB3+JB5 window.
- **JBS55 The pool's 8.** (a) now: `newTaskFor` 2, `submitWithTimeout`, `invokeAllUninterruptibly` as support functions over
  jrt's `InterruptibleTask` (jrt has `NewTaskFor_*`, `SubmitWithTimeout`); the factory family (2 constructors,
  `defaultForkJoinWorkerThreadFactory`, `getFactory`) once JB1 brings `ForkJoinWorkerThreadFactory`; (b) all with JBS6's
  measured follow-up (jdk26u's pool translated). *Recommended: (a)*, (b) still measured as JBS6 (c) says.
- **JBS56 `bin/jrt manifest --api`.** (a) the manifest's and tables' generator on the tools' host from `classfiles.py`'s
  data, as `bin/jrt-coverage --api` measures (the VM's port does it: the committed files at the base but for the new
  rule's lines); (b) the frozen JVM only, as now. *Recommended: (a)*: the VM and any host without the frozen JVM can
  regenerate them.
- **JBS57 `URLClassLoader`'s 3 and `ResourceBundle`'s 7.** (a) in jrt's overlay Java (`definePackage`, `getPermissions`
  translate; `findClass` of a class the world lacks `ClassNotFoundException`; the `Control` overloads over the bundle
  cache), `bin/jrt-convert update` on the host; (b) wait for JB3's module overloads and do them together. *Recommended:
  (b)*: the same files, one conversion.
- **JBS58 `RecordComponent.getAnnotatedType`.** (a) `TypeAnnotationSupport`'s `buildAnnotatedType` over the component's
  generic type with its type annotations from the forms (none kept today: an `AnnotatedType` without annotations, as the
  JDK gives for an unannotated component); (b) left absent. *Recommended: (a)*, small, with JB1.

### JB5's second round: JBS51, JBS54, JBS55, JBS56 as built (2026-12-07, VM, queue 621)

The user's decisions of 2026-12-07 (through the host): JBS50 to JBS58 as recommended, JBS57 (b). Built in this round:
JBS51 (a), JBS54 (a), JBS55 (a)'s four, JBS56 (a). Waiting for their windows: JBS52 with JB4, JBS57 with JB3, JBS58 and
the pool's factory family with JB1. java.base's merges are held: the branch grows.

- **JBS56 (a)**, `bin/jrt manifest --api` (`test/jrt/manifest_api.ae`): `test/jrt/manifest.ae` and `tables.ae` work on
  class data from a source, the running JDK by reflection on the frozen JVM (`test/jrt/manifest_jvm.ae`, `bin/jrt
  manifest`, which also records HotSpot's `getMethods` order of the overloads the tables list more than once,
  `test/jrt/manifest-order.edn`) or java.base's class files from `jdk/platform/java.base.decls` (the platform pin's, as
  `classfiles.py` reads them) with that recorded order, on the tools' host (about 5 s, 1 GiB; `make jrt-manifest`). The
  order file was bootstrapped from the base's `reflect_tables.ae`, which the frozen JVM wrote. Proof: at the base
  (126ac68cb) with JB5's two manifest rules off, `--api` writes `manifest.edn`, `manifest_test.ae` and `reflect_tables.ae`
  byte for byte; with them on, exactly the 13 members they add; on the branch, the committed files byte for byte (and
  again after this round's jrt members: `getPermittedSubclasses` added).
- **JBS55 (a)**: `ForkJoinPool.newTaskFor` 2, `submitWithTimeout`, `invokeAllUninterruptibly` are j2g's support functions
  (`J2g_ForkJoinPoolNewTaskForRunnable`, `...Callable`, `...SubmitWithTimeout`, `...InvokeAllUninterruptibly`) over jrt's pool:
  `newTaskFor` gives jdk26u's interruptible adapters outside a worker and the plain adapted tasks in one (those are
  `RunnableFuture`s now, as jdk26u's), protected as jdk26u's; `submitWithTimeout`'s timeout action is jdk26u's
  `TimeoutAction` (the action applied to the task, then its runner interrupted; `cancel(true)` with no action);
  `invokeAllUninterruptibly` is jrt's `InvokeAllUninterruptibly` (jdk26u's: each element adapted and executed, joined last
  to first, every task cancelled on a throw), its list an `ArrayList`. jdk26u's own pool calls none of them on itself (its
  `submit` adapts directly), so a call through the static type is the whole contract: no override dispatch.
- **JBS54 (a)**: `ClassInfo.Sealed`, `Permits` and `PermitNames`, read by `Class.isSealed` and `getPermittedSubclasses`
  (null when not sealed, a new array each call). j2g writes them in a class's registration (`arbace.j2g.out/permits`): a
  class its forms declare sealed, its permits clause's classes of the world in their order (one outside the world left
  out, as the JVM leaves out one it cannot load), or with none its direct subtypes in the analysis's definition order
  (javac infers those of the compilation unit, by position); an enum with a constant's class body (JLS 8.9), those
  classes. The interpreter's classes the same rule over its compilation (`arbace.classes.interp/permitted`), by binary
  name through the host (`Compiler$CF$Host.permits`, `CFGo.setPermitted`), found by `ForName` at each call (a later
  compilation's class too, as the JVM loads the attribute's classes then). jrt's own sealed classes as java.base's class
  files declare them: `Executable`, `Thread.Builder` and its `OfPlatform`, `OfVirtual`, `Reference` (its fourth,
  `FinalReference`, which jrt lacks, left out: the one divergence, not in the program). The JVM's filter of a permitted
  class that is not a direct subtype (`Class.isDirectSubType`) is not applied: javac refuses such a permits clause, so no
  forms have one.
- **JBS51 (a)**: `String.UNICODE_CASEFOLD_ORDER` is jrt's own Java, `jdk.internal.jrt.FoldCaseComparator` (its `compare`
  `String.compareToFoldCase`, JB5's support function; not `Serializable`, as jdk26u's `String$FoldCaseComparator`), read
  without javac on the tools' host as queue 620 read its overlay classes (`read-jdk --check --no-javac` against
  `jdk/platform`; `CaseInsensitiveComparator` read the same way gives its committed forms byte for byte), wired by j2g as
  `CASE_INSENSITIVE_ORDER` is (the root of its `<clinit>`, `String_UNICODE_CASEFOLD_ORDER` in `j2g_support` set at start,
  String's REPL table's field, `Class.getName`'s `java.lang.String$FoldCaseComparator`). `arbace/j2g/start.ae`'s list of
  the classes initialized at start, generated from runs, does not name it yet: compiled code keeps its guard.

**Not measured yet** (the user's plan of the evening: the VM suspended once the last Rust measure ended): the program
record again (`bin/j2g --program` over the jrt world, then `bin/jrt-coverage --api`; the first round's 116 of 178 should
gain the 4 pool members, `getPermittedSubclasses` and `UNICODE_CASEFOLD_ORDER`), the arm64 build that compiles this round's
Go (j2g's `Sealed`/`Permits` writes, the `setPermitted` native, the interpreter's call) and `bin/java-check --essential` on
it, and the two programs' interpreted runs (their forms read without javac on the VM, ready): left for the next window.

**Proof.** On the VM (arm64): jrt's Go tests 171 of 184 pass and one skips, the 12 others the 11 that read the frozen JVM's
testdata and `TestRuntimeErrorMessages`, as at the base; the 13 `TestJB5*` pass (`TestJB5PoolTasks`, `TestJB5Sealed` new).
`TestProcessHandles` failed once on the branch and once in ten runs at the base: it reads a child's command line before
`sh -c "exec sleep 10"` has exec'd (a race of its own, not this round's). `bin/j2g-unit` 420 pass (408 before; the families
`sealed` 9 and `fold-order` 3 new, `jb5` amended), its 2 failures and 2 skips the families that need the platform's class
files. `bin/jrt manifest --api` regenerated the three files (`getPermittedSubclasses` added). The programs
`test/java/jls/JB5Lang.java` (`UNICODE_CASEFOLD_ORDER`, JDK 26's) and `JB5Reflection.java` (`sealed()`; the VM's JDK 25
prints what its lines expect) wait for their JDK 26 references on the host. On the host: `bin/jrt-convert update` and
`verify` (`FoldCaseComparator`'s forms afresh), `bin/jrt manifest` on the frozen JVM (the same three files and the order
file), the JB5 programs' references and levels, `bin/jrt test`, `bin/j2g-unit`, the gate.

### As built: JB5's own (2026-12-07, VM, queue 622)

The user's decisions JBS1-JBS12, JBS40-JBS45 and JBS50-JBS58 as recommended. Queue 622 closes JB5's own 22 members of the
first round's table "Left open" but four: 6 were built in the second round (above), 12 now, the pool's factory family (4)
left with a proposal (JBS60). No member was added to `test/jrt/java-base-by-design.edn`.

- **JBS52 (a), `InvocationHandler.invokeDefault`.** jrt's `InvocationHandler_InvokeDefault_O_Method_O1__O`
  (`go/arbace/jrt/reflect.ae`) checks as jdk26u's `InvocationHandler.invokeDefault` and `Proxy.invokeDefault` do: a null
  proxy or method `NullPointerException`; "'proxy' is not a proxy instance"; "\"M\" is not a default method"; the caller's
  access to the method (`checkMemberAccess`); `findProxyInterface`, a port of `Proxy.findProxyInterfaceOrElseThrow` ("is
  not a method declared in the proxy class", "is overridden directly or indirectly by the proxy interfaces"); the arguments
  converted as `Method.invoke` converts them (`IllegalArgumentException` for a wrong count, type or a null primitive). The
  body is the declaring interface's, run non-virtually through the hook `jrt.DefaultMethodFor`, which j2g's dyn forms set
  with the proxy hook (`dynDefaultMethod`): an interpreted interface's body by its key (`DynClass.ByKey`), else a
  translated interface's entry of `dynIfaceDefaults` (the non-virtual invoker `superCall` uses), the arguments boxed. The
  default's exception propagates as it is, as the JDK's (not wrapped). Without the hook (no proxies in the program)
  `UnsupportedOperationException`. Not shared with JB4's `findSpecial` yet: JB4's `Lookup` is on queue 620's branch;
  `DefaultMethodFor` is the invoker it can call (JBS61).
- **JBS41 (a), `MethodHandleProxies`' default methods.** The wrapper (queue 620's overlay
  `java/lang/invoke/MethodHandleProxies.java`) throws `UnsupportedOperationException` for a default method; once both
  branches meet, its handler's `if (method.isDefault())` branch becomes `return InvocationHandler.invokeDefault(proxy,
  method, args);` (jdk26u's wrapper calls the default through its own `findSpecial`: the same body). Not changed here: the
  file is not on this branch.
- **JBS58 (a), `RecordComponent.getAnnotatedType`.** A component's type annotations are its field's (JLS 8.10.3: a
  `TYPE_USE` annotation of a component propagates to the private field, target `FIELD`; javac writes the same
  `RuntimeVisibleTypeAnnotations` on both): `TypeAnnotationData.rawRecordComponentTypeAnnotations`,
  `TypeAnnotationSupport.annotatedType(RecordComponent)` over `TypeAnnotationParser.buildAnnotatedType`, wired by j2g's
  `type-annotation-calls` as `Field.getAnnotatedType` is.
- **JBS57, `URLClassLoader`'s 3 and `ResourceBundle`'s 7** (built now, not with JB3: the module overloads stay JB3's, and
  JB3 is not on this branch; the same files take them then). `URLClassLoader.findClass` defines the class file of a
  directory URL (`NAME.class` by `findResource`) as jdk26u's `defineClass(String, Resource)` does (the package first,
  sealing checked by `getAndVerifyPackage`), an interpreted class (JD3); `definePackage(String, Manifest, URL)` and
  `isSealed` jdk26u's, the manifest read by `Manifest.getAttributes` where jdk26u asks `getTrustedAttributes`;
  `getPermissions` a `Permissions` (no `SecureClassLoader` in the world, no permission granted: the Security Manager is
  gone). `ResourceBundle`: `getBundle` with a `Control` (3), jdk26u's `getBundleImpl` without the cache (its checks
  "Invalid Control: getFormats", "getCandidateLocales", "TTL=", the cause kept as `CacheKey.setCause` keeps it),
  `clearCache` 2 (no cache: nothing to remove; `clearCache(null)` NPE), `Control.newBundle` and `needsReload` jdk26u's
  (the named module's checks left out: no class of the Go build is in a named module); `getLocale` and `getBaseBundleName`
  now answer. The divergence: with no cache, a second `getBundle` gives a new instance where the JDK's gives the cached one
  until it expires (`test/java/jls/JB5Own.java` clears the cache where the JDK's answer would depend on it).
- **The pool's factory family (4), left: JBS60.** `ForkJoinPool$ForkJoinWorkerThreadFactory` is not in the world (JB1's
  list), and a factory's thread is a `ForkJoinWorkerThread`, whose translated constructor registers with jdk26u's pool
  (`registerWorker`, `WorkQueue`); jrt's pool's workers are plain jrt threads made per task. A factory that the pool takes
  and never calls would be a stub that lies.

**Programs.** `test/java/jls/JB5Own.java`: `invokeDefault` through proxies of the program's interfaces and of
`Comparator` (a JDK default), its errors; `RecordComponent.getAnnotatedType` against `Field.getAnnotatedType`, a
parameterized component's argument; `URLClassLoader` over a temporary directory holding a class file (its hex, `javac
--release 8 -g:none`), `definePackage` with a manifest's main and entry attributes, sealing, `getPermissions`;
`ResourceBundle`'s Control overloads, a custom `Control`'s `newBundle` order, its errors, `newBundle` and `needsReload`.
The VM's JDK 25 runs it as its lines expect; its JDK 26 reference is the host's (`bin/java-check --record-ref --only`).
