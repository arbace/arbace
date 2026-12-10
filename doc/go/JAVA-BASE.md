# java.base in the Go build

How much of the JDK's `java.base` module the Go build of Arbace implements (B1a, before the
`arbace-for-golang` freeze; [B1-PLAN.md](B1-PLAN.md)). jrt is the Go build's Java runtime:
jdk26u sources translated by `bin/jrt-convert` (repr/java) and j2g, jrt's own Java in `overlay/`
translated the same way, and hand-written Go forms in `go/arbace/jrt/`; j2g stubs what it does
not translate ([JRT-SOURCES.md](JRT-SOURCES.md), [JRT-NOTES.md](JRT-NOTES.md),
[J2G-SPEC.md](J2G-SPEC.md) §4.1).
Measured on the branch `jbase` (2026-10-10), first from main at `6a33be8`, then after
"java.util completed" (from main at `8ace8b1`); measured again on the branch `go-juc` from main
at `d97e0f9` (2026-10-10: sockets, the JDK's resource data, java.time and java.util.concurrent
merged), on the branch `gosec` (2026-10-10, java.security's basics, with main at `7cc3637`
merged: processes), and last on the branch `gotext` (2026-10-11, java.text and the locales,
with main at `6cbed45` merged: gosec and gofix's resources by URL; the default `JRT_LOCALES=none`
build): j2g's program output made there (`bin/j2g --program`), JDK 26.0.2.1 built from
`/root/jdk26u`. The numbers below are the last measurement's (`gotext`), as in
`doc/go/java-base-coverage.edn`, unless a section says otherwise.

**Superseded numbers (2026-12-07, JB0).** `doc/go/java-base-coverage.edn` now holds JB0's measurement of the shipped build
(the gate's build at n3's key: 1,556 of 1,636 classes in Go, 16,724 of 17,546 members, 95.3%), and
`doc/go/java-base-coverage-program.edn` the whole-java.base program's (16,744, 95.4%); the tables below are the 2026-10-11
record's, kept as that history. The current inventory, the gaps and the plan to complete java.base are
[JAVA-BASE-SURVEY.md](JAVA-BASE-SURVEY.md).

Summary: java.base exports **1,636 API classes with 17,546 members** (public and protected
methods, constructors and fields, of its 58 exported packages). The Go build has **666 of the
classes (40.7%)**, and 79 more as names only, and provides **9,807 of the members (55.9%)**:
8,709 translated with their bodies, 47 translated with an operation that throws (it names
something outside the build), 1,051 hand-written in jrt; 35 more exist as stubs that throw.
The classes the Go build has are nearly complete (95.6% of their members); the rest is whole
packages left out: `java.lang.classfile`, most of `java.security` (its basics are in:
JRT-NOTES.md, "Security") and of `javax.*`,
`java.nio`'s channels, `java.lang.invoke`, most of `java.lang.foreign`. Of the **901 members
Arbace's runtime and REPL namespaces reference, 837 are provided (92.9%)**; the others are
D6's cuts and reworks (method handles, class loading). The first measurement (main
at `6a33be8`: 5,598 members, 31.9%) found primitive `Arrays.sort` and
`Comparator.naturalOrder` throwing on Go; the branch `jbase` fixed them and added java.util's
plain Java ("java.util completed": 5,787 members, 33.0%); sockets, java.time and
java.util.concurrent followed (JRT-NOTES.md, "Sockets (go-net)", "Time", "Concurrency"), then
java.security's basics (9,124 members, 52.0%, on `gosec`) and, on `gotext`
(JRT-NOTES.md, "Text and locales"), java.text whole with jdk26u's `Locale` and `Currency`:
`java.text` 575 of 580 members (99.1%; was 50, 8.6%), `java.util` 2,203 of 2,695 (81.7%).

## Method

`bin/jrt-coverage [OUT]` (bash) with its Clojure in `test/jrt/jrt_coverage.ae`
(`jrt.jrt-coverage`, next to `jrt.java-surface`). It ran on Arbace's `target/stage2`
(`bin/lib/tools.bash`); since S4 on the frozen JVM Arbace (`bin/lib/frozen.bash`), takes about
15 s, and writes:

- `doc/go/java-base-coverage.edn` (OUT; Clojure reader): totals, Arbace's use, per package
  family, per package, and per class its status and its members' counts by status;
- `.tmp/jrt-coverage/members.edn`: every class and member with its status;
- `.tmp/jrt-coverage/summary.md`: the tables of this document.

Inputs: j2g's output for the program (`J2G_OUT`, default `target/arbace-go/j2g`, written by
`bin/arbace-go --build`, or `bin/j2g --program --out DIR`; since S1 j2g reads the committed
`jdk/forms`), jrt's forms (`go/arbace/jrt/`, its `manifest.edn`), `bin/jrt-convert`'s
`sources.txt` (`JRT_WORK`'s, default the committed `jdk/sources.txt`) and Arbace's use
(`SURFACE`, default `doc/go/java-surface.edn`, the last output of `bin/java-surface`, retired
2026-10-12). Deterministic: the output depends only on these and the JDK.

**The API** is read by reflection on the running JDK 26 (26.0.2.1, built from `/root/jdk26u`,
the sources jrt translates): the packages `java.base` exports to every module
(`ModuleDescriptor.exports`, unqualified), their class files in the module image (`jrt:/`), of
those the public classes and the public or protected member classes of accessible classes (not
synthetic, anonymous or local), and of each class its *declared* public and protected methods,
constructors and fields (protected ones only in non-final classes), without synthetic members
and bridges. Members are named as the JVM names them, name and descriptor, which is how j2g
names them too (its stubs, its report, its Go names, §4.4). Reflection rather than jdk26u's
sources: it gives the compiled API exactly (implicit members such as an enum's `values`,
generated classes, no doc-comment conventions to apply) in the descriptors j2g uses; the jmods
hold the same class files. Inherited members are counted once, on the declaring class.

**The Go build**, per class:

| status | meaning |
|---|---|
| translated | j2g translated it (report's `:translated`) from jdk26u's source, or from jrt's own Java (`overlay/jdk`, KIND `overlay` in `sources.txt`) |
| declared | j2g declared it from reflection (a JDK marker interface without source) |
| hand-written | jrt defines it (a `Define` registration in `go/arbace/jrt/`, or the manifest) |
| cut | a name only: j2g registers it for the evaluator (`j2g_cut.go`), its members throw `UnsupportedOperationException` (D6; J2G-SPEC §4.1, amendment M3) |
| absent | not in the Go build |

and per member:

| status | meaning |
|---|---|
| translated | translated with its body (abstract: declared in the Go interface) |
| partial | translated, but an operation in it names a class or member outside the build and throws when reached (an operation-level stub; j2g's report, `:unavailable`) |
| hand-written | jrt implements it: in the manifest, or its Go name (§4.4) defined in the program's jrt package, or in a member table of jrt's classes (`reflect_tables`, `reflect_tables_j2g`, `j2g_support`) |
| stub | exists in Go and throws `j2g: not translated` (not reached from the program's roots, or its translation failed) |
| outside type | not in Go: its descriptor names a class outside the build (J2G-SPEC §4.1) |
| cut | a member of a cut class |
| absent | not in the build: of an absent class, a member jrt does not implement, or a member the translated source lacks (jrt's own Java is a subset; a variant cut it) |

"Provided" is translated, partial or hand-written. **Cross-check:** for every member of a
translated class, its Go name (§4.4: the method, `Impl_` method, static function, `_New`
function or `Ctor` method, static variable) is looked up in the program's forms; it must exist
exactly when the status says the member is in Go. 0 mismatches.

**Reachability.** With `--program` j2g roots every public member of every class with Java forms
(J2G-SPEC §10.6), so a translated class's public members are all reached and translated; `stub`
catches protected members not reached and failed translations. What Arbace itself reaches is
measured instead from its references: the members the runtime (`arbace.lang`) and the namespaces
loaded at a REPL's start reference (java-surface.edn, groups `:runtime` and `:repl`; regenerated
for this measurement, unchanged; regenerated again on 2026-10-11 against main at `9f15aea`,
which moved "Arbace's use" below from 896 members to 901, the rest unchanged).

## Numbers

### Overall

Columns: classes (the API's), in Go (translated, declared or hand-written), cut (names only);
members, provided (translated, partial or hand-written) and their share, then the members by
status ("cut or absent" together).

|  | classes | in Go | cut | members | provided | % | translated | partial | hand-written | stub | outside type | cut or absent |
|---|---:|---:|---:|---:|---:|---:|---:|---:|---:|---:|---:|---:|
| **java.base** | 1,636 | 666 | 79 | 17,546 | 9,807 | 55.9% | 8,709 | 47 | 1,051 | 35 | 104 | 7,600 |

The 666 classes in Go have 10,258 API members, of which 9,807 (95.6%) are provided. Of the
translated classes, 13 are jrt's own Java rather than jdk26u's (provided of members):
`FileDescriptor` 6/6, `FileInputStream` 13/14, `FileOutputStream` 10/11, `InputStreamReader`
9/10, `OutputStreamWriter` 11/12, `java.net.URLClassLoader` 13/16, `java.nio.file.Files` 44/70,
`Path` 30/33, `Calendar` 110/111, `GregorianCalendar` 35/35, `ResourceBundle` 12/23 and its
`Control` 14/16, `java.util.zip.InflaterInputStream` 11/15.

| kind | members | provided | % |
|---|---:|---:|---:|
| ctor | 1,597 | 815 | 51.0% |
| field | 2,300 | 1,202 | 52.3% |
| method | 13,649 | 7,790 | 57.1% |

### The big packages

|  | classes | in Go | cut | members | provided | % | translated | partial | hand-written | stub | outside type | cut or absent |
|---|---:|---:|---:|---:|---:|---:|---:|---:|---:|---:|---:|---:|
| `java.io` | 86 | 45 | 3 | 922 | 493 | 53.5% | 490 | 3 | 0 | 5 | 4 | 420 |
| `java.lang` | 129 | 87 | 26 | 2,226 | 1,857 | 83.4% | 1,215 | 4 | 638 | 0 | 4 | 365 |
| `java.lang.invoke` | 25 | 0 | 2 | 331 | 0 | 0.0% | 0 | 0 | 0 | 0 | 0 | 331 |
| `java.lang.ref` | 7 | 4 | 1 | 22 | 15 | 68.2% | 0 | 0 | 15 | 0 | 0 | 7 |
| `java.lang.reflect` | 34 | 12 | 7 | 347 | 119 | 34.3% | 37 | 0 | 82 | 0 | 0 | 228 |
| `java.math` | 4 | 4 | 0 | 177 | 177 | 100.0% | 177 | 0 | 0 | 0 | 0 | 0 |
| `java.net` | 66 | 30 | 4 | 760 | 387 | 50.9% | 384 | 3 | 0 | 3 | 12 | 358 |
| `java.nio` | 14 | 9 | 4 | 365 | 190 | 52.1% | 179 | 11 | 0 | 0 | 4 | 171 |
| `java.nio.charset` | 12 | 4 | 0 | 106 | 24 | 22.6% | 4 | 0 | 20 | 0 | 0 | 82 |
| `java.nio.file` | 47 | 18 | 0 | 252 | 120 | 47.6% | 120 | 0 | 0 | 0 | 17 | 115 |
| `java.security` | 98 | 27 | 5 | 663 | 198 | 29.9% | 198 | 0 | 0 | 5 | 2 | 458 |
| `java.text` | 35 | 35 | 0 | 559 | 554 | 99.1% | 554 | 0 | 0 | 5 | 0 | 0 |
| `java.time` | 19 | 19 | 0 | 794 | 794 | 100.0% | 794 | 0 | 0 | 0 | 0 | 0 |
| `java.util` | 134 | 126 | 0 | 2,239 | 2,089 | 93.3% | 2,059 | 4 | 26 | 3 | 3 | 144 |
| `java.util.concurrent` | 81 | 72 | 0 | 1,199 | 1,107 | 92.3% | 1,009 | 4 | 94 | 5 | 3 | 84 |
| `java.util.concurrent.atomic` | 16 | 13 | 0 | 319 | 259 | 81.2% | 151 | 0 | 108 | 0 | 0 | 60 |
| `java.util.concurrent.locks` | 14 | 14 | 0 | 201 | 170 | 84.6% | 102 | 0 | 68 | 6 | 0 | 25 |
| `java.util.function` | 43 | 43 | 0 | 79 | 79 | 100.0% | 79 | 0 | 0 | 0 | 0 | 0 |
| `java.util.random` | 7 | 6 | 0 | 90 | 70 | 77.8% | 64 | 6 | 0 | 0 | 0 | 20 |
| `java.util.regex` | 4 | 4 | 0 | 82 | 82 | 100.0% | 82 | 0 | 0 | 0 | 0 | 0 |
| `java.util.stream` | 21 | 21 | 0 | 300 | 300 | 100.0% | 300 | 0 | 0 | 0 | 0 | 0 |

### By package family

Each package with its subpackages, except those counted as families of their own
(`java.util.concurrent` with `atomic` and `locks`, `java.util.regex`, `java.util.stream`,
`java.util.function`; `java.util` keeps `jar`, `zip`, `spi` and `random`). Every package is in `doc/go/java-base-coverage.edn` and `.tmp/jrt-coverage/summary.md`.

|  | classes | in Go | cut | members | provided | % | translated | partial | hand-written | stub | outside type | cut or absent |
|---|---:|---:|---:|---:|---:|---:|---:|---:|---:|---:|---:|---:|
| `java.util` | 180 | 142 | 5 | 2,695 | 2,203 | 81.7% | 2,167 | 10 | 26 | 6 | 6 | 480 |
| `java.lang` | 129 | 87 | 26 | 2,226 | 1,857 | 83.4% | 1,215 | 4 | 638 | 0 | 4 | 365 |
| `java.util.concurrent` | 111 | 99 | 0 | 1,719 | 1,536 | 89.4% | 1,262 | 4 | 270 | 11 | 3 | 169 |
| `java.lang.classfile` | 220 | 0 | 0 | 1,628 | 0 | 0.0% | 0 | 0 | 0 | 0 | 0 | 1,628 |
| `java.time` | 70 | 58 | 0 | 1,565 | 1,355 | 86.6% | 1,355 | 0 | 0 | 0 | 0 | 210 |
| `java.security` | 206 | 30 | 6 | 1,307 | 199 | 15.2% | 199 | 0 | 0 | 5 | 2 | 1,101 |
| `java.io` | 86 | 45 | 3 | 922 | 493 | 53.5% | 490 | 3 | 0 | 5 | 4 | 420 |
| `java.net` | 71 | 32 | 4 | 774 | 395 | 51.0% | 392 | 3 | 0 | 3 | 12 | 364 |
| `java.text` | 41 | 41 | 0 | 580 | 575 | 99.1% | 575 | 0 | 0 | 5 | 0 | 0 |
| `javax.crypto` | 62 | 6 | 1 | 407 | 37 | 9.1% | 36 | 1 | 0 | 0 | 0 | 370 |
| `java.nio.file` | 74 | 19 | 1 | 405 | 122 | 30.1% | 122 | 0 | 0 | 0 | 17 | 266 |
| `java.nio` | 14 | 9 | 4 | 365 | 190 | 52.1% | 179 | 11 | 0 | 0 | 4 | 171 |
| `java.lang.reflect` | 34 | 12 | 7 | 347 | 119 | 34.3% | 37 | 0 | 82 | 0 | 0 | 228 |
| `javax.net` | 45 | 0 | 0 | 338 | 0 | 0.0% | 0 | 0 | 0 | 0 | 0 | 338 |
| `java.lang.invoke` | 25 | 0 | 2 | 331 | 0 | 0.0% | 0 | 0 | 0 | 0 | 0 | 331 |
| `java.nio.channels` | 62 | 0 | 2 | 323 | 0 | 0.0% | 0 | 0 | 0 | 0 | 0 | 323 |
| `java.util.stream` | 21 | 21 | 0 | 300 | 300 | 100.0% | 300 | 0 | 0 | 0 | 0 | 0 |
| `java.lang.foreign` | 25 | 2 | 12 | 261 | 44 | 16.9% | 33 | 11 | 0 | 0 | 51 | 166 |
| `javax.security` | 43 | 2 | 0 | 209 | 4 | 1.9% | 4 | 0 | 0 | 0 | 0 | 205 |
| `java.math` | 4 | 4 | 0 | 177 | 177 | 100.0% | 177 | 0 | 0 | 0 | 0 | 0 |
| `java.lang.constant` | 12 | 2 | 0 | 168 | 1 | 0.6% | 1 | 0 | 0 | 0 | 1 | 166 |
| `java.lang.module` | 19 | 0 | 0 | 148 | 0 | 0.0% | 0 | 0 | 0 | 0 | 0 | 148 |
| `java.nio.charset` | 13 | 4 | 0 | 109 | 24 | 22.0% | 4 | 0 | 20 | 0 | 0 | 85 |
| `java.util.regex` | 4 | 4 | 0 | 82 | 82 | 100.0% | 82 | 0 | 0 | 0 | 0 | 0 |
| `java.util.function` | 43 | 43 | 0 | 79 | 79 | 100.0% | 79 | 0 | 0 | 0 | 0 | 0 |
| `java.lang.annotation` | 12 | 0 | 5 | 35 | 0 | 0.0% | 0 | 0 | 0 | 0 | 0 | 35 |
| `java.lang.runtime` | 3 | 0 | 0 | 24 | 0 | 0.0% | 0 | 0 | 0 | 0 | 0 | 24 |
| `java.lang.ref` | 7 | 4 | 1 | 22 | 15 | 68.2% | 0 | 0 | 15 | 0 | 0 | 7 |

### Arbace's use

The members Arbace's runtime and REPL namespaces reference (java-surface.edn), in java.base's
exported API:

| members used | translated | partial | hand-written | stub | outside type | cut | absent |
|---:|---:|---:|---:|---:|---:|---:|---:|
| 901 | 587 | 0 | 250 | 0 | 2 | 23 | 39 |

837 of 901 (92.9%) are provided (833 of 896 before the surface was regenerated on
2026-10-11: the JVM's `bean` by reflection added to the REPL's references `Class.getMethod`,
`getModifiers`, `getPackageName`, `Method.getParameterCount`, `isBridge`, `Character.isUpperCase`
and `Module.isExported`, and `*arbace-version*` `InputStream.readAllBytes` and
`String(byte[], String)`; 827 at the measurement on `gosec`, 805 on `go-juc`, 793 at the
first). The 64 others are cut or reworked by decision: method handles and call sites
(`java.lang.invoke`, 35: the evaluator replaces `invokedynamic`), class loading (`ClassLoader`'s
`defineClass`, `findClass`, `findLoadedClass`, `resolveClass`, `getSystemResource` and
`getSystemResourceAsStream`, 6; `URLClassLoader.findClass`; jars: `JarURLConnection.getJarFile`,
`JarFile.getEntry`, `ZipEntry.getTime`), channels (`FileChannel`, `getChannel`,
`Reader.read(CharBuffer)`, `AbstractInterruptibleChannel.close`, 6), annotations (`Retention`,
`RetentionPolicy`, `getAnnotation` twice, 4), modules (`Class.getModule`, `Module.getName`, `Module.isExported`: the Go build's `bean` has no
modules, `arbace/lang/go/ns/core_bean.subst.ae`, since S4 `arbace/core_bean.ae`),
`Runtime.version`/`Version.feature`, `System.loadLibrary`, `URLEncoder.encode`, serialization's
`defaultWriteObject`, and `Executable.getName` (declared abstract there; `Method` and
`Constructor` provide it). Processes (`Process`, `ProcessBuilder`, its `Redirect`, 21; amendments
PR1-PR7), sockets (`Socket`, `ServerSocket`, `InetAddress`; NT1-NT5), `Runtime.exec`,
`System.getProperties`, `Thread$Builder.factory`, `DateFormat`/`SimpleDateFormat` (TL) and
`ClassLoader.getResource*` with most of `URLClassLoader` (gofix, "Resources by URL") are
provided since the earlier measurements.

## What is implemented

- **Translated from jdk26u** (plain Java, exact semantics): the boxed numbers, `Character` with
  JDK 26's Unicode tables, the exceptions and errors of `java.lang`; `java.math` whole;
  `java.util`'s collections (lists, sets, maps, deques, `Hashtable`/`Vector`/`Stack`,
  `IdentityHashMap`, `EnumSet`/`EnumMap`, the sequenced and immutable collections),
  `Arrays` (with the primitive and parallel sorts since JB1), `Collections`, `Objects`,
  `Optional*`, `Comparator`'s natural-order comparators, `SortedSet`, `BitSet`,
  `PriorityQueue`, `WeakHashMap`, `StringTokenizer`, `Base64`, `SplittableRandom`, the event
  classes, `Formatter`, `Properties`, `Random`,
  `UUID`, `HexFormat`, `StringJoiner`, `Spliterators`; `java.util.stream` and
  `java.util.function` whole; `java.util.regex` (D5); `java.util.random`'s
  `RandomGenerator`; `java.util.concurrent` but for `ForkJoinPool`, the field updaters and
  `StructuredTaskScope` (its collections and queues, synchronizers, `CompletableFuture`, the
  executors, `ThreadLocalRandom`, the atomic arrays, adders and accumulators, `StampedLock`,
  `AbstractQueuedSynchronizer`; JRT-NOTES.md, "Concurrency");
  `java.io`'s readers, writers and streams, `File` and the Unix file system; `java.net.URI`,
  `URL` with the `file:` connection, `URLDecoder`, `Socket`, `ServerSocket`, `InetAddress`
  (JRT-NOTES.md, "Sockets (go-net)"); `Process`, `ProcessBuilder`, `ProcessHandle`
  ("Processes"); `java.time` with its ISO chronology, formats and zone rules, and
  `java.util.TimeZone`/`SimpleTimeZone` ("Time"); `java.text` whole, `Locale` and `Currency`
  ("Text and locales"); `java.nio`'s heap buffers (amendment RD4), `CRC32`, `ZipException`;
  `java.nio.file`'s `Paths`, options and exceptions; java.security's basics (`MessageDigest`
  and its streams, `SecureRandom`, `Provider`, `Security`, `javax.crypto.Mac`, `SecretKeySpec`,
  the SUN and SunJCE providers' digests, generators and HMACs; JRT-NOTES.md, "Security").
- **jrt's own Java** (overlay, translated by j2g): `FileDescriptor`, `FileInputStream`,
  `FileOutputStream`, `InputStreamReader`, `OutputStreamWriter`, `java.nio.file.Path` and
  `Files` (a subset), `Calendar`, `GregorianCalendar`, `ResourceBundle` and its `Control`,
  `java.util.zip.InflaterInputStream`, `URLClassLoader` (over directories), and outside the API
  `jdk.internal.jrt.ClassPathResources` (the class path's resources; "Resources by URL").
- **Hand-written Go**: `Object`, `Class` and `java.lang.reflect` (over j2g's member tables),
  `String`, `StringBuilder`, `StringBuffer` (UTF-16, D4), `Math`, `StrictMath`, `System`,
  `Runtime`, `Thread`, `ThreadLocal`, `Throwable`, `StackTraceElement`, `Enum`, `Record`;
  references; atomics (`AtomicBoolean`, `Integer`, `Long`, `Reference`), locks
  (`ReentrantLock`, `ReentrantReadWriteLock`, `Condition`, `LockSupport`), the executors'
  interfaces, `ForkJoinPool`/`ForkJoinTask`, `CountDownLatch`, `Semaphore`; `Charset`
  (six charsets), `Date`.

## Stubbed and partial

At the last measurement (`gotext`) there are 35 stubs, 47 partial members and 104 outside type,
each listed with its status in `.tmp/jrt-coverage/members.edn` (`bin/jrt-coverage`); per class,
`doc/go/java-base-coverage.edn`'s `:classes` counts them. By class: the stubs are
`ForkJoinWorkerThread` (3), `AbstractQueuedSynchronizer` (3), `AbstractQueuedLongSynchronizer`,
`PrintStream`, `PrintWriter`, `Provider`, `SocketImpl`, `AttributedCharacterIterator$Attribute`
(2 each), and one each in `ObjectStreamException`, `ServerSocket`, `MessageDigest`,
`SecureRandom`, `SecureRandomSpi`, `DateFormat$Field`, `MessageFormat$Field`,
`NumberFormat$Field`, `Calendar`, `Observable`, `ResourceBundle`, `CompletionException`,
`TimeUnit`, `AbstractOwnableSynchronizer` and three `java.util.spi` providers; the partial
members are `MemorySegment`'s 11, the heap buffers' 11 (`ByteBuffer`, `CharBuffer`,
`IntBuffer`), the `RandomGenerator` family's 6 (`of(String)`), and 19 in `DataInputStream` (2),
`ByteArrayInputStream`, the four `describeConstable`, `InetAddress`, `URLConnection`,
`URLStreamHandler`, `List`, `Map`, `Properties` (2), `CountedCompleter`,
`ForkJoinWorkerThread` (3) and `MacSpi`; the outside-type
members are `MemorySegment`'s 51, `Files`' 14 and `Path`'s 3, `ByteBuffer`'s 4, and one or two in
the file streams, readers and writers (`getChannel`), the boxed numbers (`resolveConstantDesc`),
the sockets and `URL`'s classes (`Proxy`, `NetworkInterface`), `InflaterInputStream`,
`ResourceBundle`, `Executors`, `BitSet`, `AlgorithmConstraints`. The lists that follow are the
measurement after "java.util completed" (2026-10-10), kept as that record: several of their
members are provided since (`Instant.parse` and `Instant`'s `java.time.temporal` members,
`TimeUnit`'s and `TimeZone`'s `java.time` conversions, `UUID.ofEpochMillis`).

**Stubs (12 members).** Every public member of a translated class is a root, so the stubs are
protected members and constructors nothing reaches: `ObjectStreamException`'s two cause
constructors, `PrintStream`'s and `PrintWriter`'s `setError`/`clearError`, `Calendar()`,
`Observable.setChanged`, `ForkJoinWorkerThread(ForkJoinPool)`, `onStart`, `onTermination`,
`TimeUnit.timedWait`. A subclass the evaluator makes (`proxy`) calling one of them throws.

**Partial (25 members).** Translated, with one operation that names a class or member outside
the build and throws when that path runs (j2g's report, `:unavailable`, gives each reason):

| members | outside the build | what throws |
|---|---|---|
| the six `RandomGenerator` `of(String)` factories | `RandomGeneratorFactory` | always |
| `describeConstable` of `Boolean`, `Byte`, `Character`, `Short` | `ConstantDescs` | always |
| `DataInputStream.readLine`, `readUTF` | `PushbackInputStream`, `DataInput` | `readLine` on a lone `\r` (`\r` not followed by `\n`), `readUTF` always |
| `UUID.ofEpochMillis`, `List.ofLazy`, `Map.ofLazy`, `Properties.loadFromXML`/`storeToXML`, `Instant.parse`, `ByteArrayInputStream.transferTo`, `URLConnection.getHeaderFieldDate`, `URLStreamHandler.setURL`, `CountedCompleter.helpComplete`, three of `ForkJoinWorkerThread` | `SecureRandom`, `LazyCollections`, XML, `DateTimeFormatter`, ... | when the path runs |

The status is per method: a method whose own code is complete but which calls a partial private
method is counted as translated. One such case is known: `BigInteger.nextProbablePrime` (and
`isProbablePrime` of large numbers) reach `passesMillerRabin`, which needs
`ThreadLocalRandom.current()`, which works since java.util.concurrent was translated.

**Outside type (72 members).** Members of translated classes whose descriptors name a class
outside the build do not exist in Go: `Instant`'s 21 `java.time.temporal` members, `Files`' 17
attribute, channel and directory-stream members, `getChannel`, the `ByteBuffer`, `LongBuffer`,
`CharBuffer` and coder overloads (`Base64`, `BitSet`, the readers and writers), `TimeUnit`'s and
`TimeZone`'s `java.time` conversions, `resolveConstantDesc`, `Matcher.toMatchResult`
(`MatchResult` is cut), `URL`'s `Proxy` overloads. A further 14 are absent from jrt's own Java
(`Files.list`, `isSymbolicLink`, links, attributes, `mismatch`, `probeContentType`;
`TimeZone.availableIDs`).

## Cut, and why

D6 ([B1-PLAN.md](B1-PLAN.md)) left out of the first REPL what has no Go-side meaning yet;
JAVA-SURFACE.md lists what of Arbace each cut breaks, J2G-SPEC §12 what is out of scope. The
cut classes Arbace names exist as names whose members throw; everything else is absent.

| area | in the Go build | why |
|---|---|---|
| class loading, `java.lang.invoke`, `java.lang.classfile`, `java.lang.constant` (but `Constable`, `ConstantDesc`) | absent or cut | the evaluator replaces bytecode, call sites and method handles (D2); no class files |
| `java.lang.reflect`'s generic and annotated types, annotations at run time | absent | closed world over j2g's member tables (JAVA-SURFACE.md decision 1; amendment R16) |
| processes (`Process`, `ProcessBuilder`), `ProcessHandle` | translated (since 2026-10-10) | D6 reversed for them (amendments PR1-PR7; JRT-NOTES.md, "Processes"): over the host's `HostProc`; `sh` and `arbace.java.process` are in |
| `java.net`'s URL connections but `file:`, `HttpURLConnection`, `DatagramSocket`, `NetworkInterface`, `Proxy`, `URLEncoder` | cut or absent | D6; sockets, `InetAddress` and the socket REPL are translated since 2026-10-10 (amendments NT1-NT5; JRT-NOTES.md, "Sockets (go-net)"), `URLClassLoader` over directories is jrt's own Java ("Resources by URL") |
| `java.nio`'s direct and mapped buffers and the `Long`, `Short`, `Float`, `Double` buffers, channels, charset coders, most of `java.nio.file` | absent or cut | D6; the heap `ByteBuffer`, `CharBuffer` and `IntBuffer` are translated (amendment RD4); the file system is reached through `File` and jrt's `Path`/`Files` (FS2) |
| `java.time` (but its non-ISO chronologies, absent), `java.text` | translated (since 2026-10-10, 2026-10-11) | D6 reversed for them (amendments TM1-TM9, TL1-TL8; JRT-NOTES.md, "Time", "Text and locales"); the shipped build's locale data are java.base's root and English (`JRT_LOCALES=none`), `common` or `all` add jdk.localedata's |
| serialization (`ObjectInputStream`, `ObjectOutputStream`) | absent | D6, J2G-SPEC §12 |
| `java.security`, `javax.crypto` beyond their basics (signatures, ciphers, keys, key stores, certificates, the providers but SUN and SunJCE); `javax.net`, `javax.security` (but `Destroyable`) | absent | not used by Arbace; the basics (`MessageDigest`, `SecureRandom`, `Mac`, `SecretKeySpec`, `Provider`, `Security`) are translated since 2026-10-10 (amendments SC1-SC7; JRT-NOTES.md, "Security") |
| `java.util.jar`, `java.util.zip` (but `CRC32`, `Checksum`, `ZipException` and jrt's `InflaterInputStream`), `ServiceLoader`, `java.util.spi` (but the locale service providers), `java.lang.module`, `Module`, `Package` | absent or cut | no jars or modules in a static executable; `ResourceBundle` is jrt's own Java (amendments TM4, TL5), `InflaterInputStream` too (RD3) |
| `java.lang.foreign`, `ScopedValue`, `StructuredTaskScope`, `StackWalker` | absent or cut | VM features without a Go counterpart yet |

## Notable gaps

- **Fixed on this branch** ("java.util completed" below): primitive `Arrays.sort`,
  `parallelSort`, `parallelPrefix`, `Comparator.naturalOrder`/`nullsFirst`/`nullsLast`,
  `Comparator.comparing` and every other serializable lambda (they threw
  `ClassCastException`), `SortedSet`, `TreeMap`'s copies from sorted maps.
- **`java.util`**: no `Scanner`, `ServiceLoader`, `Timer` (`Cleaner`); `ResourceBundle` 12 of 23
  (jrt's own: no `getBundle` by module or class loader); `Date` 26 of 35 (no deprecated setters,
  `parse`, `toLocaleString`). `Locale` (75 of 75), `Locale.Builder`, `Currency`, `TimeZone` and
  `SimpleTimeZone` are jdk26u's since the branches `go-time` and `gotext` (they were gaps at the
  first measurements: `Locale` 21 of 75).
- **`java.util.concurrent`**: 72 of 81 classes (atomic 13 of 16, locks 14 of 14); missing
  are the field updaters, `StructuredTaskScope` and its kin, and most of jrt's hand-written
  `ForkJoinPool` (its work stealing; JRT-NOTES.md, "Concurrency", Decisions).
- **`java.lang`**: `Class` 57 of 81 members (no annotations, modules, packages, nest, sealed or
  record reflection, member classes, `getResource`), `ClassLoader` 11 of 43, `System` 20 of 31 (no
  `loadLibrary`, `Logger`), `Thread` 44 of 57 (no thread groups, `ofPlatform`, the `Duration`
  overloads of `join` and `sleep`), `Runtime` 15 of 20 (no `version`; `exec` since PR4; `System.getProperties`, `Thread.getState`
  since the sockets (NT) and JC8).
- **`java.lang.reflect`**: 119 of 347 members; `Field` 12 of 35 (no typed getters and setters),
  `Executable` 7 of 22, no `Parameter`, `RecordComponent`, generic types.
- **`java.io`**: no `DataOutputStream`/`DataOutput`, `RandomAccessFile`, `PushbackInputStream`,
  `CharArrayWriter`, `Piped*`, `Console`, `StreamTokenizer`, serialization.
- **`java.nio.charset`**: no `CharsetEncoder`/`Decoder`; six charsets (R18, S6).

## Going further

What it would take, roughly by cost (agent-assisted days at the pace of B1a):

1. **More plain Java of `java.util`**: done on this branch (below). What is left of
   `java.util` needs other parts: `Scanner` (`CharBuffer`), `Currency` and `ResourceBundle`
   (data files, class loading), `Timer` (`Cleaner`), `Locale`'s rest (locale data); `Currency`
   and `Locale` are done since (`gotext`), `ResourceBundle` is jrt's own (TM4, TL5).
2. **`java.util.concurrent` beyond the shims** (done, branch `go-juc`, 2026-10-10: amendments
   JC1-JC10, JRT-NOTES.md "Concurrency"; as planned here): JDK 26's concurrent classes use
   `VarHandle` (`ConcurrentLinkedQueue`, `ConcurrentSkipListMap`, `CompletableFuture`,
   `Exchanger`, the atomic arrays and field updaters, `Striped64`/`LongAdder`) or AQS over
   `Unsafe` (`AbstractQueuedSynchronizer`, `StampedLock`). j2g would compile field `VarHandle`s
   (`MethodHandles.lookup().findVarHandle` constants and their access modes) to Go atomics, as
   jrt's `Unsafe` does for `ConcurrentHashMap`; then the classes translate. `ThreadPoolExecutor`,
   `Executors` and `AbstractExecutorService` are plain Java over AQS and could replace the
   hand-written executors (a decision: exact Java semantics against goroutine-native shims).
3. **`java.time`** (done, branch `go-time`, 2026-10-10: amendments TM1-TM9, JRT-NOTES.md
   "Time"; the non-ISO chronologies left out) (2-4 days): 58,000 lines of plain Java; it needs the time-zone database
   (`tzdb.dat` as a resource of the executable, `ZoneRulesProvider`) and `java.text`-free
   formatting paths; `DateTimeFormatter`'s localized text needs locale data.
4. **`java.text` and locales** (done 2026-10-11, JRT-NOTES.md "Text and locales"): `DecimalFormat`, `SimpleDateFormat`,
   `MessageFormat`, `Collator`, `BreakIterator` need the CLDR locale providers (large generated
   data); a root-and-`en_US`-only provider, as jrt has for `DecimalFormatSymbols` (R17), is the
   small way.
5. **`java.nio` buffers and channels** (the heap buffers done, amendment RD4; channels open)
   (3-5 days): buffers are generated from templates and lean
   on `ScopedMemoryAccess` and `Unsafe`; `FileChannel` and the socket channels need the host
   interface (§9.4) to grow; the charset coders follow.
6. **Sockets and `InetAddress`** (done, branch `go-net`, 2026-10-10: amendments NT1-NT5,
   JRT-NOTES.md "Sockets (go-net)"): over Go's `net`, through the host interface.
7. **Out of reach without a VM** (or by design): `java.lang.invoke` beyond what the evaluator
   needs, `java.lang.classfile` as a run-time loader, `java.lang.foreign`, the rest of `java.security`
   and `javax.crypto` (portable Java, but large: providers in `sun.security.*`; the basics are
   translated since 2026-10-10, their block functions over Go's `crypto`; Go's `crypto` would
   back a small provider), modules.

## java.util completed (branch `jbase`, 2026-10-10)

The user's decision of 2026-10-10: close the gaps above and add the plain Java of `java.util`
before the freeze (java.time and java.util.concurrent are other branches'). Done, from main at
`8ace8b1`:

- **25 jdk26u files added to the closure** (`util-sources` in `test/jrt/jrt_sources.ae`,
  amendment JB1): `DualPivotQuicksort`, `ArraysParallelSortHelpers`, `ArrayPrefixHelpers`,
  `Comparators`, `SortedSet`, `jdk.internal.util.random.RandomSupport`, `java.math.BitSieve`,
  `BitSet`, `PriorityQueue`, `WeakHashMap`, `StringTokenizer`, `Base64`, `SplittableRandom`,
  `EventObject`, `EventListener`, `EventListenerProxy`, `Observable`, `Observer`, and the
  exceptions and constants `TooManyListenersException`, `InputMismatchException`,
  `MissingResourceException`, `IllformedLocaleException`, `InvalidPropertiesFormatException`,
  `FormattableFlags`, `ServiceConfigurationError`. `bin/jrt-convert`: 414 files, all compiled to
  javac's class shapes (410 identical, the 4 known differences).
- **Three Go-build variants** (`overlay/jdk/variants/`, amendment JB2): `TreeMap` (its
  sorted-build methods without the `ObjectInputStream` parameter, called from the copy
  constructor, `clone`, `putAll` and `addAllForTreeSet`), `BitSet` (`valueOf(byte[])` and
  `toByteArray` by shifts instead of a little-endian `ByteBuffer`), `RandomGenerator`
  (`isDeprecated` is false: no annotations in the Go build, R16).
- **j2g**: FromFn's array results (amendment JB3) and lambdas with marker interfaces
  (amendment JB5); **jrt**: forked tasks not yet done run again (amendment JB4).
- **The oracle**: `test/oracle/forms/java_util.ae`, 161 cases recorded on the JVM: all pass on
  Go but the three `nextProbablePrime` cases (`ThreadLocalRandom.current`, listed in
  `known-go-amd64.edn` with that reason).

| | before (main `8ace8b1`) | after |
|---|---:|---:|
| java.base members provided | 5,598 (31.9%) | 5,787 (33.0%) |
| of which partial | 108 | 25 |
| classes in Go | 384 | 405 |
| `java.util` (the package) provided | 1,731 of 2,239 (77.3%) | 1,916 (85.6%) |
| executable, amd64 | 80,126,079 bytes | 82,283,432 bytes (+2.16 MB, +2.7%) |

Checks (amd64; arm64 not built on this branch): `bin/jrt-convert` (414 files, shape check as
above), `bin/j2g --program`, `bin/arbace-go --build` and `--smoke` pass; Clojure's suite on Go
19,506 of 19,506 assertions, no regression against `test/arbace-go-results.edn`; the oracle
against `known-go-amd64.edn`: the only new mismatches besides the three recorded above are the
271 `defclass`/`defclass_corpus` cases that main at `8ace8b1` has too (the Java forms at the
REPL, checked on an executable built from `8ace8b1`: the same 271), not recorded here.

### Amendments (JB)

All accepted by the user 2026-10-10 and folded where they belong (J2G-SPEC §16, "java.util
completed"):

- **JB1 (JRT-SOURCES.md, "The closure as grown") The java.util files**: the list above, as
  `util-sources` beside `added-sources`, each group with its reason. *Accepted 2026-10-10, folded into JRT-SOURCES.md, "The closure as grown".*
- **JB2 (J2G-SPEC §4.6, the JDK's variants) `TreeMap`, `BitSet`, `RandomGenerator`**, as above.
  A replacing member's parameter tags are written as repr/java writes the original's (generic tags
  included: `^{:tag (SortedMap K (? extends V))}`), since the variant finds the member by them. *Accepted 2026-10-10, folded into J2G-SPEC §4.6.*
- **JB3 (J2G-SPEC §7.11, FromFn) An array result is checked against the return type's array
  class**, as `Dyn`'s results are. Before, the adapter checked the result against its own class
  through the generic `jrt.NN`, which Go cannot instantiate on an `any`, and wrote the call
  twice; no functional interface with an array result had been in the world
  (`DualPivotQuicksort`'s private `PartitionOperation` is the first). *Accepted 2026-10-10, folded into J2G-SPEC §7.11.*
- **JB4 (J2G-SPEC §8.4, the fork-join pool) A forked task not yet done runs again.** jrt ran a
  task once (claimed `fjNew` to `fjRunning`); a `CountedCompleter` whose `exec` returned
  without completing and that is forked again (`ArrayPrefixHelpers`' cumulation reforks its
  parent) never ran again, and `parallelPrefix` deadlocked. Forking now runs `exec` whenever
  the task is not done, as the JDK's `doExec`; joining is unchanged. (A change to jrt's
  `forkjoin.ae`, which the java.util.concurrent branch also owns.) *Accepted 2026-10-10, folded into J2G-SPEC §8.4.*
- **JB5 (J2G-SPEC §7.11, lambdas) A lambda whose target is an intersection with marker
  interfaces** (`(lambda (& Comparator Serializable) ...)`, javac's
  `(Comparator<T> & Serializable)`) gets an adapter that implements them, `F_Fn_M1_..._Mn`,
  registered as `F$$Lambda$M1...`. Before, the adapter implemented only `F`, and the cast to
  `Serializable` that javac writes threw `ClassCastException`: `Comparator.comparing`,
  `comparingInt`, `thenComparing`, `Map.Entry.comparingByKey` and the like failed on Go. *Accepted 2026-10-10, folded into J2G-SPEC §7.11.*

## As built: JB1 (2026-12-07, branch `jb1-1207`): the closed world's small gaps

The plan to complete java.base (the user's decision of 2026-12-07: the API complete first, then its behaviour; JB0
measures the whole gap in [JAVA-BASE-SURVEY.md](JAVA-BASE-SURVEY.md), JB2 takes java.time.chrono's calendars, JB3
the module system's types). JB1 takes the public types of java.base's exported packages that were absent from the
closed world (`jdk/forms` and `go/arbace/jrt/manifest.edn` against the packages' public top-level types, measured on
n3), the module-system and preview types left out. (The names JB1-JB5 of 2026-10-10's amendments above are an older
series; this JB1 is the plan of 2026-12-07.)

**Added, jdk26u's files unchanged** (`test/jrt/jrt_sources.ae`'s `jb1-sources`, KIND share; `bin/jrt-convert
update`): java.lang's `BootstrapMethodError`, `ClassCircularityError`, `ClassFormatError` and `MatchException` (both
stand-ins until now, `standin_lang.ae`: a translated class replaces its stand-in, as `NoSuchFieldException`'s),
`EnumConstantNotPresentException`, `IO` (Java 25's console helper, over `StaticProperty.stdinEncoding` and
`IOError`), `NoSuchFieldError`, `UnknownError`, `UnsupportedClassVersionError`, the source annotations `Override`
and `SuppressWarnings`; `java.lang.reflect.InaccessibleObjectException`; java.io's `CharConversionException` (the
Ghidra build's most frequent "not in the closed world", 15 times) and `Serial`; `java.util.RandomAccess` (until now
declared from reflection as a marker interface, `arbace.j2g.model/reflectable-interface?`: now translated);
java.util.spi's `ResourceBundleProvider` and `ResourceBundleControlProvider`; java.net.spi's
`InetAddressResolverProvider`, with `sun.net.ResolverProviderConfiguration` (the one class its sealed
`Configuration` permits), and `URLStreamHandlerProvider`.

**jrt's own Java** (`overlay/jdk/java.base`, each with its header; picked up by `overlay-sources`):

- `java.lang.ClassValue`: jdk26u's keeps its values in `Class.classValueMap`, a field the VM gives every class, with a
  versioned cache; jrt's `Class` is hand-written Go without it. Here each `ClassValue` holds a `ConcurrentHashMap`
  from `Class` to a state, an `Entry` (the value, null among them) or a `RemovalToken` (the removing thread), with a
  lock-free read of a value first and one lock per `ClassValue` for every decision: jdk26u's protocol as its
  specification states it. `get` notes the state, calls `computeValue` outside the lock, and associates the result
  only when the state is unchanged or is a removal by the computing thread itself (a recursive `remove`, a no-op);
  a value associated meanwhile wins and is returned (a recursive `get`'s too); otherwise it computes again; an
  exception associates nothing. Classes are never unloaded in the Go build, so holding the value strongly keeps it
  exactly as long as the JDK would. Alternatives: a field on jrt's Go `Class` (a map per class, as the JDK's) would
  touch the hand-written class and its manifest for no observable gain; jdk26u's file with a variant would keep its
  cache arrays and `ClassValueMap`'s weak entries, all of them about unloading.
- `java.lang.runtime.ObjectMethods` and `SwitchBootstraps`: jdk26u's spin hidden classes (java.lang.classfile,
  `defineHiddenClass`; ObjectMethods for components of non-final types, SwitchBootstraps always) and look up their
  own private methods reflectively; the Go build has neither hidden classes nor private members in a JDK class's
  member table. j2g compiles records' methods and switches statically, so these are reached only when a program calls
  a bootstrap itself (through `MethodHandles.lookup()`). Each generated target is one handle made by
  `jdk.internal.jrt.Invokers.handle(type, body)`, a new method of jrt's `Invokers` whose `Access` `MethodHandles`
  registers over `MethodHandleImpl.adapter` (a handle whose invocation is a Java body over its boxed arguments). The
  bodies do what jdk26u's combinators and generated code do, in their order: equals tests the same object, then the
  instance, then the components from the last to the first, each getter on the first then the second argument, a
  primitive by its wrapper's `equals` (`Float.compare`/`Double.compare` == 0), a reference null-safely; hashCode
  `31 * h + hash` in component order; toString `Name[c=v, ...]`; typeSwitch `Objects.checkIndex(restart, n + 1)`,
  -1 for null, the first matching label from the restart (a Class by `isNotValidPair`, unconditional exactness, a
  primitive class's exactness through `ExactConversionsSupport`, else `isInstance`; a String by `equals`; an Integer
  against a Number's `intValue` or a Character's char), else n; enumSwitch jdk26u's two paths (constants only: null
  -1 before the index check, names compared at restart 0; with a Class label the type switch), its labels checked
  as `EnumDesc.of` checks names. Argument checks and messages are jdk26u's text. Two recorded refusals: a
  typeSwitch label of type `Enum.EnumDesc` cannot occur (jrt's `Enum` is hand-written and has no `EnumDesc`;
  enumSwitch matches by name without it), and the preview labels (Long, Float, Double, Boolean) are refused as on a
  JVM without `--enable-preview`: the Go build runs no preview feature.
- `java.util.spi.AbstractResourceBundleProvider`: jdk26u's loads from the provider's module
  (`Class.forName(Module, String)`, SharedSecrets' `JavaUtilResourceBundleAccess`, `Module.getResourceAsStream`) and
  tries `Bundles.toOtherBundleName`; jrt's `Module` has none of these and jrt's own `ResourceBundle` neither the access
  nor `Bundles`. As for a provider in the unnamed module (whose module's loader is its class's), the class format is
  `Class.forName(name, false, provider's loader)` and the bundle made by its public constructor
  (`ResourceBundleProviderHelper.newResourceBundle`'s rule), the properties format the provider class's resource by
  its absolute name; no other bundle name.

**Left out, proposed:** JBS21: jdk26u's preview APIs, `java.security.PEMDecoder` and `PEMEncoder` (`@PreviewFeature
PEM_API` in 26) and `java.util.concurrent.StructuredTaskScope` and `StructureViolationException`
(`STRUCTURED_CONCURRENCY`), stay outside the world while the Go build runs no preview feature: no program compiled
without `--enable-preview` can name them, and their APIs still change between releases; take them when they leave
preview. JBS22 (behaviour, after the API): the providers these SPIs name are not consulted yet: jrt's
`ResourceBundle.getBundle` asks no `ResourceBundleControlProvider` (jdk26u's `ResourceBundleControlProviderHolder`),
`URL`'s variant finds no `URLStreamHandlerProvider` (`lookupViaProviders` returns null) and `InetAddress`'s variant
loads no `InetAddressResolverProvider`; jrt's `ServiceLoader` (the build's registry) can serve all three. JBS23: the
nested public types of java.base's packages (`Enum.EnumDesc` among them) were not in this measurement, which took
the top-level types; JB0's survey measures them.

**Proof** (`test/java/jls/`, the JLS corpus's own verdict, golden files reviewed in `golden.edn`): `ClassValues`
(compute, cache, remove, null values, recursive remove and get, an exception, a remove by another thread during a
computation, eight threads agreeing), `BaseErrors` (every added error's constructors, messages, causes and
superclasses; a record pattern's MatchException), `BaseTypes` (the annotations' retention and targets and their
absence at run time, RandomAccess's implementations, IO's print and println), `RuntimeBootstraps` (ObjectMethods'
three bootstraps as call sites and handles, getter order, checks; typeSwitch and enumSwitch with restarts, null,
primitive labels, checks), `SpiProviders` (ServiceLoader finding no provider of the four SPIs; a provider of each
made and used directly; AbstractResourceBundleProvider's formats). Recorded on jdk26u's JDK (t08759-t08761, t08763; RuntimeBootstraps t09162, recorded again at the merge into window-1210, its first id t08762 being JB5Own's). The
overlays were first run on the JDK itself, patched into java.base over a JDK-side `Invokers.handle`: the same output
for all five programs. Finding one provider through `ServiceLoader` cannot be expressed in this corpus (a jls program
has no `META-INF/services` resource; jrt's registry is the build's); `test/programs/` can (JBS24).

**Checks so far:** `bin/jrt-convert update` (4047 files, 0 failures; 24 forms added); `bin/jrt-convert vet --classes`
of the new and changed classes, 0 refused; j2g's analysis of the five programs (`bin/java-check --analyze-only`), 0
refused. The interpreted and compiled runs need an executable of this world (`bin/arbace-go --gate-build`): pending.

## As built: JB2, java.time.chrono's non-ISO calendars (branch `jb2-1207`, 2026-12-07)

The plan to complete java.base (the user's decision of 2026-12-07: API complete first, then behaviour), its
milestone JB2. (Not the amendment JB2 of 2026-10-10 above, `TreeMap`'s variants: the plan's milestones reuse the
letters.) The twelve public types of `java.time.chrono` the Go build lacked are in: `HijrahChronology`,
`HijrahDate`, `HijrahEra`, `JapaneseChronology`, `JapaneseDate`, `JapaneseEra`, `MinguoChronology`,
`MinguoDate`, `MinguoEra`, `ThaiBuddhistChronology`, `ThaiBuddhistDate`, `ThaiBuddhistEra`.

- **The closure**: `test/jrt/jrt_sources.ae`'s `time-sources` names the twelve files (jdk26u at baf63fb,
  `src/java.base/share/classes/java/time/chrono/`); `sun.util.calendar.LocalGregorianCalendar` (the Japanese
  eras, `CalendarSystem.forName("japanese")`) was in since queue 543, with `JapaneseImperialCalendar` and
  `BuddhistCalendar`.
- **The registry**: the variant `overlay/jdk/variants/AbstractChronology.ae` (ISO alone, no `ServiceLoader`) is
  gone: jdk26u's `initCache` registers the four built-in chronologies, then a program's providers through jrt's
  closed-world `ServiceLoader` (the overlay, J2G-SPEC §4.1, "Roots from a program's metadata"), then ISO;
  `Chronology.of` and `getAvailableChronologies` keep their `ServiceLoader` lookups, `ofLocale` the `ca` extension.
- **The Hijrah configuration**: `bin/jrt-convert`'s data step copies
  `java/time/chrono/hijrah-config-Hijrah-umalqura_islamic-umalqura.properties` into `jdk/data` as the JDK build
  copies the resource; `HijrahChronology` reads it by `getResourceAsStream` (j2g's `Class.getResourceAsStream`
  over the embedded data). Its `CONF_PATH` (`${java.home}/conf/chronology`, a deployment's extra Hijrah variants)
  is jdk26u's: on the Go build there is none.
- **The calendar data**: the era and month names, the localized patterns and the calendars' display names come
  from the CLDR bundles through jrt's `CalendarDataUtility` (its `japanese.`, `roc.`, `buddhist.` and `islamic.`
  keys were transcribed already). `text-locales` gains `th` and `ar-SA` (the Thai Buddhist and Hijrah calendars'
  locales: `FormatData_th`, `TimeZoneNames_th`, `CurrencyNames_th`, `LocaleNames_th`, `CollationData_th`,
  `FormatData_ar_SA`, `LocaleNames_ar_SA`); ja's and zh-Hant's bundles were in. This widens CDR1's list (the user's
  of 2026-11-05) by two locales: the main session's to keep or revert.
- **The conversion**: `bin/jrt-convert update` (javac's tool `javac-9ca3867c019561db2d88`, `REPR_JAVA_STALE_OK=1`;
  4285 s under the heavy lock at 14 GiB): 4042 Java files, 0 failed, 0 javac errors, 7921 javac classes; against
  the committed forms 19 added (the twelve classes and the seven locale bundles), 6 changed (`java/time/chrono.ae`,
  the locale packages, `LocaleDataIndex`, and `jdk/internal/access.ae`, whose load order the last commit's
  `predict` left unsorted), 0 removed; 134 data files (+1). The provenance's reader hash is the checkout's again.
  `update` runs every step `verify` runs and wrote `jdk/` from that run, so `verify` gives the committed tree.
- **j2g**: `bin/j2g --analyze-only --jdk jdk/forms` (the gate executable `5a068f151ea3` as the tools' host, two
  jobs): 4042 files, 7823 classes, 0 analysis failures, no refused method.
- **The proof**: a new corpus of `bin/java-check`, `:jb` (`test/java/jb/`, `:root :checkout`; Arbace's own
  programs of java.base's API, each judged by the JDK's recorded stdout, no golden file), its first five programs
  recorded on jdk26u's JDK (`--record-ref --only test/java/jb/`: t09152-t09156, all pass on the JDK; the branch's t08759-t08763 were JB1's and JB5Own's, recorded again at the merge into window-1210):
  `JapaneseChrono` (ISO round trips at every era boundary from Meiji 6 to Reiwa, fields and ranges, plus/minus/
  until, periods, the errors of dates outside an era or before Meiji 6), `HijrahChrono` (Umm al-Qura: ISO round
  trips, month lengths, the range limits AH 1300-1600 and their errors), `MinguoThaiChrono` (both eras either
  side of year 1), `ChronoLookup` (`Chronology.of` by id and calendar type, `ofLocale`, `getAvailableChronologies`,
  `ChronoLocalDate.from`, each chronology's dates of the others) and `ChronoFormat` (`DateTimeFormatter`'s
  localized styles, era names in three styles, patterns and parsing back, in ja_JP_JP, th_TH, ar_SA, zh_TW and
  en_US; non-ASCII printed as `\uXXXX` escapes so that stdout's encoding does not matter).
- **jtreg**: jdk26u's tests of these calendars are TestNG or JUnit (`test/jdk/java/time`'s tck and test trees,
  `java/util/Calendar/JapaneseLenientEraTest`): JB6's. The conformance corpus's plain java/time tests are four,
  all `:jdk :skip`; the java/util/Calendar ones that touch the Japanese calendar (`Bug6448234`, `BuilderTest`,
  `ZoneOffsets`, `CalendarTypeTest`, `JavatimeTest`) are the regression set.

## As built: JB3, the module system's public API (branch `jb3-1207`, 2026-12-07)

The plan to complete java.base (the user, 2026-12-07: the API complete first, then the behaviour), its third part:
`java.lang.module`'s nine public types (`Configuration`, `FindException`, `InvalidModuleDescriptorException`,
`ModuleDescriptor` with its `Builder`, `Requires`, `Exports`, `Opens`, `Provides` and `Version`, `ModuleFinder`,
`ModuleReader`, `ModuleReference`, `ResolutionException`, `ResolvedModule`), `ModuleLayer` with its `Controller`,
`LayerInstantiationException`, and what `java.lang.Module`'s public members lacked for them. Ghidra's build named
`ModuleLayer`, `ModuleDescriptor` and `ModuleFinder` (`.tmp/night/g5-1206/report-build2.edn`'s `:unavailable`, `:missing`).

**JBS30 (the scope, recommended and built): a read-only module system over the program's image.** jdk26u's own Java,
translated, as everywhere in jrt: `test/jrt/jrt_sources.ae`'s `module-sources` adds `java/lang/module/*` (with the
package-private `Resolver`, the JDK's resolver itself), `java/lang/ModuleLayer.java`, `LayerInstantiationException`,
`jdk/internal/access/JavaLangModuleAccess` (an access interface of `arbace.j2g.model/serial-accessors`, set by
`ModuleDescriptor`'s initializer) and of `jdk.internal.module` `Checks`, `ClassFileConstants`, `ModuleInfo` (the
`module-info.class` reader), `ModuleHashes`, `ModuleResolution`, `ModuleTarget`, `ModuleReferenceImpl`,
`ModuleReferences`, `ModulePath` (the module path: directories, exploded modules, modular and automatic jars),
`ModulePatcher` and `Resources`, with `jdk.internal.jmod.JmodFile` (a module path's `.jmod` files) and
`jdk.internal.loader.Resource`, which they name. What they ask of the JVM goes through four derived overlays
(`test/jrt/derive.ae`'s `module-derivations`, each jdk26u's file with asserted replacements) and jrt's own Java
`jdk.internal.jrt.ModuleSupport` (`overlay/jdk/java.base`):

- `ModuleLayer`: a layer's modules are defined by `ModuleSupport.defineModules` (jdk26u's `Module.defineModules`, its
  rules transcribed: a module's layer, descriptor, reads, exported and open packages, qualified ones by the layer's and
  its parents' modules; the VM's calls dropped), `boot()` is `ModuleSupport.bootLayer()`, the controller's
  `addReads`/`addExports`/`addOpens` are `ModuleSupport`'s (Module's reflective reads and exports), `enableNativeAccess`
  checks the layer alone; the services catalog and the layers by class loader (the JDK's `ServiceLoader`'s; jrt's is the
  closed world's) are cut.
- `ModuleFinder.ofSystem()` is `ModuleSupport.systemFinder()`: the image's 68 modules, each module's `module-info.class`
  as the image holds it (the platform's of `jdk/javac/platform.sha256`; java.base's without the `ModuleHashes` jlink
  records, the same descriptor), embedded by `bin/jrt-convert`'s generate step as resource data,
  `jdk/data/jdk/internal/jrt/modules/MODULE/module-info.class` and the list `modules.txt`, read by `ModuleInfo.read` into
  `ModuleReferenceImpl`s at `jrt:/NAME` as `SystemModuleFinders.ofModuleInfos` makes them (their targets, hashes and
  resolution attributes kept: `jdk.incubator.vector` is not resolved by default).
- `ModuleInfo`: `jdk.internal.misc.VM` is not in the Go build, so its version check is VM's transcribed.
- `ModulePath`: `jdk.internal.perf`'s two counters dropped.
- **The boot layer**, made on first use: the modules ModuleBootstrap resolves for a program on the class path,
  `DefaultRoots.compute`'s roots over the system modules, the configuration resolved and bound
  (`Configuration.resolveAndBind`), then `ModuleLayer.empty().defineModules`: 60 modules, as the JDK's (`java.se`, the
  incubator, Graal's, JVMCI's, `jdk.hotspot.agent`, `jdk.crypto.ec` and `jdk.jcmd` left out by the same rules). Its
  modules are jrt's own `Module` instances (`ModuleSupport`'s natives in `go/arbace/jrt/module.ae`: `module0` answers
  java.base and module_table.ae's modules, Class.getModule's, else makes one once by name), so
  `ModuleLayer.boot().findModule("java.base").get() == Object.class.getModule()` and `java.sql.Connection`'s module is
  the layer's. Their class loaders are ModuleLoaderMap's (the build's generated lists, `bootModules`,
  `platformModules`), now module_table.ae's too: Class.getModule's named modules change loader where the old rule
  guessed (java.management, java.naming, java.logging, ... the bootstrap loader; java.net.http, jdk.httpserver,
  jdk.zipfs, ... the platform loader), as the JDK's.
- **`java.lang.Module`'s members**: jrt's `Module` is hand-written Go and cannot name `ModuleDescriptor` or
  `ModuleLayer`, so j2g writes `getDescriptor`, `getLayer`, `canRead`, `isExported(pn)`, `isExported(pn, other)`,
  `isOpen(pn)` and `isOpen(pn, other)` (`arbace.j2g.out/module-support-methods`, the scan's methods in `arbace.j2g.main`,
  their roots), each a call of `ModuleSupport` (jdk26u's `Module` bodies, the receiver a parameter: the unnamed module
  exports and opens everything and reads every module, a named module by its descriptor's exports and opens, its reads by
  the configuration's), with their entries in Module's member table for the interpreter (and `getPackages`,
  `getResourceAsStream`); `getPackages` of a named module is its descriptor's packages.

**By design (JBS31): Arbace loads no bytecode.** `defineModulesWithOneLoader` and `defineModulesWithManyLoaders` define the
layer's modules (their names, descriptors, reads, exports, the layer's queries all as the JDK's) to class loaders that load
nothing of their own (`ModuleSupport.oneLoader`, `manyLoaders`, in place of `jdk.internal.loader.Loader` and
`LoaderPool`; one loader's duplicate package still a `LayerInstantiationException`, its remote packages not computed): a
class of such a module is not found. A system module's reader holds its `module-info.class` alone (the closed world has no
class files nor the modules' resources by module). `Module.getResourceAsStream`'s encapsulation (a resource of a
package not open to the caller is not found) needs the caller's module, which the closed world does not know (no
`Reflection.getCallerClass`): every caller is treated as the module itself, as before. `Module.addExports`, `addOpens`
and `addReads` stay jrt's no-ops (caller-sensitive; nothing is encapsulated in the closed world); a controller's do
change the answers.

## Decisions for the user

- Whether `doc/go/java-base-coverage.edn` is regenerated in the freeze's checklist (it needs
  j2g's output: `bin/arbace-go --build`, then `bin/jrt-coverage`), or kept as this measurement.
  Decided since: regenerated at the freeze (step 8; [AGENDA.md](../AGENDA.md)), with this
  document's tables.
