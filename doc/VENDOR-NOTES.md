# Vendoring `clojure/` as `arbace/`, and self-hosting (agenda step 4)

> Since the freeze (2026-10-08) main no longer holds `clojure/`, `bin/vendor-arbace`,
> `bin/vendor-spec`, `doc/MODERN-COMPILER.md` or `doc/FREEZE.md`; where this file names them,
> they are on the branch [`arbace-for-java-26`](https://github.com/arbace/arbace-2026/tree/arbace-for-java-26).
>
> Since 2026-10-11 Arbace's sources are `.ae` files (hand change 19). The layout, the bootstrap
> and spec's sections below name the current files; the derivation and the records of hand
> changes 1 to 18 name them as they were then, `.clj`. (2026-10-15: the layout's rows marked "on
> the branch `arbace-for-java-26` only" left main with the JVM in S4; the bootstrap's section is
> that branch's, as the next note says.)
>
> Since standalone S4 (2026-10-12; doc/STANDALONE-NOTES.md, "S4: the JVM removed") main builds
> no JVM Arbace: the three-stage bootstrap (`bin/build-arbace`), the jar and its AOT cache, the
> runtime image, Clojure's suite on stages 1 and 2, the binary seed (`seed/arbace-seed.jar`),
> ASM and the bytecode back ends are on the branch `arbace-for-java-26`; the sections below that
> describe them ("The bootstrap", "Compiled namespaces, the jar and the AOT cache", "The runtime
> image", "Clojure's test suite on stages 1 and 2", "The binary seed") are the record of that
> path. Main's bootstrap starts from the Go-source seed `seed/arbace-seed-go.tar.xz` (hand change
> 23).
>
> Since 2026-10-12 (standalone S4, doc/STANDALONE-NOTES.md, "S4: the JVM removed") main holds no
> JVM back end: ASM (`arbace/asm.ae`, `arbace/asm/`), the bytecode emitters of
> `arbace/lang/Compiler.ae` (the `emit*` methods, the class generation of `ObjExpr`,
> `SourceDebugExtensionAttribute`, the ASM-typed fields and constants), `arbace/lang/Compile.ae`,
> `arbace/lang/DynamicClassLoader.ae`, `arbace/lang/Intrinsics.ae`, and the Java forms
> compiler's back end (`arbace/classes/emit.ae`, `compiler.ae`, `shape.ae`, `verify.ae`,
> `build.ae`, `boot.ae`) are on the branch `arbace-for-java-26` only; `arbace/genclass.ae`,
> `arbace/core_proxy.ae`, `arbace/reflect/java.ae`, `arbace/main.ae` and `arbace/core/server.ae`
> are the Go build's variants now. Where the sections below (the bootstrap, hand changes 7, 11,
> 14, 16, ..., the binary seed) describe them, they describe that branch.
>
> Since 2026-10-17, c2a is repr/clojure (`arbace.c2a.*` is `arbace.repr.clojure(.*)`,
> `bin/c2a` `bin/repr-clojure read`, `bin/c2a-check` `bin/repr-clojure check`, `test/c2a/`
> `test/repr/clojure/`, `doc/C2A.md` `doc/REPR-CLOJURE.md`) and the back end `arbace.aot` is c2j
> (`arbace/aot/` `arbace/c2j/`, its marks `:aot/*` `:c2j/*`, `test/aot/` `test/c2j/`); "AOT"
> stays the compiled pipeline's name (`ARBACE_AOT`, the packages `aot_arbace_*`, the tree `aot/`;
> doc/NAMING-SURVEY.md, "The second rename as built").

The frozen baseline `clojure/` is vendored under `arbace/`, renamed `clojure.*` → `arbace.*`, all
of it `.clj`: the Java files as Java forms (doc/classes/SPEC.md), Clojure's own `.clj` renamed.
The vendored tree is the source of truth from now on and is maintained by hand; how it was
derived is recorded below and can be replayed with `bin/vendor-arbace` on the branch
`arbace-for-java-26` (main, without `clojure/` since the freeze, no longer has it). The bootstrap of SPEC
§9.6 works: stage 0 compiles it into stage 1, stage 1 into stage 2, stage 2 into stage 3, and
stage 1, 2 and 3 are byte-identical. Clojure's test suite gives the baseline's result on stage 1
and stage 2, and, since spec was vendored too (below, "Spec"), passes in full.

## Layout

| path | what |
|---|---|
| `arbace/*.ae`, `arbace/{core,java,pprint,reflect,test}/**.ae` | Clojure's namespaces, renamed: `arbace.core` (with `core_print.ae` and the other files it loads), `arbace.main`, `arbace.pprint`, `arbace.java.io`, ... (`arbace/repl/` and `arbace/tools/` on the branch `arbace-for-java-26` only since S4, hand change 23; among `arbace/*.ae` also Arbace's own `box.ae`, `tls.ae`, `http.ae`, doc/ARBACE.md) |
| `arbace/lang.ae`, `arbace/lang/*.ae` | namespace `arbace.lang` (Java package `clojure.lang`), one file per Java file: `RT.ae`, `Compiler.ae`, ... |
| `arbace/asm.ae`, `arbace/asm/**.ae` | `arbace.asm`, `arbace.asm.commons`, `arbace.asm.signature` (ASM, BSD 3-Clause); on the branch `arbace-for-java-26` only since 2026-10-12 |
| `arbace/java/api.ae`, `arbace/java/api/Clojure.ae` | `arbace.java.api` |
| `arbace/lang/Main.ae` | the class `arbace.lang.Main`, Clojure's main class `clojure.main` (`clojure/main.java`); vendored as `arbace.main` in `arbace/main_class.clj` with the package file `arbace.clj`, moved after vendoring (below) |
| `arbace/classes/`, `arbace/repr/java/` (then `arbace/j2c/`, from 2026-10-11 `arbace/j2a/`) | the tools (javalisp, `arbace/javalisp/`, was dropped later), unchanged in place; no vendored name clashes with them. Later tools there: `arbace/repr/go/`, `arbace/j2g/`, `arbace/repr/clojure/` (the renaming rules below, now repr/clojure's, doc/REPR-CLOJURE.md) |
| `doc/ARBACE.md` (was `arbace/README.md`) | what `arbace/` holds and its origin (licenses: `LICENSE.md`) |
| `bin/vendor-arbace` | replays the derivation into `.tmp/vendor/` (never into `arbace/`) and checks it; on the branch `arbace-for-java-26` only |
| `arbace/spec/**.ae`, `arbace/core/specs/alpha.ae` | spec.alpha and core.specs.alpha, vendored later and renamed alike (below, "Spec") |
| `bin/vendor-spec` | replays the vendoring of spec into `.tmp/vendor-spec/`; on the branch `arbace-for-java-26` only |
| `test/arbace-results.edn` | the suite's reference for Arbace's stages (`test/baseline-results.edn` is the frozen baseline's); on the branch `arbace-for-java-26` only since 2026-10-12; main's is the Go build's, `test/arbace-go-results.edn` |
| `seed/arbace-seed.jar`, `seed/arbace-seed.jar.sha256`, `bin/seed` | the binary seed, stage 0 of the bootstrap since 2026-10-08, and its pinned SHA-256 (below, "The binary seed"); the jar on the branch `arbace-for-java-26` only since 2026-10-12: main's seed is `seed/arbace-seed-go.tar.xz`, `bin/seed` its tool (hand change 23) |
| `bin/build-arbace` | builds stages 1 to 3 into `target/` and checks the fixpoint; `--suite` runs the test suite on stages 1 and 2; on the branch `arbace-for-java-26` only since 2026-10-12 |
| `target/stage1`, `target/stage2`, `target/stage3` | build output (gitignored, `/target/`): each stage's classes, those of the Java forms under `arbace/` and the stage's AOT-compiled namespaces (below, "Compiled namespaces"; 5,756 classes per stage on 2026-10-08, the seed's); on the branch `arbace-for-java-26` only since 2026-10-12 |

`clojure/version.properties` is not vendored (below). Nothing under `clojure/` changed.

The class-form files of a package are ordinary `.ae` files on the class path; the Clojure
runtime never loads them (it loads `arbace/core.ae` and the other namespaces), only the class
forms compiler reads them, as sources (SPEC §9.2).

## How it was produced

On 2026-10-07, on the `vendor` branch from `7229dd9`, with the converter `arbace.j2c` of that
commit (unchanged since) and JDK 26.0.2.1. Inputs: `clojure/` as tracked (Clojure
`98d735fab02f337cee654cb0629bddc09883a75a` and ASM `0460f74ba64230e5b846967c81a52628b5dd0596` as
seeded, with the two seed fixes of the journal). `bin/vendor-arbace` replays exactly these steps:

1. `bin/j2c -m arbace.j2c.main convert --rename clojure=arbace OUT/converted . clojure`: the 183
   Java files, all classes, packages and namespaces renamed by the converter (189 files: one per
   Java file plus the package namespaces).
2. `java -cp . clojure.main -m arbace.j2c.rename vendor OUT/converted . OUT/tree`
   (`arbace/j2c/rename.clj`, new):
   - converted files: the converter's first line (an absolute path and "regenerate rather than
     edit") is replaced by the Java file's leading comment block (its license notice, as `;;`
     lines, verbatim) and a line naming the Java file, the Clojure revision and the tools; the
     rest is renamed by the rules below (what is left of `clojure` in it are string literals);
   - `clojure/**/*.clj` (48 files): path and text renamed by the same rules, then two hand edits
     (each checked to apply exactly once): the `version.properties` fold and the server
     property prefix (below).
3. Copied into the worktree: `cp -r OUT/tree/* .` (giving `arbace.clj`, since removed, and the
   vendored files under `arbace/`).

Check (step 3 of `bin/vendor-arbace`): the Java of `clojure/` renamed by the same rules (plus
`package clojure;` → `package arbace;` in `main.java`, a single-segment package the rules leave
alone) and compiled by javac gives 812 classes; the vendored Java forms compiled at stage 0 give
812 classes of the same names, all with javac's class shapes (SPEC §3: flags, signatures,
attributes, members, symbolic content of code). Since the strings of the renamed Java are what the
rules make of the original strings, this also checks that the converted files' strings are renamed
as the Java would be. `diff -r .tmp/vendor/tree/arbace arbace` showed only the tools and the
README (now `doc/ARBACE.md`); since then the hand changes below differ too.

## What is renamed

(Since 2026-10-11 these rules are repr/clojure's rule `:rename`, `arbace.repr.clojure.rename/rename`, unchanged;
repr/clojure, the Clojure → Arbace translator, adds the rules the dialect divergences below call for:
doc/REPR-CLOJURE.md.)

One function, `arbace.j2c.rename/rename`, a textual rewrite of `clojure` to `arbace` where it
starts one of the names below. It is used for the vendored sources and for the renamed copy of
the test suite and its libraries (below), so both sides agree. Names count written dotted
(`clojure.lang.RT`), as paths (`clojure/lang/RT`, `clojure/core.clj`), in descriptors
(`Lclojure/lang/Var;`), array names (`[Lclojure.lang.Var;`), regex literals (`clojure\.lang\.`),
qualified symbols and keywords (`clojure.core/map`, `:clojure.core/x`), munged class names
(`clojure.core$map`, `clojure/core__init`) and `-D` options.

Renamed:

1. **Java packages**, with whatever follows: `clojure.lang`, `clojure.asm` (and `.commons`,
   `.signature`), `clojure.java.api`; and the class `clojure.main`. In code (by the converter's
   `--rename`) and in strings: class names for `Class.forName` and printing, internal names and
   descriptors in `Compiler` (`"clojure/lang/RestFn"`, `"(Ljava/lang/String;)Lclojure/lang/Keyword;"`),
   the method strings of `Intrinsics` (`"public static long clojure.lang.Numbers.add(long,long)"`,
   which must match `Method.toString()`).
2. **The vendored namespaces**, exactly: `clojure.core`, `.core.protocols`, `.core.reducers`,
   `.core.server`, `.data`, `.datafy`, `.edn`, `.inspector`, `.instant`, `.java.basis`,
   `.java.basis.impl`, `.java.browse`, `.java.browse-ui`, `.java.io`, `.java.javadoc`,
   `.java.process`, `.java.shell`, `.main`, `.math`, `.pprint`, `.reflect`, `.repl`,
   `.repl.deps`, `.set`, `.stacktrace`, `.string`, `.template`, `.test`, `.test.junit`,
   `.test.tap`, `.tools.deps.interop`, `.uuid`, `.walk`, `.xml`, `.zip`, the files loaded into
   them (`core_print`, `core_proxy`, `core_deftype`, `genclass`, `gvec`, `pprint/cl_format`, ...,
   `reflect/java`), and classes defined in their packages (`clojure.core.VecNode`,
   `clojure.core.protocols.InternalReduce`). As symbols, keywords, strings (`RT.var("clojure.core",
   ...)`, `"clojure.core"` in `Compiler`, `main.clj`'s list of core namespaces, `pprint`'s
   dispatch) and resource paths (`RT.load("clojure/core")`).
3. **The keyword namespace `clojure.error`** (`:clojure.error/phase` and the rest, in `Compiler`,
   `main.clj`, `repl.clj`).
4. **System properties**: `clojure.compile.path`, `clojure.compile.warn-on-reflection`,
   `clojure.compile.unchecked-math`, `clojure.compiler.*` (`direct-linking`, `elide-meta`,
   `disable-locals-clearing`; `Compiler` reads them by the prefix `"clojure.compiler."`),
   `clojure.read.eval`, `clojure.main.report`, `clojure.server.*` (socket servers; `server.clj`
   compares the first segment to `"clojure"`, a hand edit), `clojure.basis`. So
   `-Darbace.compiler.direct-linking=true`, `-Darbace.compile.path=...`.
5. `clojure.jar` in `main.clj`'s usage text (`java -cp arbace.jar arbace.main ...`, now
   `arbace.lang.Main`).

Left alone (with the reason):

- Names of other libraries: `clojure.spec.alpha` (and `.gen.alpha`, `.test.alpha`,
  `:clojure.spec.alpha/problems`, `RT.load("clojure/spec/alpha")` in `Compiler`'s macro check,
  the property `clojure.spec.check-asserts`), `clojure.core.specs.alpha`, `clojure.tools.deps`
  (functions of the CLI's tools.deps that `repl.deps` asks the CLI to run), `:clojure.exec/*`
  (the CLI's `-X`/`-T` protocol), `"clojure"` (the CLI command `tools.deps.interop` runs),
  `~/.clojure/deps.edn`; in the test libraries `clojure.test.check`, `clojure.test.generative`,
  `clojure.tools.namespace`, `clojure.tools.reader`, `clojure.data.generators`,
  `clojure.java.classpath`. Spec is stubbed out in the baseline already (it has since been
  vendored and renamed as well: below, "Spec"); the others are not part of Clojure.
- Identifiers that merely contain the word: `clojure-version`, `*clojure-version*`,
  `refer-clojure`/`:refer-clojure`, `clojure-fn?` (locals), `CLOJURE_NS` and other Java
  constants, the generated proxy field `__clojureFnMap`, the thread names
  `clojure-agent-send-pool-%d`/`clojure-agent-send-off-pool-%d`, the temp file prefix
  `clojure-` of `main.clj`'s error reports. Renaming them would change Clojure's API or nothing
  that names a package or namespace.
- Prose and URLs: "Clojure", `clojure.org`, `code.google.com/p/clojure`, comments with old paths
  (`/Users/rich/dev/clojure/src/zip.clj`), `clojure.contrib` examples, `(require '(clojure zip
  [set :as s]))` in `require`'s docstring (a prefix list the rules cannot see), "Cannot remove
  clojure namespace" (`Namespace`), `clojure/replace` in `walk.clj`'s docstrings.
- The license notices and the "rich Mar 25, 2006" comments at the head of converted files are
  the Java files' own text, verbatim (one says "placed under clojure.lang namespace").

## Hand edits

1. `arbace/core.clj`, the version: `*clojure-version*` was built from the resource
   `clojure/version.properties`; the value is folded in as a literal
   (`version-string "1.13.0-master-SNAPSHOT"`) and the parsing kept, so `*clojure-version*` and
   `(clojure-version)` are unchanged. Dropping the machinery was the alternative; the test suite
   and tools use `*clojure-version*`, so it stays. The REPL banner reads
   `Clojure 1.13.0-master-SNAPSHOT` (until hand change 20: `Arbace <describe> (<commit>)`).
2. `arbace/core/server.clj`: `(= k1 "clojure")` → `(= k1 "arbace")`, the prefix of the
   `arbace.server.*` properties.

## The bootstrap

(The JVM's, until standalone S4; on the branch `arbace-for-java-26` since. Main's bootstrap:
doc/STANDALONE-NOTES.md, "S4: the JVM removed".)

`bin/build-arbace` (about 1.5 minutes):

(As built until the freeze. Since 2026-10-08 stage 0 is the binary seed, not the frozen
`clojure/`: below, "The binary seed".)

- **Stage 0 → stage 1.** The frozen `clojure/` loads `arbace.classes` through
  `arbace.classes.boot` and runs `arbace.classes.build` over the packages (`arbace` until the
  main class moved, below), `arbace/lang`, `arbace/asm`, `arbace/asm/commons`,
  `arbace/asm/signature`, `arbace/java/api`: 183 files → 812 classes in `target/stage1` (20 s).
  Every class those files declare is entered from its source (SPEC §9.2): none exists at
  stage 0.
- **Stage 1** is `target/stage1` plus the `.ae` sources: `java -cp target/stage1:. arbace.lang.Main`
  starts a REPL (`Clojure 1.13.0-master-SNAPSHOT`, `(class [])` is
  `arbace.lang.PersistentVector`, `#'arbace.core/map`); `arbace.lang.RT` loads `arbace/core.ae`
  with `arbace.lang.Compiler`. With `-verbose:class` no `clojure.*` class is loaded.
- **Stage 1 → stage 2.** `java -cp target/stage1:. arbace.lang.Main -e "(require 'arbace.classes.boot)
  (arbace.classes.build/-main ...)"`: the compiler, plain Clojure, is compiled by
  `arbace.lang.Compiler` against `arbace.core`, `arbace.string`, `arbace.lang` and `arbace.asm`,
  and compiles the same files into `target/stage2`.
- **Stage 2 → stage 3** likewise; `target/stage3` must equal `target/stage2` byte for byte.

Result (2026-10-07): stage 1, stage 2 and stage 3 are byte-identical, all 812 classes. Stage 1
already equals stage 2: the compiler is deterministic, and every stage sees the same class
environment (below), so the runtime it runs on does not show in its output. There was no
nondeterminism to fix.

Running a stage: `java -cp target/stageN:. arbace.lang.Main` (any `arbace.main` option, e.g. `-e`,
`-m`, a script). The class path needs the repository root for the `.ae` sources.

### Compiled namespaces, the jar and the AOT cache (2026-10-07)

The first recommendation of `doc/MODERN-COMPILER.md` (§1, §3.1, §4.15), in `bin/build-arbace`:

- **Each stage holds its namespaces AOT-compiled by its own runtime.** After a stage's class
  forms are built, one `arbace.lang.Compile` run on `-cp target/stageN:.` with
  `-Darbace.compile.path=target/stageN -Darbace.compiler.direct-linking=true` compiles, in
  order, the 35 namespaces of upstream `build.xml`'s `compile-clojure` (renamed; the list
  `bin/clojure-tests` also uses: `arbace.core` ... `arbace.repl.deps`), then
  `arbace.classes.boot` (the Java forms compiler). Direct linking, as Clojure's release jar.
  4,276 classes per stage (2,941 of them the 35 namespaces, 1,335 `arbace.classes`), in about
  6 s. `arbace.j2c` stays source (a stage-0 tool, run by the frozen `clojure/`; since 2026-10-08
  on `target/stage2`); the package
  files `arbace/lang.ae`, `arbace/asm.ae`, `arbace/java/api.ae` are not namespaces to compile
  (they load the Java forms). The next stage is built by these classes.
- **The fixpoint covers them**: stages 1, 2 and 3 are byte-identical, 5,091 classes each (815
  class-form classes, 4,276 namespace classes). No further nondeterminism had to be fixed:
  the two fixes made for `arbace.classes` (`LocalBinding.hashCode`, sorted proxy
  constructors, "After vendoring" item 5) were enough, and three runs of the compile into fresh
  directories gave identical bytes. Gensym and fn-class numbers (`RT.nextID`) depend only on
  the load order, which is the same in every stage: each compile starts from a stage without
  namespace classes, so `arbace.core` loads from source first in all of them.
- **`target/arbace.jar`**: stage 2's classes plus every `arbace/**/*.ae` (what
  `-cp target/stage2:.` gives), manifest `Main-Class: arbace.lang.Main`. It is reproducible: the
  build makes the jar of stage 3 too and requires the two to be equal byte for byte. Entries in
  byte order, no directory entries, a fixed manifest written as a file (`jar --no-manifest`),
  times fixed through the files' mtimes in a staging copy under `TZ=UTC`: sources at
  2000-01-01T00:00:00Z and classes ten seconds later. They must differ: `RT.load` takes a
  namespace's `__init` class only when it is strictly newer than its source, and `jar --date`
  gives every entry the same time (with it all namespaces loaded from source).
- **`target/arbace.aot`**: a JDK AOT cache (JEP 483, 514; 36 MB at first, 39.4 MB on
  2026-10-08), made by a training run `bin/arbace-j --aot-train < test/aot-training.ae`
  (`-XX:AOTCacheOutput`, one step): a REPL session requiring the common libraries, a
  `defclass`, deftype/defrecord/protocols, `arbace.test`, futures, `pmap`, agents, `doc` and
  `source`. The cache refuses directories on the
  class path at creation, hence the jar. It is tied to the JDK build, the jar (path, size, mtime)
  and the JVM options (e.g. compact headers), so every build remakes it; it is not compared
  between stages (it is not reproducible and holds nothing of Arbace's own making).
  Since 2026-10-08 it holds no method profiles: the training run passes
  `-XX:-AOTRecordTraining`. With the profiles (JEP 515) the JIT trusted those of the short
  training session, and long hot loops (`into` with a transducer, `conj!`) ran 15-30% slower;
  without them a short REPL session warms up about 40 ms slower, and startup is unchanged.
- **`bin/arbace`** (since 2026-10-10 `bin/arbace-j`, which also runs the interactive REPL
  under rlwrap) runs `arbace.lang.Main` from the jar with `-XX:+UseCompactObjectHeaders`
  (JEP 519; also used for the training run, since the cache must match), and with
  `-XX:AOTCache=target/arbace.aot` when the cache is newer than the jar (since 2026-10-10:
  not older than it, as an installed copy may give every file the same mtime). If the JVM rejects the
  cache (another JDK, other options) it runs without it; the launcher turns the JVM's `aot` and
  `cds` logging off, which would otherwise print the rejection on stdout. `ARBACE_CLASSPATH` is
  appended to the class path (the cache allows appending), `ARBACE_JAVA_OPTS` adds JVM options,
  `ARBACE_AOT=off` skips the cache, `ARBACE_JAR` names another jar.
- **The verifier** (added later the same day): `bin/build-arbace` runs
  `arbace.classes.verify` (the JDK's `ClassFile/verify`, see `doc/classes/COMPILER-NOTES.md`)
  on stages 1 and 2 with the stage's own runtime, and fails on any verify error or a class
  whose major version is not the running JDK's. `test/native/verify_test.ae` verifies the
  classes of a sample namespace compiled at run time (fns, `case`, `letfn`, `try`, deftype,
  defrecord, protocols, `reify`, `proxy`, `gen-class`, `gen-interface`, a multimethod, a
  `defclass`: 50 classes) and checks that a broken class is rejected.
- **The suite** (`bin/build-arbace --suite`) runs against the stages' own compiled namespaces,
  as upstream's runs against its build: `bin/clojure-tests` got `CLOJURE_TESTS_PRECOMPILED=1`,
  which skips its step 3 (compiling the namespaces into the run's `classes/`). Result on stages
  1 and 2: 83 namespaces, 809 tests, 20,718 / 20,750 assertions, test.generative 27 / 27, no
  regressions (before spec was vendored; below, "Spec").

Measured on 2026-10-07 (JDK 26.0.2.1, 64 cores shared with other agents, load average 2 to 7
during the runs; hyperfine, 3 warmups, 20 runs; noise about ±5 %):

| `-e 1` launch | mean | min |
|---|---:|---:|
| stage from sources (before: `-cp target/stage2:.`, no namespace classes) | 2.14 s | 2.04 s |
| `-cp target/stage2:.` with the compiled namespaces | 0.48 s | 0.46 s |
| `-cp target/arbace.jar` | 0.49 s | 0.46 s |
| the jar, `-XX:+UseCompactObjectHeaders` | 0.49 s | 0.46 s |
| the jar + AOT cache | 0.16 s | 0.15 s |
| the jar + AOT cache, compact headers | 0.16 s | 0.15 s |
| `bin/arbace -e 1` (the last, through bash) | 0.17 s | 0.16 s |
| frozen `clojure/` (`java -cp . clojure.main`) | 2.11 s | 1.95 s |

- First Java form of a session (a `defclass` in a script, the `eval` timed): 255 ms before,
  about 200 ms from `-cp target/stage2:.`, about 55 ms from `bin/arbace` (the cache has
  `arbace.classes` loaded and linked). The whole script: 2.33 s → 0.78 s → 0.26 s.
- Compact object headers: no launch difference, and no throughput difference within the noise
  (`(into #{} (map #(update % :a inc) v))` over 2 million small maps, about 1.0 s either way),
  but the retained heap of those maps is 245 MB instead of 277 MB (-11 %). Hence the launcher
  default.
- `bin/build-arbace` without `--suite`: 82.8 s before, 82.5 s after (the namespace compile adds
  about 6 s per stage; stages 2 and 3, built by a stage with compiled namespaces, start faster;
  the jars and the training run add about 6 s). With `--suite`: 5 min 43 s.

### The runtime image (2026-10-07)

`doc/MODERN-COMPILER.md` §4.11 (the `jlink` half; Arbace stays on the class path, no JPMS
module): `bin/arbace-image`, also run by `bin/build-arbace --image`, makes
`target/arbace-image` from `target/arbace.jar` in about 14 s:

- **Modules**: `jdeps --print-module-deps` over the jar gives `java.base`, `java.desktop` (the
  `java.beans` of `bean`, Swing in `arbace.inspector` and `arbace.java.browse-ui`, AWT in
  `arbace.java.browse`), `java.sql` (`resultset-seq`, `java.sql.Timestamp` in `arbace.instant`)
  and `jdk.unsupported` (`sun.misc.Signal` in `arbace.repl`); `jlink` adds what they require
  (`java.xml`, `java.logging`, `java.datatransfer`, `java.prefs`, `java.transaction.xa`).
  `ARBACE_IMAGE_MODULES` adds more. `jlink --strip-debug --no-header-files --no-man-pages`.
- **Layout**: the image's `bin/arbace` (since 2026-10-10 `bin/arbace-j`) is the repository's
  launcher, which, when it finds `bin/java` and `lib/arbace/arbace.jar` beside it, runs that
  `java` and that jar (and `lib/arbace/arbace.aot`). The jar is copied unchanged.
- **The AOT cache** is trained by the image's own `java` (`bin/arbace-j --aot-train` inside the
  image, the same `test/aot-training.ae`), then the image is launched once with it. A JDK
  26.0.2 problem showed up here: with AOT class linking (the default of `-XX:AOTCacheOutput`),
  the cache of a `jlink` image of some module sets stops the JVM at startup ("Unexpected
  exception when loading aot-linked classes", `InternalError` from
  `ClassLoader.registerAsParallelCapable` in `ClassLoaders$AppClassLoader.<clinit>`). It
  reproduces with a hello-world class and `jlink --add-modules java.base,java.sql` (also
  `java.base,java.compiler`, and Arbace's set), not with `java.base` alone, `java.base,
  java.desktop`, all modules or the full JDK, nor with JDK 25's `jlink`. In the failing
  images the cache records `ClassLoaders$AppClassLoader` among the classes of the archived
  `ArchivedClassLoaders` subgraph, to be initialized at run time. Adding one of a dozen small
  modules (`jdk.unsupported.desktop`, `jdk.attach`, ...) avoids it, so the image adds
  `jdk.unsupported.desktop` (a few classes; it requires only `java.desktop`). As a safeguard,
  if the launch with the cache fails, the script trains again with `-XX:-AOTClassLinking`
  (classes still come from the cache, not linked; about 45 ms slower to launch) and writes
  that option to `lib/arbace/aot-train-options`, which `bin/arbace-j --aot-train` reads in the
  image.
- **Relocation**: the image runs from any directory and needs no JDK on the `PATH`
  (`env -i image/bin/arbace`). The cache still applies after a move: the JVM matches the
  recorded class path by its common prefix (`-Xlog:class+path`: "Longest common prefix
  substitution in boot/app classpath matching: yes").
- **Tested**: all native tests pass on the image (`ARBACE_CLASSPATH=test`, 30 tests).

Measured on 2026-10-07 (load average 50 to 160 from other agents; hyperfine, 5 warmups, 40
runs):

| | size | `-e 1` mean | min |
|---|---:|---:|---:|
| `bin/arbace` (the JDK, 401 MB, plus `target/arbace.jar` and `.aot`) | 444 MB | 179 ms | 158 ms |
| `target/arbace-image/bin/arbace` | 131 MB | 174 ms | 152 ms |
| the image, cache trained with `-XX:-AOTClassLinking` | 128 MB | 220 ms | 195 ms |
| the image without its cache (`ARBACE_AOT=off`) | | 562 ms | 520 ms |
| `bin/arbace` without the cache | | 508 ms | 475 ms |

The image's 131 MB: `lib/modules` 54 MB, `libjvm.so` 30 MB, the cache 35 MB, the jar 6.5 MB,
the rest 5 MB; 42 MB as a `.tar.gz`. Without `java.desktop` the JDK part would be 67 MB
instead of 89 MB, but `bean` and the inspector need it. Without the cache the image is slower
than the full JDK, which has its default CDS archive (`lib/server/classes.jsa`); `jlink
--generate-cds-archive` would add one, but the image always has its own cache.

### The runtime image: `java.base` and `jdk.unsupported` (2026-10-10)

By the user's decision (Arbace targets the server side), `bin/arbace-image` no longer takes
jdeps' module list: its modules are `java.base` and `jdk.unsupported` (`sun.misc.Signal` for the
REPL's interrupt handler), plus `ARBACE_IMAGE_MODULES`. Hand changes 15 to 17 made the rest
optional (`bean` without `java.beans`, `#inst` without `java.sql`, clear errors for
`arbace.xml`, `arbace.inspector` and `arbace.java.browse-ui`). With the new jar, jdeps finds
`java.desktop` only in `arbace.inspector` and `arbace.java.browse-ui`, `java.sql` only in
`resultset-seq` and the fns of `arbace/instant_timestamp.ae`, `java.xml` only in `arbace.xml`
and `arbace.lang.XMLHandler`. The AOT class-linking problem above does not occur with this set (the
cache keeps class linking, no extra module); it does with `java.base,java.sql,jdk.unsupported`,
where adding `jdk.attach` avoids it and the script's fallback still applies. Measured on main
(2026-10-10) with the development JDK against an image of the old ten modules from the same jar
(`ARBACE_IMAGE_MODULES=java.desktop,java.sql,jdk.unsupported.desktop`), two rounds of 20
launches of `-e nil`: the image 133 → 100 MB (`lib/modules` 54 → 25 MB, `.tar.gz` 43 → 32 MB),
with the cache 189-191 → 180-190 ms, without 598-609 → 605-610 ms: the same start time. On the
image: `-e`, a REPL, `#inst` read, printed and round-tripped (also through `arbace.edn`),
`bean`, `arbace.repl`'s `doc`, `arbace.pprint`, a script requiring the common namespaces
(`arbace.spec.alpha`, `core.reducers`, `java.shell`, `reflect`, ...), `resultset-seq` loaded
(failing only when called), and the clear errors of `arbace.xml`, `arbace.inspector` and
`arbace.java.browse-ui`. The same change is in `arbace-for-java-26` v3, whose Alpine package ships such an image
(that branch's `doc/ALPINE.md`).

## Clojure's test suite on stages 1 and 2

> Standalone S4 (2026-10-12): the JVM stages left main, and with them these runs
> (`CLOJURE_TESTS_RENAME`, `CLOJURE_TESTS_PRECOMPILED`, `test/arbace-results.edn`); they stay on
> `arbace-for-java-26`. The renaming below lives on in `bin/clojure-tests`' Go mode
> (`CLOJURE_TESTS_GO`), repr/clojure on the tools' Go host.

`bin/clojure-tests` has a rename mode, `CLOJURE_TESTS_RENAME=arbace` (since 2026-10-11 the
suite and its libraries are translated by repr/clojure, `bin/repr-clojure read --in-place --keep-ext`, doc/REPR-CLOJURE.md:
the same trees, `arbace.j2c.rename`'s rules being its rule `:rename` and the second `sed` below
its rule `:proxy-methods`):

- the fetched suite (`test/`, `src/script/`, and the checkout's top-level files, as
  `sequences.clj` reads `readme.txt`) is copied to `.tmp/clojure-tests/RUN/suite/` and renamed
  with `arbace.j2c.rename` (`.clj`, `.cljc`, `.java`; since the freeze it runs on Arbace,
  `target/stage2`, through `bin/lib/tools.bash`, before on the frozen Clojure); the test namespaces
  (`clojure.test-clojure.*`, `clojure.test-helper`) keep their names, so the reference
  `test/baseline-results.edn` applies unchanged;
- the six test libraries are extracted from their jars into `.tmp/clojure-tests/lib-arbace/` and
  renamed the same way (their own namespaces keep their names, their uses of `clojure.core`,
  `clojure.string`, `clojure.lang.*` ... are renamed);
- the runner `test/run_clojure_tests.clj` is renamed into the run directory; the harness uses
  `arbace.lang.Main`, `arbace.lang.Compile`, `-Darbace.compiler.direct-linking=true`,
  `-Darbace.compile.path`, and AOT-compiles the renamed core namespaces;
- one renaming artifact is adjusted: `test_pretty.clj`'s expected layouts align continuation
  lines under `[clojure.pprint :only (`; `arbace` is one character shorter, so those lines lose
  one space (a `sed` in the harness, two assertions);
- since the renames after vendoring (below), `test-proxy-method-order` lists the `IProxy` methods
  as `__initArbaceFnMappings` and so on (another `sed`).

```
CLOJURE_TESTS_RENAME=arbace CLOJURE_TESTS_RUN=stage1 CLOJURE_SRC=$PWD/target/stage1:$PWD bin/clojure-tests
CLOJURE_TESTS_RENAME=arbace CLOJURE_TESTS_RUN=stage2 CLOJURE_SRC=$PWD/target/stage2:$PWD bin/clojure-tests
```

(or `bin/build-arbace --suite`). Results, 2026-10-07:

| run | namespaces | tests | assertions passed | test.generative | regressions |
|---|---:|---:|---:|---:|---|
| baseline (reference) | 83 | 809 | 20,718 / 20,750 | 27 / 27 | |
| stage 1 | 83 | 809 | 20,718 / 20,750 | 27 / 27 | none |
| stage 2 | 83 | 809 | 20,718 / 20,750 | 27 / 27 | none |
| stage 1, 2 with spec (below, "Spec") | 83 | 809 | 20,750 / 20,750 | 27 / 27 | none (against `test/arbace-results.edn`) |

The 32 failing assertions are the baseline's: they expect spec's error messages.

Before the regex-literal and `readme.txt` handling, stage 1 showed 10 more failures, all from the
renaming of the suite (regexes `#"clojure\.lang\.Agent"`, the pprint layout, a relative file).

## Changes to arbace.classes

The compiler had only run on the frozen runtime and had compiled converted code whose classes
already existed (the baseline's own, under `clojure.*`), so the class environment took them from
the class path. Under `arbace.*` nothing exists at stage 0, and at stage 1 the classes being
compiled are the running runtime's own. Changes:

1. **Stage-neutral sources.** The compiler names its runtime as Arbace's everywhere:
   `arbace.string`, `arbace.java.io`, `arbace.set`, `arbace.lang.*`, `arbace.core/...`
   (previously `clojure.*`; ASM already was `arbace.asm`). Strings that named `clojure/lang/...`
   (descriptors and owners of `Var`, `IFn`, `RT`, `Keyword`, `Symbol`, `Reflector`, the
   collection interfaces, for Clojure code in class bodies) are computed from
   `arbace.classes.types/lang`, the package of the running `arbace.lang.RT`.
2. **`arbace.classes.boot` works at every stage.** At stage 0 it reads the compiler's sources
   mapping every `arbace.X` symbol to `clojure.X` (it mapped only `arbace.asm` before), except the
   tools' own `arbace.classes.*`, `arbace.j2c.*` (and then `arbace.javalisp.*`). From stage 1 on it just
   requires them. It interns the Java forms' names into the running core namespace
   (`clojure.core` or `arbace.core`). The file itself names neither runtime (it finds the running
   core as ``(namespace `ns)``).
3. **`arbace.classes.build`** (new): compiles trees of Java forms files into class files at any
   stage; `bin/build-arbace` and `bin/vendor-arbace` use it. It binds
   `arbace.classes.env/*from-source*` to the packages being built: their classes are never taken
   from the class path, even when loaded, so a stage compiling itself sees the classes of its
   sources, exactly as stage 0 does (new dynamic var, honoured by `env/load-class`).
4. **Imports of classes that do not exist (yet).** `import-classes!` recorded such imports as
   failures, and names imported from another package (`ClassVisitor` in `arbace.asm.commons`)
   did not resolve. They now go into `env/source-imports` (namespace → simple name → class), which
   `resolve-class-sym` consults after the namespace's mappings, then finds the class's source.
5. **Java's order of imports.** `resolve-class-sym` looked at the namespace's mappings before
   the class's own package, and every namespace maps Clojure's default imports
   (`RT/DEFAULT_IMPORTS`: `Compiler`, `RT`, `Var`, ...), so at stage 0 `Compiler$FISupport` in
   `arbace.lang.Reflector` resolved to `clojure.lang.Compiler`. Now: explicit imports, the own
   package, then the default imports and `java.lang`, as Java's single-type imports, package and
   on-demand imports.
6. **Source lookup for `p/C_class.clj`** (SPEC §9.1's `_class` rule): `enter-from-source!` tries
   `arbace/main_class.clj` before `arbace/main.clj` (which is the namespace `arbace.main`).
7. **Source lookup crashed on classes with options and members**: `declares?` read the options
   with `(apply hash-map (rest (drop-while (complement keyword?) cf)))`, which fails on any class
   with `:extends`/`:implements` followed by members ("No value supplied for key"). It uses
   `parse/split-options` now.
8. **Bridges of classes entered from source.** Only compiled classes got their derived bridge
   methods; classes entered as declarations did not, so a subclass compiled against a
   source-entered superclass re-derived the superclass's bridges (38 classes had extra
   `cons`/`withMeta`/`assoc` bridges, e.g. `ArraySeq` re-bridging `ASeq.cons`). Entered classes
   now get their bridges as well (`add-bridges!` runs once per class, `:bridges-done`).
9. `arbace.classes.shape/diff-dirs` (new): compares the shapes of two directories of classes.

After rebasing on `f240a04`, `bin/class-forms-tests` passes (60 tests, 112 assertions) and
`bin/j2c-check` is clean (the converted baseline and all 5 sample files shape-identical to
javac's). One environment note: javac, which the tests run in-process with the repository on
its class path, prefers a `.java` source to its `.class` when the source is newer, so in a fresh
worktree where git wrote `clojure/**/*.java` after the `.class` files a test compiled
`clojure/lang/IDeref.java` itself; `touch`ing the class files fixes it.

## Changes to arbace.j2c

- `arbace.j2c.rename` (new): the renaming rules, `vendor!`, and a command line (`files`,
  `stdin`, `tree DIR EXT...`, `vendor CONV SRC OUT`; later also `vendor-lib SRC OUT REPO REV`,
  below, "Spec"). The converter itself is unchanged.

## Decisions taken, and alternatives

- **Committed sources, not regenerated.** `arbace/` is committed and is the source of truth
  (the user's intent); `bin/vendor-arbace` only reproduces the derivation for audit, into
  `.tmp/vendor/`. The alternative, regenerating `arbace/` from `clojure/` on every build, would
  keep `clojure/` the real source, against the point of the step.
- **Strings renamed after conversion** with one rule set shared with the test suite, rather than
  renaming the Java text before converting (equivalent; the user asked for
  `--rename clojure=arbace`, and the javac check covers both).
- **Exact name lists** rather than renaming every `clojure.` prefix: other libraries keep their
  names (`clojure.spec.alpha`, `clojure.test.check`, `clojure.tools.namespace`), so their jars
  work unrenamed apart from their uses of Clojure, and the suite's namespace names, and so the
  reference results, stay. (Spec has since been vendored and renamed: below, "Spec".)
- **System properties renamed** (`arbace.compile.path`, ...): they are Clojure's
  configuration names in the `clojure.` namespace of names.
- **Build output in `target/`** (already gitignored, as the vendored javac's build used it), one
  directory per stage.
- **A stage compiles from sources only** (`*from-source*`), rather than reflecting on its own
  loaded classes: the class environment is then the same at every stage, which is what makes
  stage 1 equal stage 2.

## After vendoring: hand changes

Changes applied by hand to `arbace/` after vendoring (so `bin/vendor-arbace`'s replay no longer
equals `arbace/` in these places). Items 1 and 2 are the user's decisions on the open points of
step 4 (2026-10-07); the others came with later work, as each says:

1. **The main class is `arbace.lang.Main`.** The class `clojure.main`, vendored as `arbace.main`
   in the single-segment package `arbace` (`arbace/main_class.clj`, with the package file
   `arbace.clj` at the repository root), moved into the package `arbace.lang`, next to
   `arbace.lang.Compile`, `Repl` and `Script`: `arbace/lang/Main.clj`, loaded by
   `arbace/lang.clj`. `arbace.clj` is gone; nothing remains at the repository root. The
   namespace `arbace.main` keeps its name. References updated: `Repl.clj` and `Script.clj`
   (`Main/legacy_repl`, `Main/legacy_script`), the usage texts of `arbace/main.clj`,
   `bin/build-arbace` (stage launcher, and the package list loses `arbace`), `bin/clojure-tests`
   (rename mode runs `arbace.lang.Main`), `CLAUDE.md`, `arbace/README.md` (now `doc/ARBACE.md`).
   Launch a stage with `java -cp target/stageN:. arbace.lang.Main`.
2. **Runtime-visible `clojure` names renamed to `arbace`:**

   | where | before | after |
   |---|---|---|
   | `lang/Agent.clj`, agent thread names | `clojure-agent-send-pool-%d`, `clojure-agent-send-off-pool-%d` | `arbace-agent-send-pool-%d`, `arbace-agent-send-off-pool-%d` |
   | `core_proxy.clj`, generated proxy field | `__clojureFnMap` | `__arbaceFnMap` |
   | `lang/IProxy.clj`, `core_proxy.clj`, the methods every proxy class has | `__initClojureFnMappings`, `__updateClojureFnMappings`, `__getClojureFnMappings` | `__initArbaceFnMappings`, `__updateArbaceFnMappings`, `__getArbaceFnMappings` |
   | `main.clj`, error report temp files | prefix `clojure-` | prefix `arbace-` |
   | `core/server.clj`, socket server thread names | `Clojure Server <name>`, `Clojure Connection <name> <id>` | `Arbace Server ...`, `Arbace Connection ...` |
   | `java/process.clj`, process I/O thread names | `Clojure Process IO <n>` | `Arbace Process IO <n>` |

   Kept: `clojure-version` and `*clojure-version*` (libraries call them), the REPL banner
   (`Clojure 1.13.0-master-SNAPSHOT`, printed from `clojure-version`), `refer-clojure`, the class
   `arbace.java.api.Clojure` (an API class name), the JSR-45 stratum `Clojure` in
   `SourceDebugExtension` (debuggers look for it), error messages and docstrings naming the
   language, and `CLOJURE_*` constants (not visible). The suite's `test-proxy-method-order`
   expects the `IProxy` method names; the harness adjusts it (above).

3. **The Java forms native** (SPEC §9.5; `doc/classes/COMPILER-NOTES.md`, "Native class
   forms"): `arbace/core.clj` loads the new `arbace/core_classes.clj` (the Java forms' names in
   `arbace.core`), and `arbace/lang/Compiler.clj` knows their special forms (`class*`,
   `switch*`, ...), handing them to `arbace.classes` through `arbace.classes.native`: new parser
   `Compiler$ClassFormsExpr`, the signal it throws caught by `FnExpr/parse`, `eval` and
   `compile1`, top-level `do` siblings, and signals instead of three errors (a primitive tag on a
   local with a primitive initializer, `set!` of a local, `new` of an array class). Stage 1
   needs no `arbace.classes.boot`.
4. **The §5.4 operators inlined** (SPEC §9.5; `doc/classes/COMPILER-NOTES.md`, "Native class
   forms"): `arbace/lang/Numbers.clj` gains the static methods the operators' `:inline`
   expansions call: `andInt`, `orInt`, `xorInt`, `notInt` (`int`), `unchecked_float_add`,
   `_subtract`, `_multiply`, `_divide`, `_remainder`, `_negate` (`float`), and
   `unchecked_divide`, `unchecked_remainder` with the nine `long`/`double`/`Object` overloads of
   Clojure's `add`. `arbace/lang/Intrinsics.clj` maps the primitive ones to `IAND`, `IOR`,
   `IXOR`, `ICONST_M1 IXOR`, `FADD` ... `FNEG`, `LDIV`, `DDIV`, `LREM`, `DREM`.
5. **Reproducible AOT output** (needed since `bin/build-arbace` AOT-compiles `arbace.classes`
   into the stages, which must be byte-identical): `Compiler$LocalBinding` (in
   `arbace/lang/Compiler.clj`) has a `hashCode` from its index and name (equality stays
   identity), so a fn's closed-over locals, kept in a hash map, come out as fields and
   constructor parameters in the same order in every JVM (it was the identity hash); and
   `generate-proxy` (`arbace/core_proxy.clj`) emits the superclass's constructors sorted by
   parameter types, not in reflection order (which varies between JVM runs; methods were
   sorted already).
6. **Deftypes with Java forms** (SPEC §9.5; COMPILER-NOTES, "Native Java forms"):
   `Compiler$NewInstanceExpr$DeftypeParser/parse` catches the Java forms' signal from a
   method body of `deftype*` and analyzes `nil` in its place after
   `arbace.classes.native/compile-deftype` has compiled and defined the class.

7. **The Clojure compiler emits the running JDK's class file version**
   (`doc/MODERN-COMPILER.md` §1 item 3, §4.9): `Compiler/JVM_BYTECODE_VERSION` in
   `arbace/lang/Compiler.clj` was `V17` (major 61, upstream `Compiler.java:347`); it is now
   `(unchecked-add-int 44 (.feature (Runtime/version)))`, so 70 on JDK 26, as
   `arbace.classes.emit/*version*`. The field is no longer a compile-time constant: it is set in
   `Compiler`'s `<clinit>`, and every user reads it at run time (`getstatic`): fn classes,
   deftype stubs and compile stubs (`Compiler.clj`), `gen-class` and `gen-interface`
   (`genclass.clj`), proxies (`core_proxy.clj`). No other classfile version constant is used
   outside `arbace/asm` (the vendored ASM knows up to `V26`). Frames are still ASM's
   `COMPUTE_FRAMES` with `getCommonSuperClass` answering `java/lang/Object`; the JDK's verifier
   accepts all classes at 70 as at 61 (no classfile feature or verifier rule changed between
   61 and 70). The AOT-compiled namespaces of each stage (4,276 classes) and everything compiled
   at run time now have major version 70; the fixpoint holds as before (5,091 classes).
8. **(Reverted.)** `Atom` briefly held its state in a volatile field updated through a
   `VarHandle` (`298ad15`): 16 bytes less per atom and slightly faster uncontended, but one atom
   swapped by 8 threads became about 25% slower. At the user's decision it was reverted, so
   `Atom` keeps upstream's `final AtomicReference state`.

9. **An opt-in virtual-thread executor for `send-off`, `future` and `pmap`**
   (`doc/MODERN-COMPILER.md` §4.12): in `arbace/lang/Agent.clj`, `soloExecutor` (the executor of
   `send-off`, and through `future-call` of `future`, `pmap`, `pcalls` and `pvalues`) is made by
   the new private `createSoloExecutor`: upstream's cached pool of platform threads named
   `arbace-agent-send-off-pool-N`, or, when the system property `arbace.virtual-threads` is
   `true` at class initialization, `Agent.newVirtualThreadExecutor()`. That new public static
   method returns `Executors.newThreadPerTaskExecutor` over virtual threads named
   `arbace-agent-send-off-virtual-N`; `(set-agent-send-off-executor!
   (arbace.lang.Agent/newVirtualThreadExecutor))` switches at run time. `send` keeps its fixed
   pool of platform threads (CPU-bound actions gain nothing). The default is unchanged.
   Behaviour with virtual threads (tested in `test/native/virtual_threads_test.clj`, in process
   and in a forked JVM with the property): binding conveyance (`binding-conveyor-fn`) and the
   sends an action makes (held until it ends) work as before; `shutdown-agents` shuts the
   executor down and later `future` calls throw `RejectedExecutionException`, as with the pool.
   The difference: virtual threads are daemon threads, so the JVM exits when the main thread
   ends, without waiting for running futures or `send-off` actions, and without the cached
   pool's 60 seconds of idle threads keeping it alive when `shutdown-agents` is not called
   (`bin/arbace -e '@(future 1)'` takes 60.2 s by default, 0.2 s with the property). Measured
   (jar, `-XX:+UseCompactObjectHeaders`, five rounds in one JVM, first and last round):

   | workload | platform pool | virtual threads |
   |---|---|---|
   | 10k futures sleeping 10 ms | 243 → 88 ms, 1,640 threads, 338 MB RSS | 159 → 37 ms, 72 threads, 201 MB |
   | 10k futures sleeping 100 ms | 653 → 231 ms, 5,501 threads, 814 MB | 249 → 120 ms, 72 threads, 238 MB |
   | 100k futures sleeping 10 ms | 904 → 477 ms, 2,249 threads, 569 MB | 587 → 152 ms, 72 threads, 770 MB |
   | 10k futures sleeping 1 s | 2,501 → 1,064 ms, 10,006 threads, 1.36 GB | 1,149 → 1,014 ms, 72 threads, 207 MB |
   | `pmap` of 20k CPU-bound items (sum of 20k) | 522–660 ms | 467–529 ms |

   (thread counts are the JVM's peak of platform threads; the virtual threads run on the
   carrier pool.) The JDK AOT cache still applies with the property set.

10. **Reflective calls are `invokedynamic` inline caches** (`doc/MODERN-COMPILER.md` §2.2, §4.1,
    §4.8). The Clojure compiler emitted a call of `Reflector` for each call it could not resolve,
    and `Reflector` searched the class's methods on every call. Now:
    - `arbace/lang/Compiler.clj`: the unresolved emissions of `InstanceMethodExpr` (upstream
      `Compiler.java` `invokeInstanceMethod`/`invokeInstanceMethodOfClass`), `InstanceFieldExpr`
      (`invokeNoArgInstanceMember`, `requireField` or not), `StaticMethodExpr`
      (`invokeStaticMethod`) and `NewExpr` (`invokeConstructor`) emit the target and arguments as
      before (each as an `Object`, in the same order), then `invokedynamic "invoke"
      (Object...)Object` with the bootstrap `ReflectorCallSite.bootstrap` and the static arguments
      member name, class name (the qualifying class, or the class of a static method or
      constructor; `""` for none) and kind (`METHOD`, `MEMBER`, `FIELD`, `STATIC`, `NEW`). The
      new `Compiler/emitReflectorSite` and `Compiler/isSystemClass` do it. The old emission stays
      for more than 20 arguments, for a static method named `new`, and when the class named in
      the site is not of the boot or platform loader (a user class: its name can denote a newer
      class after a REPL redefinition, which `RT.classForName` per call finds and a cached class
      would not); unqualified instance calls are guarded on the receiver's class and need no
      name. Field assignment (`setInstanceField`) keeps `Reflector`: it is rare, and a cached
      setter would be the place where JEP 500's final-field rules bite. Reflection warnings are
      made at analysis, unchanged; `eval` of top-level forms uses `Reflector` as before.
    - `arbace/lang/ReflectorCallSite.clj` (new, Arbace's own Java form): a `MutableCallSite`
      per site. Its fallback goes through `Reflector`'s unchanged path for the first call of a
      site (a site run once never links), and from the second call on it first links an entry:
      it finds the member `Reflector` would call with `Reflector`'s own code, unreflects it from
      its own lookup (in `arbace.lang`, as `Reflector`, so the same access rules and the same
      caller for caller-sensitive methods), and adapts it with `Reflector`'s argument conversion
      (a `boxArg` filter, after `widenBoxedArgs` where `Reflector` widened; a plain cast or unboxing
      where the guarded argument class makes `boxArg` one) and return conversion (`prepRet` for a
      `Boolean` result). The entry is guarded on the receiver's class, and on the argument
      classes (nil as `Void`) when there was more than one candidate, so the choice, which then
      depends on them, is `Reflector`'s for every call it takes. Entries are prepended to the
      site's target as `guardWithTest` (8 at most); past that the site is megamorphic and its
      fallback scans the entries (64 at most), then goes through `Reflector`. The call that links
      still goes through `Reflector`. Whatever is not cached goes through `Reflector` too, which
      so throws its own exceptions with its own messages: a nil receiver, a call `Reflector`
      refuses, a member a method handle cannot reach (after 8 failed links a site stops
      trying). Exceptions of the called member pass through unwrapped, as `Reflector` unwraps
      `InvocationTargetException`; an exception of `boxArg` is unwrapped as `Reflector` does.
      No field is written through it (JEP 500). A site keeps the classes of its entries
      reachable, as a protocol call site's `__cached_class__` field does: a site in a long-lived
      class that saw a REPL-defined receiver class keeps that class's loader alive.
    - `arbace/lang/Reflector.clj`: the selection is split from the invocation, unchanged, so
      both paths share it: `selectMatchingMethod` (what `invokeMatchingMethod` chose and checked;
      it returns the widened arguments through a one-element array), `instanceMethods` (the
      candidates of `invokeInstanceMethodOfClass`), `selectConstructor` and `constructors` (of
      `invokeConstructor`). The public methods behave as before.
    - `test/native/reflect_test.clj` compares each kind of site, on its first calls and cached,
      with `Reflector`'s results and exceptions: mono-, poly- and megamorphic receivers (80
      classes), threads, overloads chosen by runtime argument types (widened `Integer`, `Short`,
      `Byte`, `Float`; `Ratio`, `BigInt`, nil), nil receivers and arguments, error messages, fields
      and no-argument members, canonical `Boolean`s, functional-interface adaptation, qualified
      calls, static methods and constructors; and checks by the stack (no `Method.invoke` frame)
      that cached calls bypass `Reflector`. `test/aot-training.clj` runs a few reflective sites,
      so the AOT cache holds what they load.

    Measured (JDK 26, one JVM per row, after warm-up, best of five runs of 10⁶-2·10⁶ calls, the
    arguments un-hinted):

    | call | `Reflector` | call site |
    |---|---:|---:|
    | `(.length s)` (a member, monomorphic) | 1,053 ns | 2.0 ns |
    | `(.get m k)` (`HashMap`) | 492 ns | 8 ns |
    | `(.append sb x)` (overloads, `Long`) | 1,972 ns | 14-17 ns |
    | `(.indexOf s "c" 1)` (overloads) | 1,443 ns | 7 ns |
    | `(.size c)`, 2 / 4 receiver classes | 521 / 611 ns | 6 / 6 ns |
    | `(.size c)`, 10 classes (megamorphic) | 690 ns | 14-21 ns |
    | `(.contains c x)`, 3 classes | 920 ns | 6 ns |
    | `(Math/abs x)`, `(Math/max x y)` | 2,041 / 2,123 ns | 1.2 / 3.3 ns |
    | `(ArrayList. x)`, `(StringBuilder. x)` | 427 / 465 ns | 9 / 12 ns |

    The cost is once per site. A site's first call (the JVM's linkage of the `invokedynamic` and
    the bootstrap, then `Reflector`) and its second (the link) cost more than `Reflector`'s
    calls; from the third call on it is cheaper. In a cold JVM (the jar with its AOT cache, 300
    fresh sites, each called thrice): 108 / 91 / 3 µs per site against 64 / 20 / 12 µs; with the
    JIT warm, 8-20 / 5-28 / 1 µs against 3.5-4 / 2 / 2 µs. So a site called fewer than about 20
    times in a cold JVM costs more than before, by at most about 0.1 ms; a script of 300
    reflective sites each run once took 1.07 → 1.18 s, each run 100 times 1.52 → 1.50 s.
    Startup is unchanged (`bin/arbace -e '(+ 1 2)'` 213 ms → 214 ms, the AOT training session
    802 → 779 ms): no reflective site runs at startup. The JDK AOT cache does not pre-resolve
    custom bootstraps, so every launch pays the linkage again. The stages hold 31 classes with
    such sites (`ReflectorCallSite` itself not counted).

11. **`SecurityManager` is no longer a default import** (`doc/MODERN-COMPILER.md` §4.17): the
    entry `SecurityManager` of `RT/DEFAULT_IMPORTS` (`arbace/lang/RT.clj`, upstream
    `RT.java:119`) is gone, since JEP 486 (Java 24) disabled the Security Manager for good.
    Upstream still imports it (`clojure/clojure` master `4278bcea`, 2026-10-07); nothing in
    `arbace/`, its tools or Clojure's test suite names the class unqualified. The class still
    exists in JDK 26, so `java.lang.SecurityManager` resolves; the Java forms compiler's own
    `java.lang` fallback (SPEC §9.1) is unaffected. Test: `test/native/imports_test.clj`. Reversed on main by hand
    change 38 (2026-11-22, CDR14 (a)).

12. **Keyword invoke sites are `invokedynamic`** (`doc/MODERN-COMPILER.md` §4.1; 2026-10-07):
    `Compiler$KeywordInvokeExpr/emit` (`arbace/lang/Compiler.clj`) emitted Clojure's hand-written
    inline cache, a `__site__N` (`KeywordLookupSite`) and a `__thunk__N` (`ILookupThunk`) static
    field per site, set in `<clinit>`, a call of the thunk, an identity test for a miss, and on a
    miss `fault` and a store of the new thunk (upstream `Compiler.java:3825-3847`). It now emits
    the target and `invokedynamic invoke (Object)Object`, bootstrapped by
    `arbace.lang.KeywordInvokeSite/bootstrap` with the keyword's namespace (if any) and name as
    static arguments. The fields, their `<clinit>` code, `registerKeywordCallsite`,
    `ObjExpr/emitKeywordCallsites` and the site/thunk name helpers are gone;
    `KEYWORD_CALLSITES` stays bound as before (it marks code inside a fn, where keyword invokes
    are sites). The new class `arbace/lang/KeywordInvokeSite.clj` (Arbace's own) holds a
    `MutableCallSite` whose value is always `(get target :k)`: for its first 256 calls it calls
    `RT.get`; then it links an inline cache of up to four class guards (`guardWithTest` on the
    exact class of the target), each bound to what `KeywordLookupSite` would cache for that
    class: a record's `IKeywordLookup` thunk (its field read), `ILookup.valAt`, or `RT.get`. At a
    fifth class it becomes `RT.get` for good; `nil` is never cached. `KeywordLookupSite`,
    `ILookupSite` and `ILookupThunk` stay (records implement `getLookupThunk`, and classes
    compiled elsewhere may use them). The warm-up threshold keeps launches from paying for
    method handles: the JDK spins LambdaForm classes for the first `guardWithTest`,
    `insertArguments` and bootstrap invocation, so linking at the first call made 8 more spun
    classes at `bin/arbace -e 1` (9 against 1) and the launch 5-8% slower; with the threshold, 1
    as before. Measured (2026-10-07, loaded 64-core machine): AOT-compiled namespaces 9,449,063
    → 8,822,445 bytes (-6.6%), static fields 20,568 → 14,432, 1,979 sites; `bin/arbace -e 1`
    median 301 ms → 301 ms with the AOT cache, 717 → 696 ms without (noise ±15 ms); loading 15
    test namespaces from source unchanged (5.44 s → 5.54 s median, noise ±0.3 s); a lookup
    loop (`(:a x)` over 1,000 values, min of 7) records 7.8 → 5.1 ns, array maps 10.6 → 7.3 ns,
    hash maps 11.4 → 8.2 ns, six classes (records, maps, `java.util.HashMap`, `nil`) at one site
    18 → 11.5 ns.

13. **`str` with two or more arguments is `StringConcatFactory`** (`doc/MODERN-COMPILER.md`
    §4.7; 2026-10-07): `Compiler$InvokeExpr/parse` (`arbace/lang/Compiler.clj`) turns a call of
    `#'arbace.core/str` with 2 to 99 arguments, inside a fn, into the new
    `Compiler$StrConcatExpr`, an intrinsic like an `:inline` (a redefinition of `str` does not
    reach it, as with other inlined fns). It emits `invokedynamic makeConcatWithConstants`
    (JEP 280) with exactly `str`'s result: constants whose text is fixed (strings, characters,
    booleans, longs, doubles, keywords, `nil`) are folded into the recipe (passed as recipe
    constants when they hold `\u0001` or `\u0002`); primitive arguments are passed as such (the
    factory prints them as `toString` of their box does); any other argument is converted
    inline: `nil` to `""`, else its `toString`. A `null` from `toString` gives `"null"` (as
    `StringBuilder.append` does in `str`), except for the first argument, where `str`'s
    `new StringBuilder` throws, and the intrinsic throws the same `NullPointerException` from
    the same constructor. The arguments are evaluated in order before any conversion, as for a
    call: when an argument with effects (anything but a folded constant or an immutable local) follows
    an object argument, every argument goes through a temporary local first (reserved below the
    arguments' own locals, cleared after use). All-constant calls make `new String(text)`, so
    each evaluation still gives a new string. `eval` (top level, outside a fn) calls `str`.
    Stack traces of an exception from a `toString` lack the `arbace.core$str` frame. Measured
    (2026-10-07, machine under heavy load): 515 sites in the AOT-compiled namespaces, classes
    8,822,445 → 8,989,918 bytes (+1.9%: recipes and bootstrap entries); calls 1.5 to 2.5 times
    faster (min of 7 rounds: `(str "n=" x)` 105-119 → 66-69 ns, five arguments 186-260 → 89-134
    ns, with a `nil` 132-199 → 60-94 ns, with a primitive 162-199 → 68-108 ns); `bin/arbace -e
    1` unchanged (median 393 → 391 ms with the AOT cache, which pre-resolves these sites; 833 →
    842 ms without, noise ±20 ms).

14. **A multimethod's ambiguity message names two classes in the order of their names**
    (2026-10-09, the user's decision): `MultiFn.findAndCacheBestMethod`
    (`arbace/lang/MultiFn.clj`) reports two matching methods neither preferred in the order of
    the method table, a hash map whose keys hash by identity when they are classes, so the
    message's order varied with the JVM's identity hashes (and differed between the JVM and
    Go builds: the oracle's `test/oracle/forms/polymorphism.clj:176`). When both dispatch
    values are classes they are now named in the order of `Class.getName`: `... class
    java.lang.String -> interface java.io.Serializable and interface java.lang.Comparable, and
    neither is preferred`. Other dispatch values keep the table's order (keywords, symbols and
    collections hash by value, the same on every run). With three or more matching methods,
    which two are named still follows the table.

15. **`bean` without `java.beans`** (2026-10-10, the user's decision that Arbace's runtime
    images hold `java.base` and `jdk.unsupported` only; `java.beans` is in `java.desktop`):
    `bean` (`arbace/core_proxy.clj`) found the properties with
    `java.beans.Introspector/getBeanInfo`; it moved to the new file `arbace/core_bean.clj`
    (`arbace/core.clj` loads it after `core_proxy.clj`), shared with the Go build, whose
    variant of `core_proxy.clj` lost its own simpler `bean` (only
    `arbace/lang/go/ns/core_bean.subst.clj` remains: no modules there, `bean-exported?` is
    `true`). It finds the properties by reflection, as the Introspector does when no explicit
    `BeanInfo` exists, sorted by name as the Introspector returns them (so `bean`'s map keeps
    upstream's key order), in the new private fns `bean-exported?`, `bean-decapitalize`
    (`Introspector/decapitalize`), `bean-accessible-method` (`com.sun.beans.finder.MethodFinder/
    findAccessibleMethod`: for a class that is not public, the public interface method a getter
    implements), `bean-class-methods` (`com.sun.beans.introspect.MethodInfo/get`: the public
    methods a class declares, then its interfaces' default methods, `AutoCloseable`, `Cloneable`,
    `Closeable` and `Comparable` ignored, in MethodInfo's order), `bean-class-reads`
    (`PropertyInfo/get`: `isX()` returning `boolean` first, else the most specific `getX()`,
    default methods not replacing; static methods ignored) and `bean-properties` (Introspector's
    merge down the superclass chain: a subclass's getter replaces its superclass's, except an
    `isX()` of another name). Only getters without parameters are considered, the only ones
    `bean` ever used; the value conversion (`Reflector/prepRet` on the getter's type) is
    unchanged. Ported from the Go build's variant (which took `getMethods` as a whole) and
    extended to the Introspector's rules above; made first on `arbace-for-java-26` (v3, there
    hand change 14, inside `core_proxy.clj`). Checked against the Introspector on the full JDK
    (a comparison script on that branch's worktree, the read method of every property compared): 77 classes, 583 properties (JDK values: strings, numbers, files, dates,
    collections and their non-public iterators and views, threads, URIs, URLs, `java.time`,
    NIO buffers and paths, charsets, process handles, calendars, patterns, executors, futures,
    MXBeans, loggers, reflection objects, exceptions; Arbace's: vectors, maps, atoms, agents,
    refs, vars, namespaces, symbols, keywords, lazy seqs, ranges, fns, a record, a deftype, a
    proxy, a reify): equal for 76; the one difference is `javax.swing.JLabel`, whose superclass
    `java.awt.Component` has an explicit `BeanInfo` (`com.sun.beans.infos.ComponentBeanInfo`)
    that limits the Introspector to a few of Component's properties; `bean` now lists all of
    them. Explicit `BeanInfo` classes and `@JavaBean` annotations are not consulted; outside
    `java.desktop` the JDK has none.

16. **`#inst` on `java.base`; `java.sql.Timestamp` optional** (2026-10-10, same decision):
    `core.clj` loaded `instant.clj` only when `java.sql.Timestamp` exists, and
    `default-data-readers` held `'inst` only then, so without `java.sql` there was no `#inst`.
    Now `instant.clj` is always loaded and `'inst` is always `read-instant-date`; the parts that
    need `java.sql` (`print-method` and `print-dup` of `java.sql.Timestamp`, its formatter,
    `construct-timestamp` and `read-instant-timestamp`) moved to the new file
    `arbace/instant_timestamp.clj` (`(in-ns 'arbace.instant)`, so the vars keep their names),
    which `instant.clj` loads when `java.sql.Timestamp` exists. On a full JDK everything is as
    before (also on `arbace-for-java-26` v3, there hand change 15). The Go build is unchanged:
    its variant of `instant.clj` holds the Timestamp part itself (jrt has `java.sql.Timestamp`),
    and `instant_timestamp.clj` is not embedded (`arbace.c2g.embed/excluded`).
    `resultset-seq`'s `^java.sql.ResultSet` hint needs no change: the class is resolved only
    when `resultset-seq` runs (checked on a `java.base` image).

17. **Clear errors for the namespaces that need an optional module** (2026-10-10, same
    decision): `arbace.xml` (`java.xml`), `arbace.inspector` and `arbace.java.browse-ui`
    (`java.desktop`) start with a check, before their `ns` form, that throws an
    `UnsupportedOperationException` naming the module and `ARBACE_IMAGE_MODULES` when the
    runtime lacks it, instead of a `NoClassDefFoundError` from deep in the namespace's
    initialization. `arbace.java.browse/browse-url` already did without `java.awt.Desktop`
    (reflection, `ClassNotFoundException` caught); it reaches `arbace.java.browse-ui`, and so
    the error, only when there is no `xdg-open` either. (On `arbace-for-java-26` v3: hand change
    16. The Go build leaves these namespaces out, D6.)

18. **`reduce` without an init on an `IReduceInit` that is not an `IReduce`** (2026-10-10):
    `(reduce + (eduction (map inc) (range 10)))` threw `ClassCastException: Eduction cannot be
    cast to IReduce` in some runs and returned 55 in others. `reduce` without an init goes to
    `coll-reduce` (`arbace/core/protocols.clj`) for anything not an `IReduce`, and
    `CollReduce`'s implementation for `IReduceInit` cast its argument to `IReduce` in its
    two-argument arity, as upstream's does (`clojure/core/protocols.clj`, also in Clojure
    1.12.6). An `Eduction` is an `IReduceInit`, an `Iterable` and a `Sequential`; when no class
    on its superclass chain has an implementation, `find-protocol-impl` picks among the matching
    interfaces with `pref` over the set `(supers c)`, a hash set of classes ordered by their
    identity hashes, so `Iterable` (the iterator, which works) or `IReduceInit` (the cast,
    which throws) won by chance: with the JDK's CDS or AOT archive the classes' hashes come
    from the archive and are stable, without it they follow the run (upstream Clojure 1.12.6
    returns 55 with its default CDS archive and throws with `-Xshare:off`; Arbace's jar returned
    55 with `target/arbace.aot` and threw without it, as on the seed). `iteration` (a `reify`
    of `IReduceInit` and `Seqable` only) threw every time, upstream too. The two-argument arity
    now calls `IReduce.reduce` only on an `IReduce`, and otherwise reduces through
    `IReduceInit.reduce` from a fresh sentinel object standing for no value yet: the first item
    replaces it, `f` sees the first two items first, an empty reducible gives `(f)` and a single
    item is returned without calling `f`, as `reduce` without an init promises; `reduced`
    stops it as before. So the result no longer depends on which implementation the hashes
    pick; the choice itself (`find-protocol-impl`, upstream's) is unchanged. Shared with the
    Go build, which embeds `protocols.clj` as it is (it returned 55 for the eduction and threw
    for `iteration`). Regression tests: `test/native/reduce_test.clj` (run by the bootstrap on
    stage 2) and cases in `test/oracle/forms/seqs.clj`, whose expected result
    for `iteration` (line 474) had recorded the exception. (On `arbace-for-java-26` from v4:
    hand change 17.)

    **A dialect divergence, not a bug fix** (recorded 2026-10-10, the user's decision): upstream
    does not support `reduce` without an init on an `IReduceInit` that is not an `IReduce`, by
    design. Alex Miller on clojure-dev (2017, "reduce and IReduce vs IReduceInit (and
    CollReduce)"): the `ClassCastException` is "your clue that you should implement IReduce or
    use an init value"; ask.clojure.org #11138 (2021): "eduction has always been implemented only
    with IReduceInit. The clojuredocs example is wrong." The run-to-run difference is upstream's
    CLJ-2656, "Protocol dispatch via interfaces is nondeterministic" (open since 2021; its patch
    sorts the interfaces by name, under which `clojure.lang.IReduceInit` would win over
    `java.lang.Iterable` and the eduction case would always throw). Arbace instead gives
    `reduce` without an init its documented meaning on every reducible: code relying on it
    works on Arbace and not reliably on Clojure (the reverse direction is unaffected: code that
    passes an init behaves the same). Listed under "Dialect divergences" below.

19. **Arbace's sources are `.ae` files** (2026-10-11, the user's decision of 2026-10-09; doc/
    AGENDA.md, "After the freeze", item 1): they hold forms Clojure cannot evaluate (the class
    forms, the Go build's Go forms), so the `.clj` extension misled. Every source of Arbace's
    own moved with `git mv` (688 files: `arbace/`, `go/`, `overlay/`, and Arbace's tests and
    test data under `test/`); kept `.clj`: what upstream Clojure runs as well (Clojure's suite
    and its libraries, copied and renamed by `bin/clojure-tests`; its runner
    `test/run_clojure_tests.clj`; the benchmarks' `test/bench/workload.clj` and
    `repl-session.clj`) and the frozen seed. The loaders: `RT.load` (and the Go build's
    variant, `arbace/lang/go/RT.ae`) looks for a namespace's `.ae`, then its `.clj` (so
    Clojure libraries still load), then its `.cljc`, beside its `__init` class as before; the
    `FileNotFoundException` names the four (`Could not locate x/y__init.class, x/y.ae, x/y.clj
    or x/y.cljc on classpath.`). `RT.doInit` loads `user.ae`, else `user.clj`. A stack frame
    counts as Clojure code (demunged by `arbace.main`'s and `arbace.repl`'s
    `stack-element-str`) for a file ending `.ae`, `.clj` or `.cljc`. `require`, `load`,
    `load-file`, `compile`, `*file*`, `:file` metadata and `arbace.repl/source-fn` follow from
    the loader (the namespaces' classes name `core.ae` in `SourceFile` and their vars
    `arbace/core.ae` in `:file`). Scripts run by path, whatever their extension. Not changed:
    `data_readers.clj`/`.cljc` (data, Clojure's convention), the reader's `:clj` feature.
    The Java forms tools (`arbace.classes.build`, the source path lookup `p/C.ae`, j2c's
    output, c2g, g2c) read and write `.ae` only; j2c's `_class` rule (SPEC §9.1) looks for a
    sibling `.clj` or `.ae`. The bootstrap's stage 0, the seed, reads `.clj` only: it compiles
    from `target/seed-view` ("The binary seed", above).

20. **Arbace's own version** (2026-10-11, the user's decision of 2026-10-10; doc/AGENDA.md,
    "After the freeze", item 3). `arbace/core.ae` gains `*arbace-version*`, a map read when
    `arbace.core` loads (never folded into a class, the Go build's image or an AOT cache):
    `:describe` (`git describe --tags --always --dirty` of the build's checkout; in a
    tarball, the describe `git archive` wrote into `VERSION`; `"unknown"` when neither),
    `:commit` (the full hash, nil when unknown) and `:dirty` (true when tracked files differed
    from the commit; false in a tarball; nil when unknown); and `(arbace-version)`, the
    describe. Both `{:added "arbace"}`. Its source: the system property `arbace.version` (the
    Go program sets it from its link-time `main.arbaceVersion`, doc/go/J2G-SPEC.md §10.6), else the
    resource `arbace/version.edn`, which `bin/build-arbace` writes into every stage (so into
    `target/arbace.jar`); both hold the map's text, from `bin/lib/version.bash`. The REPL's
    banner (`arbace/main.ae`, `repl-opt`) says `Arbace <describe> (<first 7 of the commit>)`
    in place of `Clojure 1.13.0-master-SNAPSHOT`. `*clojure-version*` and `(clojure-version)`
    are unchanged (hand edit 1), for the libraries that test them. The describe takes every
    tag: main descends from the freezes, so it reads `arbace-for-go1.27.1-v1-N-gHASH` until
    main has a tag of its own, which then wins as the nearest. `VERSION` holds `$Format:%H$`
    and `$Format:%(describe:tags)$` lines and `.gitattributes` gives it `export-subst`. Stage
    3 still equals stage 2 (one commit, one version file), the jar is reproducible per commit
    and dirty flag; the seed (stage 0) neither reads nor needs it. The gate's cached Go
    executable is keyed by its inputs, not the commit (bin/arbace-go, `gate_key`). Listed
    under "Dialect divergences".
21. **`data_readers.ae`** (2026-10-11, the user's decision): `arbace.core`'s
    `data-reader-urls` takes `data_readers.ae` at the class path's roots before
    `data_readers.clj` and `data_readers.cljc`, the order `RT.load` takes a namespace's
    sources (hand change 19); it is read as a `.clj` is (no reader conditionals). On the Go
    build the same code finds it on `ARBACE_PATH`. Tests: `test/native/version_test.ae`
    (JVM), `bin/arbace-go --smoke` (Go). Listed under "Dialect divergences".
22. **The store on the JVM: `arbace.box`, `ref:NAME` scripts, `ARBACE_PATH`'s store entries**
    (2026-10-12, the user's decision of 2026-10-11 that `arbace.box` runs on the JVM Arbace too;
    doc/go/BOX-NOTES.md, S3, amendment BX37). Not upstream code, but changes to two vendored
    files and two new namespaces of Arbace's own:
    - `arbace/box.ae`, `arbace.box`, until now the Go build's variant
      (`arbace/lang/go/ns/box.ae`, moved with `git mv`), is shared by both builds; its calls of
      `jdk.internal.jrt.HostStore` go through a host layer, `arbace.box.host`, with the same
      answers (0, or -1 to -5): on the JVM `arbace/box/host.ae`, the directory store over
      java.nio in the box monitor's format (refs under `FileChannel.lock` of `refs/.lock`, which
      the JDK takes as `fcntl(F_SETLKW)` over the whole file, the lock the monitor and jrt take;
      blobs and refs written to a temporary name and renamed, 0644; blobs held to their hash),
      and snapshots written byte for byte as Go's `archive/tar` writes jrt's (`SnapshotTar`),
      tars read as Go's reader does (USTAR, PAX, GNU long names); on the Go build its variant
      `arbace/lang/go/ns/box/host.ae`, over `HostStore`.
    - `arbace/main.ae`'s `load-script` takes `ref:NAME` (a script or an `-i` file: the source
      the store's ref NAME holds, `arbace.box/load-ref`), on both builds: the Go build's
      `main.subst.ae` no longer substitutes it.
    - `RT.load` (`arbace/lang/RT.ae`): a namespace found neither as a class nor as a source on
      the class path is looked for, last, in `ARBACE_PATH` as the Go build reads it (the user's
      decision with BX37: `ARBACE_PATH` works the same on all three): its entries in order,
      directories and store entries `store:PREFIX`, the `.ae` in all of them, then the `.clj`,
      then the `.cljc` (`RT.loadFromPath`, when `ARBACE_PATH` is set: it requires
      `arbace.box.host` and calls its `load-from-path`). A source the class path finds in one
      of `ARBACE_PATH`'s directories is left to that last resort too (`RT.inArbacePath`, in
      Java), so that an earlier store entry wins as natively. `bin/arbace-j` appends
      `ARBACE_PATH`'s directories to the class path (after `ARBACE_CLASSPATH`), for resources
      (`io/resource`, `data_readers.ae`), as the Go build's class loaders see them; store
      entries have no resources on the JVM (natively only `RT`'s own reads see them). The Go
      build's `RT` variant cuts both methods (its `pathResource` reads the entries itself).
    `arbace.box` is not AOT-compiled (it loads from its source, as on the Go build, where it is
    not in the image of prepared namespaces). Tests: `test/native/box_test.ae` (JVM),
    `bin/arbace-go --smoke` (the JVM's checks beside the native executable's, one directory
    used by both). Listed under "Dialect divergences".

23. **Standalone S4: the JVM's parts leave the sources** (2026-10-12/13, the user's decisions
    D4 and D13; doc/STANDALONE-NOTES.md, "S4: the JVM removed", amendments SA45, SA46,
    SA80-SA88). Main builds no JVM Arbace: ASM (`arbace/asm.ae`, `arbace/asm/`), the bytecode
    back end of `arbace/lang/Compiler.ae` (the emit methods, `ObjExpr`'s class generation, the
    ASM-typed fields, `SourceDebugExtensionAttribute`, `StaticInvokeExpr` and direct linking, the
    annotation hooks), `Compile.ae`, `DynamicClassLoader.ae`, `Intrinsics.ae` and the Java forms
    compiler's back end (`arbace/classes/{emit,compiler,shape,verify,build,boot}.ae`) are removed;
    the access flags are `arbace.classes.opcodes`, required as `Opcodes`. The Go build's variants
    with no JVM counterpart left became the sources: `genclass` (gen-class a no-op, gen-interface
    at run time), `core_proxy`, `main` (no `DynamicClassLoader` for the REPL's thread, its
    `repl-requires` `arbace.repl`'s, the error report printed with `prn`), `core/server`,
    `reflect/java` (`AsmReflector` a type whose reflection throws), `instant` (with the
    Timestamp part of `instant_timestamp`), `box/host`, `tls/host`, `core_bean`, `java/io`,
    `classes/{native,go,interp}`. `arbace.core` lost `descriptor`, `add-annotation` and its
    helpers; `defmodule` and `defpackage` do nothing. The namespaces the Go build left out are
    removed: `repl.deps`, `java.basis` (and `.impl`), `tools.deps.interop`, `java.browse`,
    `java.browse-ui`, `java.javadoc`, `inspector`, `xml`. The JVM's version of every file is on
    the branch `arbace-for-java-26`.
24. **Standalone S5: Go-build variants merged into their bases** (2026-10-13;
    doc/STANDALONE-NOTES.md, "After S4: the known issues", SA105, SA106). `arbace/lang/Var.ae`:
    `getThreadBinding` looks the binding up with `valAt`, not `entryAt` (no `MapEntry` per deref
    of a bound var; doc/go/SPEED-NOTES.md). `arbace/lang/Reflector.ae`: no `java.lang.invoke`,
    `java.util.stream` or `Proxy`: `canAccess` calls `Method.canAccess`, `instanceMethods`
    collects with a loop, `boxArg` adapts a fn to a functional interface with the native
    `adaptFn` (jrt's `AdaptFn`, J2G-SPEC §11). The Java forms' front end, which runs both on
    Go and on the frozen jar (repr/java, the edge): `types/lang` is `"arbace/lang"`; `env`'s
    reflection cache is a `HashMap`, and the constructors jrt's reflection omits for abstract
    classes come from the world's signatures; `analyze` takes the generic signatures from
    `arbace.classes.go` and does no source lookup when `arbace.classes.go/go-build?`
    (`arbace.lang.Compiler$CFGo` exists), else reflects as before. The files
    `arbace/lang/go/{Var,Reflector}.ae` and `arbace/lang/go/ns/classes/*.subst.ae` are removed.
    `RT`, `Main` and `Compiler`'s variants stay (S6 changes them).
25. **Standalone S6: the variants of `RT`, `Main` and `Compiler` merged into their bases**
    (2026-10-14; doc/STANDALONE-NOTES.md, "S6: the compiled build as the default", SA150).
    `arbace/lang/go/{RT,Main,Compiler,CompilerCode,ClassForms,CompilerAST}.ae` are merged into
    `arbace/lang/{RT,Main,Compiler}.ae` by `test/c2j/merge_variants.ae`, as text: a replaced
    member's text takes the base member's place, an added member goes at the end of its class
    in j2g's order, the comments before a variant's member go with it, each file's header goes
    (reworded) before its first member; two base comments that only said the variant replaces
    the member are dropped. The merged Java forms equal, as data with their type hints, the
    bases with the variants applied by j2g's `apply-variant` (checked for the three classes).
    The generated variants stay: `CompilerOps.ae` (`test/j2g/eval_ops.ae`) and
    `CompilerAOTFn.ae` (`test/c2j/gen_fns.ae`). The JVM's `RT`, `Main` and `Compiler` are on the
    branch `arbace-for-java-26`.
26. **goi's GR1: the packages of the table of compiled Go packages as namespaces** (2026-10-17;
    doc/go/GOI-SPEC.md §2.1, §5.5, §7.2, "As built: GR1"). `arbace/lang/RT.ae`: `load` of a
    resource base `go/...` that names a package of goi's table (`go/strings`) makes the
    namespace from the table, before any source (`arbace.lang.GoInterp/loadTable`, which
    requires `arbace.go` and calls its `table-ns!`). `arbace/lang/Namespace.ae`: a namespace may
    have a resolver (`setResolver`, an `IFn`) that makes its vars on demand (S9):
    `findInternedVar` and `getMapping` ask it for a symbol without a mapping, `getMappings` (so
    `ns-map`, `ns-publics`, `refer`) has it make all of them first and drops it; the class's own
    updates of its mappings read them directly (`mappings0`). `arbace/core_print.ae`: a Go value,
    of the class `arbace.lang.GoValue`, prints `#go` and the string of its `%#v` (S42). New in
    `arbace.lang` (Arbace's, no upstream counterpart): `GoInterp.ae`'s classes `GoInterp`,
    `GoFn`, `GoVar`, `GoType`, `GoValue`, `GoPanic`, `GoExit`; and the namespace `arbace.go`
    (`arbace/go.ae`) with the table's generator `arbace.go.table` (`arbace/go/table.ae`).
27. **goi's GR3: Go forms at the REPL** (2026-10-18; doc/go/GOI-SPEC.md §2.2, §2.3, S4, S6,
    "As built: GR3"). `arbace/lang/RT.ae`: the after-load hooks, `AFTER_LOAD` (an atom of a
    vector of fns of a resource's path and whether its load ended normally) and `afterLoad`;
    `toolSource` takes `arbace/go/` too (goi's checker, builder and REPL loaded from
    `ARBACE_PATH`'s checkout when it differs from the embedded source, as the tools are).
    `arbace/core.ae`: `load` calls `RT/afterLoad` when the load of each path ends, normally or
    not (in a `finally`); goi's REPL completes a Go package whose package file's load ended
    there. `arbace/lang/Compiler.ae`: `namespaceFor` of a symbol qualified `go` in a namespace
    named `go.*` that has no alias `go` requires `arbace.go` and aliases it `go` there (as
    `classForms` loads `arbace.classes` on the first Java form). New in `arbace.go`: the macros
    of Go forms (`go/package`, `go/file`, `go/func` ...); new namespaces `arbace.go.repl`,
    `arbace.go.build`, `arbace.go.run` (`arbace/go/`).
28. **goi's GR5: Go values in Arbace's protocols, Go panics in error reports** (2026-10-18;
    doc/go/GOI-SPEC.md GS7, GS10, §10.4, "As built: GR5"). `arbace/lang/RT.ae`: `seqFrom`,
    `countFrom`, `getFrom` (both arities), `nthFrom` (both) and `toArray` answer for a Go value (of the
    class `arbace.lang.GoValue`) through `GoInterp`'s `seqOf`, `countOf`, `getOf`, `nthOf`: a
    slice's or an array's elements, a map's entries, a struct's exported fields by keyword,
    read-only, converted by their Go types (GS7). `arbace/lang/Reflector.ae`:
    `invokeInstanceMethodOfClass`, `getInstanceField`, `invokeNoArgInstanceMember` and
    `invokeInstanceMember` of a Go value call its Go method (an interpreted type's, or a
    compiled type's through goi's table) or read its exported field (`(.Len buf)`, `(.-X p)`:
    GS10). `arbace/main.ae`: `ex-triage` reports a `GoPanic` in the cause chain as the error,
    at its innermost interpreted frame, not its cause (a run-time error's Java exception, GS11),
    so the REPL prints `Execution error (GoPanic) at go.demo/Div (REPL:8).` as §1.4 shows.
29. **goi's GR7b: `reify` of Go interfaces** (2026-10-19; doc/go/GOI-SPEC.md G13, "As built:
    GR7b"). `arbace/core_deftype.ae`: `reify` takes, among its specs, a Go interface of goi's
    table (a symbol naming a `GoType`'s var, `go.io/Reader`, `io/Reader` with an alias): such a
    spec's methods become fns of the object and the arguments (in a method's body, `recur`
    passes the arguments, not the object, as for a Java method), and the object implements
    `arbace.lang.GoReify` (new in `GoInterp.ae`), whose `goiReify` gives goi the reify type and
    the fns (`arbace.go/reify-type`, `reify-data`); `GoBridge` gains `reifyOf`. Without a Go
    spec, `reify` expands as upstream's.
30. **SL5: D6's namespaces back, embedded with their classes cut** (2026-10-24; REAP4,
    doc/FULL-SUPPORT-SURVEY.md, "As built: REAP4"; the user's RPS18 (b), EVAL-NOTES.md's SL5).
    `arbace/inspector.ae`, `arbace/xml.ae`, `arbace/java/browse.ae` and `arbace/java/javadoc.ae`
    are restored from main before S4 (`ac66b276^`, the `.ae` files item 23 removed; the JVM's
    are on `arbace-for-java-26`) and embedded in the Go build (`arbace.j2g.embed/excluded` no
    longer lists them): the classes they name and the world lacks (Swing, AWT, SAX,
    `arbace.lang.XMLHandler`) are cut classes (J2G-SPEC §4.1, amendment M3), whose members throw
    "not in the Go build". `inspector` and `xml` lose hand change 17's check of the JVM's module;
    `xml`'s `content-handler` is nil when its `XMLHandler` or its proxy of `ContentHandler`
    throws `UnsupportedOperationException` (the Go build: `parse` then throws at
    `SAXParserFactory`). `arbace.java.browse-ui` (a Swing window) stays out: `browse-url` reaches
    it only after the browser commands and `java.awt.Desktop` fail. Clojure's suite's `metadata`
    and `java.javadoc` namespaces run (`test/arbace-go-results.edn`).
31. **CDR3: gen-class at run time** (2026-11-06; doc/CLOJURE-DESIGN-REVIEW.md, CDR3, the user's
    decision of 2026-11-05). `arbace/genclass.ae`: `gen-class` (a no-op since item 23) expands to
    `(arbace.core/gen-class* 'OPTIONS)` (the options with `:impl-ns` the expanding namespace), which
    builds the class Clojure's `generate-class` builds (clojure/clojure `src/clj/clojure/genclass.clj`
    at `98d735fab02f`, the suite's revision: `filter-methods`, `non-private-methods`,
    `protected-final-methods`, `instance-methods`, `ctor-sigs`, `overload-name`, `find-field`,
    `validate-generate-class-options` ported, prefixed `gc-` where `core_proxy.ae` has a name) as a
    Java form (`defclass`) and defines it with the Java forms' interpreter, evaluated in the namespace
    `arbace.genclass`: the private static `Var` fields, the static initializer interning them and
    requiring the implementing namespace when it is not loaded, the constructors with `:init`,
    `:state`, `:post-init` and `:factory`, the forwarding methods (the var's fn, else the
    superclass's method or `UnsupportedOperationException` with Clojure's message), `:methods`
    (`:static` ones too), `:main`, `:exposes`, `:exposes-methods`. An interface's default method is
    set afterwards by `Compiler$CFGo/setMethod` for dispatch only, answering `Compiler$Dyn`'s super
    marker without a fn, so j2g's Dyn runs the default (the interpreter cannot call a world
    interface's `Iface.super`). Annotations are not written; a superclass the Java forms cannot
    extend gives a class of that name extending Object whose constructor throws. `gen-interface`
    resolves a hinted class name it cannot find as munged (`-` to `_`): Clojure's names it in the
    descriptor without loading it. Clojure's suite's `genclass` and `genclass.examples` run: 6 of 8
    tests pass, `protected-final-access` errs (a `ClassLoader` subclass), `gen-interface-source-file`
    is skipped (ASM).
32. **CDR2: the evaluator's primitive typing** (2026-11-06; doc/CLOJURE-DESIGN-REVIEW.md, CDR2 (a), the user's
    decision of 2026-11-05; Q1 (a) kept: no fn has a primitive interface). `arbace/lang/Compiler.ae`:
    `InvokeExpr.parse` types a call of a var whose arglist of the call's arity returns `^long` or `^double`
    (`FnMethod.primReturnCast`) as Clojure's `.invokePrim` of `IFn$...L` or `...D` types it, by analyzing it as
    `(arbace.lang.RT/longCast (f args))` (`doubleCast`), the inner call marked (`PRIM_CAST_KEY`) so that it stays
    a plain `invoke`, the form's and the var's metadata on the cast as Clojure puts them on `.invokePrim`; and
    `MethodExpr.checkTypedArgs`, called by `InstanceMethodExpr`'s and `StaticMethodExpr`'s constructors, types each
    argument of a primitive parameter as `MethodExpr.emitTypedArgs` does (`maybePrimitiveType`, so a tag that
    does not fit, `^int` on a long, throws Clojure's "Cannot coerce long to int, use a cast instead" when the
    call is analyzed: the evaluator emits nothing). So a `recur` of another type to a loop local bound to such
    a call warns, and compilation's `primitive-return-decl` and `incorrect-primitive-type-hint-throws` pass.
33. **CDR11's exposer: the world's protected methods** (2026-11-17). `arbace/genclass.ae`: `:exposes-methods`
    also takes the protected instance methods of the superclass chain that jrt's reflection does not list (a
    hand-written jrt class's member table holds its public members: `ClassLoader`'s `findSystemClass`), from
    the world's signatures' `:protected` as the Java forms' analysis reads them (`arbace.classes.go/protected-members`,
    JC4b), after reflection's (`gc-world-protected-methods`, with `gc-desc-types` and `gc-desc-class` over their
    descriptors); upstream's `protected-final-methods` finds them by `getDeclaredMethods`. So genclass's
    `ProtectedFinalTester` (CDR11: `ClassLoader` extendable) gets `superFindSystemClass`, and
    `protected-final-access` passes (checked on next's test build with the file loaded over the embedded copy).
34. **gen-class in an AOT program: the compiled class kept** (2026-11-18, queue 361). `arbace/genclass.ae`:
    `gen-class*` answers a class of the gen-class's name that the program holds compiled (`gc-compiled-class`:
    a namespace's class, not `arbace.lang`'s nor the JDK's, that no evaluation made, `Compiler$AST/dynamic`)
    instead of evaluating its Java form again (`gen-class-define`, the body before). In an AOT program c2j
    compiles the class the form defined while the program prepared (`arbace.c2j.main`'s `java-forms-classes`),
    and compiled code names it statically (`new`, casts, calls); evaluating the form again at load replaced the
    name by an interpreted class (jrt's `DefineDynamic` replaces a compiled namespace's class), so the name and
    the compiled code disagreed (`(instance? C x)` false for an `x` compiled code made). As upstream's gen-class,
    which does nothing when not compiling: the class is the compiled one. Evaluated twice at the REPL (an
    interpreted class), the form is evaluated again as before.
35. **gen-class in an AOT program: the default methods and the Var fields** (2026-11-19, queue 399).
    `arbace/genclass.ae`'s `generate-class` also makes the Java form an AOT program's class is compiled from
    (`::aot-form`): each default method of the `:implements` interfaces that no superclass method covers is a
    forwarding method, its var's fn else the interface's default (`(.m Iface/super ...)`, Iface the interface
    of `:implements` that has it), as upstream's class; `gen-class-define` evaluates the form without them (the
    interpreter cannot call `Iface.super`'s on an interface of the world, and a declared method answering
    `Compiler$Dyn`'s super marker would answer it to reflection: the fns for dispatch only stay) and, while the
    program records its units (`arbace.classes.native/compiled`), records the `::aot-form` in place of the
    evaluated one (`gc-record-aot-form!`), which c2j keeps. Before, the compiled class lacked the method and ran
    the default, not the impl-ns's fn (the suite's `interface-methods` at the AOT level). The form's class name
    carries `:arbace/gen-class`, by which j2g lists every member of the class in its member table with its
    modifiers (`arbace.j2g.model/gen-class?`, `arbace.j2g.out/member-tables`), as a program's own class's and the
    JVM's reflection: the private static `Var` fields (`foo_Object_int__var`, `toString__var`), which the suite's
    `name-munging` reads by `getDeclaredField`, were not in the compiled class's table.
36. **Fns and proxies under Java serialization** (2026-11-21, branch `clj-rows-1122`). `arbace/lang/Compiler.ae`:
    `Compiler$EvalFn` (an evaluated fn) and, through `test/c2j/gen_fns.ae`, `Compiler$AOTFn` and `AOTRestFn` (a
    compiled fn) have a protected `writeReplace` (inherited by ObjectStreamClass into the fn's class made at run
    time) answering a `Compiler$FnSer`: the fn's class name, its closed-over values (an evaluated fn's `closed`; a
    compiled fn's code object's fields, `Compiler$Dyn/aotValues`, jrt's `AOTValues`), its metadata, its kind and
    a variadic fn's required arity. `FnSer.readResolve` makes a fn of that class in the reading process: an
    evaluated fn from its `FnExpr`, kept weakly by the class's name when one of its fns was serialized; a compiled
    fn from the class `Compiler$AOT.fnClass` made (`fnClassNamed`) and a new code object holding the values
    (`Compiler$Dyn/newAOTBody`, jrt's `NewAOTBody` over the code object's Go type `AOTFnFields` records; c2j's
    `fn-wrap` now hands `AOT.fnClass` every fn's first code object, also one that closes over nothing, so that its type
    is recorded: a top-level `defn`'s fn, `+` closed over by `partial`), else `InvalidClassException`. As upstream, where the fn's compiled class is written with its closed-over fields and
    resolved by name, an evaluated fn's class only in the process whose DynamicClassLoader defined it: here the
    process that serialized one of its fns. Before, the stream met the evaluator's `FnExpr` (not serializable) or
    the compiled code object (not a Java object). `arbace/core_proxy.ae`: a proxy whose superclass or interfaces
    are Serializable gets private `writeObject` and `readObject` throwing `NotSerializableException` (its name),
    as upstream's `generate-proxy` emits them (`Compiler$Dyn/setMethod`, then `hideMethod` making them private,
    as ObjectStreamClass takes them only private). Clojure's suite's `serialization` (function-serialization)
    and the first assertion of java-interop's `test-proxy-non-serializable`, the oracle's
    `harvest/java_interop.ae:14`.
37. **`:load-ns` in a compiled deftype** (2026-11-21, branch `clj-rows-1122`). `arbace/c2j/emit.ae`'s
    `emit-deftype-class!`: a deftype declared `:load-ns true` gets a static initializer requiring the
    namespace of `deftype*`'s tag (else its class's package demunged), as upstream's `NewInstanceExpr.compile`
    emits into its `<clinit>` (CLJ-1208); `Compiler$AST/objx` gives c2j the node's `src`. So a compiled deftype
    made before its namespace is loaded binds its methods' vars (compilation's `clj-1208` at the AOT level;
    `bin/clojure-tests --aot` compiles the fixture `compilation.load-ns` just before `compilation`). The evaluator
    makes no class ahead of its namespace's load, so the eval level keeps the test by design (CDR8 (b)).
38. **`SecurityManager` a default import again** (2026-11-22, branch `clj-cdr-1122`; doc/CLOJURE-DESIGN-REVIEW.md,
    CDR14 (a), the user's decision of 2026-11-22): hand change 11 reversed. `arbace/lang/RT.ae`'s `DEFAULT_IMPORTS`
    has `SecurityManager` again, after `SecurityException`, as upstream's `RT.java` (`clojure/clojure` at
    `98d735fab02f`, the suite's revision): JDK 26 keeps the class (JEP 486 disables what it guards, its methods throw),
    and since clj-rows-1122 `java.lang.SecurityManager` is in the shipped world (`test/jrt/jrt_sources.ae`), so
    Clojure code naming it unqualified compiles as upstream's does. repr/clojure's rule `:security-manager`, which
    qualified it, is gone with it (doc/REPR-CLOJURE.md). The oracle's `native.ae:410`, which records the frozen v4
    jar's answer to `(ns-resolve (create-ns 'native.imports.fresh) 'SecurityManager)` (nil: v4 had hand change 11), is a
    known mismatch of main since v4 (`test/oracle/known-go-amd64-frozen.edn`); since 2026-11-23 (CDR14, the user) that
    case and `state_errors.ae:454` (a fresh namespace's map, 106 names, v4's 105) are dropped from the oracle's forms.
39. **The evaluator's fns with primitive signatures implement their primitive interfaces** (2026-11-22, branch
    `clj-cdr-1122`; doc/CLOJURE-DESIGN-REVIEW.md, CDR15 (a), the user's decision of 2026-11-22: doc/go/EVAL-PLAN.md's
    Q1 (b) in place of Q1 (a)). The analysis is unchanged (`FnMethod.primInterface` still nil: callers call `invoke`,
    CDR2's casts type them); what changed is the fn object. `arbace/lang/Compiler.ae`: `FnMethod.evalPrimInterface`
    computes the JVM's `primInterface` of a fixed arglist of at most 4 parameters (nil where the JVM raises a compile
    error: variadic, more parameters), kept as `FnMethod.evalPrim`; `Evaluator.fnClass` gives a fn with such methods a
    class made by `Dyn.defineProxyClass` over `Compiler$EvalFn` implementing those interfaces, its objects of EvalFn's
    DynSub type (`arbace.j2g.model/class-supers`; Dyn's methods for every interface of the world, the nominal check by
    the class's interfaces), made by the class's constructors (`ObjExpr.evalCtorF`, `evalCtorC`; `CodeRun.newFn`,
    `newFnClosed` in place of `new EvalFn`), each interface's `invokePrim` slot `Compiler$PrimInvoke` (the fn's
    `invoke`, the result converted to the primitive by Dyn's dispatch). A fn the Java forms compiler compiles
    (`arbace.classes.lower/lower-fn`, `arbace.classes.native/fn-class-form`: the class implements its IFn$ interfaces
    on the JVM) is an ordinary interpreted class extending AFunction or RestFn when it has primitive signatures
    (`arbace.classes.interp/make-klass`: not a `fnClass`, its objects of DynSub_AFunction or DynSub_RestFn, AFunction
    and RestFn among class-supers), so that its interpreted `invokePrim` is the interface's. A ^long fn of the REPL is
    an `IFn$LL` and `.invokePrim` on it runs, as on the JVM (the oracle's `native.ae:233`, `:234`, `:237`). EvalFn
    having a subclass (its DynSub type), j2g reads its fields through its class interface where the value is typed
    EvalFn, so the call path reads them where it holds the struct: `CodeRun.fixed` and `arity` take the fn's
    `FnExpr` (EvalFn's invoke methods pass their own `fe`), and a `Frame` keeps the fn's closed-over values from their
    first read in a call (`fnClosed`).
    **Its evaluated half withdrawn** (2026-11-23, branch `clj-1123`; CDR15 (b), the user's decision of 2026-11-23: it
    cost plain evaluated calls about 9%): `arbace/lang/Compiler.ae` is as before it (EvalFn a leaf, no `fnClass` proxy,
    `PrimInvoke`, `newFn`, `evalPrimInterface`, `Frame.fnClosed`; `CodeRun.fixed` takes the fn again), `Compiler$EvalFn`
    out of `arbace.j2g.model/class-supers`, `arbace.j2g.dyn`'s `defineFnField` as before: an evaluated `^long` fn is a
    plain fn again (Q1 (a): boxed, `invoke` converting). The Java forms half stays (`make-klass`, AFunction and RestFn
    among class-supers): a fn the Java forms compiler compiles is an `IFn$LL` whose `invokePrim` runs (the oracle's
    `native.ae:233`, `:234`, `:237`, which are such fns).

36. **A transient vector's empty root not kept** (2026-11-20, `j2g-chunks-1120`). `PersistentVector$TransientVector`'s
    `persistent` gives a vector of at most 32 elements (all in its tail, `shift` 5) `PersistentVector/EMPTY_NODE` as
    its root, as `create` and `adopt` do, in place of the transient's editable copy of the root: a copy of
    `EMPTY_NODE`'s 32 empty slots, which upstream keeps (on the JVM 144 bytes with compressed references; on Go 512
    bytes of interface words and the node and its `AtomicReference`). Every vector `mapv`, `vec`, `into` or `persistent!`
    makes through a transient kept one: a heap profile of j2g's world (doc/go/J2G-SPEC.md §4.1, "The run in bounded
    memory") found these copies a fifth of its in-use memory. The root of such a vector is never read (`tailoff` is 0
    up to 32 elements) and `cons`, `asTransient` and `pop` treat `EMPTY_NODE` as they treat the copy; no behaviour
    changes.

37. **`requiring-resolve` waits for another thread's load of the var's namespace** (2026-12-16, `resolve-race-1216`;
    upstream's CLJ-2735, open at the vendored revision). Upstream's `(or (resolve sym) (do (serialized-require ...)
    (resolve sym)))` takes no lock for its first `resolve`, so while one thread loads a namespace another can find a
    var interned and not yet bound: a compiled namespace's loader interns all its vars when its load starts (its
    `__init`'s constants, `Compiler$AOT`; on the JVM likewise), and a source's `declare` does. core-fix-1216's
    flat-compile met it on two workers ("Attempting to call unbound fn: #'arbace.c.cf2g/read-nodes", 3c31c879a's
    workaround). `*loaded-libs*` cannot tell that a load has ended: the `ns` form adds the lib before the namespace's
    definitions run. Now `load-one` marks the lib it loads (`loading-libs`: the loading thread and a latch released when
    the load ends, in a `finally`), and `requiring-resolve`, when its first `resolve` finds a var whose namespace another
    thread is loading, waits for that load (`await-load`) and resolves again; a var found otherwise is returned as
    before, and the path through `serialized-require` is upstream's. It does not wait on the loading thread itself (a
    load's own requiring-resolve, upstream's behaviour), nor while the caller holds the require lock (a load on another
    thread is then not a serialized one, CLJ-1876's, and could itself wait for the lock). Alternatives: trusting the first
    `resolve` only for a bound var (a bound fn that calls an unbound one of the same namespace still fails: the
    reproduction's `early`); only for a lib in `*loaded-libs*` (the `ns` form adds it first); always taking the require
    lock (every call waits for any load, unrelated namespaces' too, and a load that waits for a thread of its own which
    requiring-resolves deadlocks); a namespace's vars visible to other threads only after its load (Namespace's tables
    per thread, beyond a small change). The reproduction: `test/clojure/requiring-resolve-race.bash`.

40. **A nesting bound in the readers** (2026-12-19, queue 829, after-tag 39; branch `reader-bounds-829-1219`). Upstream's
    `LispReader` and `EdnReader` recurse once a nesting level, as on the JVM, where a deep text ends in a
    `StackOverflowError`; compiled into Go a goroutine's stack overflow is fatal (exit 2, nothing to catch; doc/go/J2G-SPEC.md
    §10.5), so `read-string` of a list 1,000,000 deep ended the process, the loader's and any REPL's fed such a text.
    `arbace/lang/LispReader.ae`: each macro reader `read` dispatches to, every macro character (a list, vector, map or
    set, a string, a character, a quote, a deref, a meta, a syntax-quote, an unquote, a `%`, a comment, a `#` dispatch
    with the reader it calls), is one level, counted per thread (`LispReader.NEST`, a `ThreadLocal` holding an
    `int[1]`, restored in a `finally`); past `LispReader/MAX_NEST` (100,000) levels the reader throws
    `LispReader/nestError`'s `ExceptionInfo`, "Reading nests 100001 deep, past the reader's bound MAX_NEST (100000)",
    its data `{:depth 100001 :max-nest 100000}` (with a `LineNumberingPushbackReader`, the loader's, wrapped as every
    reader error in a `ReaderException` with the line and column). `arbace/lang/EdnReader.ae`: the same count at its
    two dispatch sites (`read` and `readDelimitedList`, which dispatches to the collection readers without `read`),
    against the same bound and error. A text nested at most 100,000 deep reads as before; the round trip holds
    (printed back byte for byte at the bound). The bound counts read levels: the forms it admits nest at most as deep.
    - **Syntax-quote** (the review of 829, M1): its expansion turns each level of the form it quotes into up to five
      levels of the form read, `(with-meta (apply vector (seq (concat (list X)))) M)`, after the read's own count, so
      a syntax-quoted vector 100,000 deep read and then ended the process when printed or evaluated (stage 0: fatal at
      100,000, fine at 75,000 printed and 50,000 evaluated). `SyntaxQuoteReader/syntaxQuote` counts each level it
      expands as `LispReader/SQ_LEVELS` (5) levels against the same `MAX_NEST`, so its expansion nests at most about
      `MAX_NEST` deep, as a form read plain does: a syntax-quoted collection 19,998 deep reads (the backquote 1, the
      19,998 collections and the leaf 5 each: 99,996), one 19,999 deep is refused by name. Stage 0 reads, prints and
      evaluates the three shapes at 19,998 (a vector, a map, a list). The decision is the user's; built as recommended:
      (a) this, one meaning for the bound, a plain form readable to 100,000; (b) a bound of syntax-quote's own (say
      20,000 levels), refused the same way; (c) `MAX_NEST` at 20,000 for every form (still 5 times the deepest text
      read).
    - **Unquote** (the review of 835, M1): an unquoted form is not expanded but sits as deep as the levels expanded
      around it, so a text of sections, a backquote, ten `[` and a `~`, 8,329 times, read 99,948 levels by the count
      above and expanded to a form 333,160 deep, which stage 0's `eval` ended on with Go's fatal stack overflow. Each
      level read inside a syntax-quote now costs `SQ_LEVELS` (`LispReader/readCosting`, the cost in `NEST`'s second
      slot), an unquote's form 1 a level again, so the unquoted form's own levels count from the depth expanded around
      it: the largest such text read expands within the bound (at a bound of 1,000: 17 sections, 680 deep, where 80
      sections, 3,200 deep, read before) and the review's text is refused by name, by `read-string` and by the loader.
      The plain syntax-quoted shapes keep their bound (the expansion's count, above, is the stricter).
    - **The value** (the user's to rule; this is the recommendation). The deepest form the repository holds nests 499
      (`tamago/goroot/go/crypto/internal/fips140/nistec/fiat/p521_fiat64.ae`; next `jdk/forms/jdk/internal/util/regex/IndicConjunctBreak.ae`,
      461), the deepest the stores of `.tmp` hold that the tools read 3,707 (GHC's STG dump of
      `haskell-stg-progs/synthetic/primops-word` in the oracle packs; Cabal-syntax's 1,506); measured over every tracked
      `.ae`, `.edn`, `.clj`, `.cljc`, `.cljs`, `.row` and `.meta` file (19,028) and every `.ae`, `.edn`, `.clj` and
      `.cljc` file of the main checkout's `.tmp/shared`, `oracle-packs`, `ci-aot-lib`, `ci-musl`, `mine-wf`,
      `mlir-oracle` and `go-whim` (12,673) by a lexer counting the reader's levels as above (its second version, after
      the review's L1: the leaf readers at the deepest point count, `#{`, `#?(` and `#:a{` one level; checked against
      the evaluated reader on hand cases, `#(+ % (inc %))` 4). The JS corpora (`.tmp/js-corpora`, whose forms jsi
      writes and `read-string` reads, none stored) were measured on their text: the longest chain of binary operators
      1,499 (TypeScript's `tests/cases/compiler/binderBinaryExpressionStress.ts`), brackets a few hundred deep, so a few
      thousand levels of forms at most (not measured in forms). Stage 0's compiled reader (the seed's, no bound) dies at about
      500,000 nested lists, 450,000 metas or sets, 400,000 namespaced maps, 320,000 `#?(` conditionals and 205,000
      `#?@(... [` splices (410,000 levels), the stack's 1 GB limit; `EdnReader` at 1 to 3 million. 100,000 is 27 times
      the deepest text read and 3.2 times below the costliest path's fatal depth (the conditional).
      Alternatives: 10,000 (the evaluator's `MAX_DEPTH`, the Scheme reader's bound below; only 2.7 times GHC's deepest
      dump, which grows with a program's size); a bound on the stack itself, as `arbace.repr.rust.stack`
      reads past a red zone on a new thread: compiled code has no measure of its Go stack (`ensure-sufficient-stack`
      reads the evaluator's count of evaluated calls, which a compiled reader does not make), and a reader that grows
      past the stack reads a 1,000,000-deep text into a form that every recursive consumer after it (the printer, the
      compiler, `=` and `hash`) overflows on again, fatally; a bound refuses it at the door, one `ThreadLocal` read a
      level.
    - **repr/scheme's reader** (`arbace/repr/scheme/read.ae`, compiled into the executable since W2): the same failure
      at about 92,000 nested lists (`read-all`, which arbace/repr/scheme.ae, arbace/scheme/check.ae, expand.ae and psyntax.ae
      call, and CR10's attach layer on its branches, `arbace.attach.scheme/read-local` at 20c49b496, not on main); `max-nest` (10,000: the corpora's
      deepest text nests 49 deep), counted in `read-datum`'s state slot 3, refuses past it with the class `:nest-limit`
      (doc/scheme/SPEC.md §8, an Arbace refusal with no class of Chez's). 2,000 since leftovers-1222 row 25: stage 0
      evaluating the reader's source (newer than the seed's) ran out of the evaluator's depth near 3,330.
    - **The controls.** `test/clojure/reader-nest.ae`, in `bin/arbace-go`'s smoke test (go-smoke), on the built
      executable: each shape reads at `MAX_NEST` and is refused by name one level past it, through `read-string` and
      `arbace.edn`, a list 1,000,000 deep refused, the round trip at the bound, the loader's `ReaderException`, the
      syntax-quoted shapes read, printed and evaluated just inside the bound and refused one level past, syntax-quote
      with unquote (M1 of 835's review: the largest text of sections read within the bound and evaluated, one more and
      the review's text refused by name, by `read-string` and the loader); an executable
      without the bound ends at the 1,000,000 case with Go's fatal stack overflow, which only this run on a build can
      show. `bin/repr-scheme check`'s `nest-test` holds repr/scheme's (at a bound of 200, `with-redefs`). Where no
      build may run (the VM of 829), the changed classes were tested as evaluated copies renamed `LispReader829` and
      `EdnReader829`, their bound scaled down to 1,000 (the evaluator stops near 2,500 read levels): a mutant without
      the bound fails its judge there by the evaluator's catchable `StackOverflowError`, the process alive, and only
      stage 0's compiled reader, the base, shows the fatal exit 2.
    - **The survey** of every in-process recursive reader and printer, and whether each has a bound today:

      the probes ran on stage 0 (the seed's compiled code; a namespace `arbace/j2g/embed.ae` excludes loads from the
      checkout, evaluated), each a child process under an 8 GiB address limit, a text nested 100,000 and 1,000,000 deep;
      "fatal" is Go's stack overflow (exit 2), "caught" the evaluator's `StackOverflowError` (its 10,000 evaluated calls).
      Run through `bin/`, an embedded namespace whose source differs from the executable's copy is evaluated
      (`RT.toolSource`) until the next build.

      | reader or printer | runs | bound today | deep input |
      |---|---|---|---|
      | `LispReader` (`read`, `read-string`, the loader) | compiled | `MAX_NEST` 100,000, syntax-quote's expansion counted 5 a level (this change) | fatal past about 320,000 before it |
      | `EdnReader` (`arbace.edn`) | compiled | `MAX_NEST` (this change) | fatal past 1 to 3 million before it |
      | repr/scheme `read-all` (and CR10's `arbace.attach.scheme/read-local` over it, on its branches) | compiled | `max-nest` 10,000 (this change; 2,000 since leftovers-1222 row 25) | fatal past about 92,000 before it |
      | repr/c's parser (`arbace/repr/c/parse.ae`) | compiled | `*max-nest*` 4,000 (`StackOverflowError`, a `:panic` value) | refused |
      | repr/python (`native/parse-text`, `astjson/read-forms`) | compiled | the tokenizer's 200 brackets, the parser's `MAXSTACK` 6,000 | refused |
      | repr/go (`parse/parse-file`, go/parser) | compiled | go/parser's 100,000 | refused; the converter and printer not probed |
      | `pr`, `pr-str` (`arbace/core_print.ae`) | compiled | `*print-level*` (nil by default) | a list 300,000 deep prints; fatal from about 400,000 |
      | `arbace.pprint/pprint` | compiled | none | fatal at 1,000,000 (300,000 takes about 2 minutes) |
      | `hash`, `=` | compiled | none needed | 1,000,000 deep: fine |
      | j2g's `arbace.j2g.meta/read-json` | compiled | none | fatal at 1,000,000 |
      | repr/llvm `read-module` (`parse-type`, `parse-value`, `parse-md-value`) | compiled | none | fatal from 200,000 |
      | repr/llvm's type printer (`print/type-str`) | compiled | none | 100,000: over 200 s (quadratic) |
      | repr/cpp's native parser (`parse-cast-expr`) | compiled | none (sema's `max-analyze-depth` 4,000 after it) | fatal from 300,000; parentheses 100,000: over 300 s |
      | repr/clojure's `text/form-end`, `resolve-conditionals` | compiled | none | fatal from 300,000; `#?(` 100,000: over 200 s |
      | repr/rust's native parser | evaluated, `ensure-sufficient-stack` | none: each red zone a new thread | 20,000 parentheses: over 240 s |
      | repr/haskell `native/read-text` (and after-tag 45's parsing001.hs) | evaluated | the evaluator's | caught |
      | repr/java's parser | evaluated on stage 0; compiled in javac's tool executable | the evaluator's on stage 0, none compiled | caught on stage 0; not probed compiled |
      | repr/mlir `generic`, repr/wasm `text`, cargo's `read-json` | evaluated | the evaluator's | caught |
      | repr/ocaml (menhir's tables), repr/asm, repr/jvm, `arbace.tablegen` | evaluated | an explicit stack, lines, the class file's size | not probed |
      | repr/js | jsi, a separate program; its dump read by `read-string` | `MAX_NEST` | covered |
      | the printers of repr/c, cpp, python, go, haskell, wasm, mlir, jvm | compiled (c, cpp, python, go) or evaluated | none | not probed: their input is bounded by their readers or by `MAX_NEST` |

      A form read at `MAX_NEST` prints (`pr-str` holds to about 300,000), so the bound keeps the round trip; the others
      that end the process on a deep input are proposed as after-tag items, one each.

41. **A nesting bound in the printers** (2026-12-19, queue 835, after-tag 64 and 65; branch `pr-bound-835-1219`; its
    review's fixes the same day). Upstream's `pr` and `pprint` recurse once a level of the form, as on the JVM, where a
    deep form ends in a `StackOverflowError`; compiled into Go the goroutine's stack overflow is fatal (exit 2), so on
    stage 0 `pr-str` of a list between 300,000 and 400,000 deep, and `pprint` of one between 300,000 and 500,000 deep,
    ended the process (hand change 40's survey). Forms that deep do not come from the reader since hand change 40, but
    code builds them.
    - **`pr`** (`arbace/core_print.ae`): `print-sequential`, through which every collection prints (a list, vector, map
      or set, a record, a Java list, map or set, a tagged object's map, an atom's), counts its level in the private
      dynamic var `*print-nest*`, bound beside `*print-level*`; the levels that recurse outside it go through
      `print-deeper`, which counts, checks and binds the same way (the review's H1): a meta, one level deeper than its
      object as `^` reads (its map, or its `:tag`, so that a meta's meta counts too), a tagged literal's form, as `#`
      reads, and a reader conditional's form when it is not a collection (a conditional built of conditionals; the list
      of one read counts itself, as `#?(` reads one level). Past `print-max-nest` (100,000) the printer throws
      `print-nest-error`'s `ExceptionInfo`, "Printing nests 100001 deep, past the printer's bound print-max-nest
      (100000)", its data `{:depth 100001 :max-nest 100000}`, the reader's keys. A form nested at most 100,000 deep
      prints as before, byte for byte. `pr-str` returns nothing; `pr` to a stream leaves what it wrote before the
      refusal, as any error while printing does. The count is a binding, so a thread's own, and conveyed with the
      bindings (a `future` or an agent's action started while printing counts on from the printer's depth).
    - **`pprint`** (`arbace/pprint/pprint_base.ae`, `dispatch.ae`): `write-out`, called once for each object written,
      binds the same `*print-nest*` one deeper; a logical block refuses to open past `print-max-nest` (`level-exceeded`,
      through `check-nest`), and so does a reader macro, which `pprint` writes without a block (`pprint-reader-macro`:
      `'x`, `@x`, `#'x`, `~x`; H1), with the same error, "Pretty printing nests ..."; `write-out` itself refuses past
      the bound and one, a leaf's level, the backstop of a dispatch function of the caller's that recurses without a
      block. The count is the form's depth, as `pr`'s: a map's entries, which `pprint-map` prints each in a logical
      block of its own, and the parts of a code form are at their collection's depth whatever blocks print them
      (`*current-level*`, which counts blocks, would count a map twice); a meta is one level deeper than its object
      (`pprint-meta`, H1), an atom's map at the atom's level (`pprint-ideref`, the review's L1), and an object `pprint`
      hands to `pr` (`pprint-simple-default`: a Java list, a tagged literal, a symbol's meta) goes on from its own
      depth, so each counts as through `pr`. A refusal leaves what `pprint` wrote before it in the caller's writer, as
      `pr` does: at the bound of 100,000 about 100,000 characters (the review's L4). The cost is one dynamic binding a
      level, about 0.8 µs on stage 0 against pprint's 19 µs a level.
    - **The time per level** (item 65): `pprint` of a list is linear in the depth on stage 0, 1.9 to 2.3 s at 100,000
      and 5.9 to 6.6 s at 300,000 (cores 0-3, `GOMEMLIMIT` 6 GiB or none). The survey's 2 minutes at 300,000 came from
      the memory: `pprint`'s goroutine stack holds about 12 KB a level (a peak of 1.4 GB at 100,000, 3.8 GB at 300,000),
      and every garbage collection scans it whole, so under a memory limit below it the collector runs back to back
      (`GOMEMLIMIT` 1 GiB: 2.6 s at 100,000, 17 s at 200,000, 30 s at 300,000; 2 GiB: 13 s at 300,000). The bound keeps
      `pprint` at the depths where it is linear: 100,000 in 2 to 3 s, under a 1 GiB limit too. A form whose lines
      `pprint` breaks (a map in a map, `(a (a ...))`) writes text that grows with the square of the depth, each line
      indented to its level (4,000 deep: 8 MB in 12 to 20 s, about 1.5 µs a character, linear in the text): that is
      `pprint`'s format, unchanged.
    - **The value** (the user's to rule; this is the recommendation): (a) `print-max-nest` is the readers' bound,
      100,000, so every form the reader accepts prints: reader syntax never prints deeper than it reads (a `#(` counts
      two read levels and prints two; `^` two, the meta printed one deeper than its object; a syntax-quoted form's
      expansion is charged `SQ_LEVELS`, 5, a level and prints at most 4; an unquoted form inside it is read 5 a level
      deeper since the review's M1, hand change 40, where 829's reader had read a text of unquotes whose form nested up
      to 3.3 times deeper than its count, 333,160 for 99,948; `#=` and the data readers' functions return any value and
      are outside the promise). Stage 0's compiled printers print every shape of the test at 100,000 (a list, vector,
      map, set, a meta's map, a Java list; `pprint` a list, vector, set, and a map inside lists), so the bound is 3 to 4
      times below `pr`'s fatal depth (300,000 prints, 400,000 dies) and 3 to 5 times below `pprint`'s (300,000 prints,
      500,000 dies). Alternatives: (b) twice `MAX_NEST`, room for the forms `#=` and data readers build (`pprint` needs
      about 2.6 GB of stack at 200,000, and under a memory limit is no longer linear there); (c) no bound of the
      printer's own, the reader's bound alone (a built form still ends the process).
    - **Where the number lives** (the user's to rule; recommended): (a) a literal in `core_print.ae`,
      `test/clojure/print-nest.ae` checking it equals `LispReader/MAX_NEST`: the file then runs on any runtime, stage
      0's from today's seed among them, whose `LispReader` lacks the field and analyzes
      `arbace.lang.LispReader/MAX_NEST` as a static method call that throws on every print; so the change was tested
      there evaluated, as it is. (b) the field itself, one place for the number: a build compiles `arbace.core` with c2j
      on the program it first builds from the checkout's Java forms (`bin/arbace-go`, the namespaces "prepared" before
      j2g's second run), whose `LispReader` has the field, and stage 0 never loads `arbace.core` from the checkout
      (`RT.toolSource` covers the tools only), so it would compile; it can follow the next seed.
    - **The refusal's kind and wording** (the user's to rule; recommended): (a) an `ExceptionInfo` as the reader's, the
      same data keys, the message naming the printer ("Printing", "Pretty printing"), the depth and the bound.
      Alternatives: (b) print `#` past the bound, as `*print-level*` does: no error, but a text that no longer reads
      back as the form, silently; (c) a `StackOverflowError`, what upstream ends in on the JVM: catchable, but no data
      and no name for the bound.
    - **The controls.** `test/clojure/print-nest.ae`, in `bin/arbace-go`'s smoke test (go-smoke), on the built
      executable (81 checks at its bound of 100,000): `pr-str` prints a list, vector, map, set and record at the bound
      byte for byte and refuses each one level past it by name, `pprint` a list, vector and set (a map and a record
      under a bound of 2,000 or less, its text folded), `pprint`'s code dispatch refuses, a meta's map, an atom's (at
      the bound and past it, through both) and a Java list count a level (a Java list within `pprint` refused by `pr`),
      a map inside lists prints at the bound through both; H1's chains, a meta's meta, a `:tag`'s, a tagged literal's, a
      conditional's, quote, deref, var and unquote, print at the bound through `pr` and are refused one level past and
      at 1,000,000 through both; a dispatch function of the caller's is stopped by `write-out`'s backstop (at a bound
      of 1,000: the function is evaluated, and the evaluator stops at 10,000 calls); `pprint`
      takes under a minute at the bound, `*print-level*` cuts as before, a list 1,000,000 deep is refused by both and
      the process goes on, the bound holds on another thread, both print again after a refusal, `*out*` is the stream it
      was (the checks print on it), and the bound equals `LispReader/MAX_NEST`. An executable without the bound ends at
      the first 1,000,000 case with Go's fatal stack overflow. Where no build may run (the VM of 835), the changed
      functions were evaluated over stage 0 (`core_print.ae` loaded whole; `pprint`'s `write-out`, `check-nest`,
      `level-exceeded`, `pprint-reader-macro`, `pprint-meta`, `pprint-ideref` and `pprint-simple-default`, the dispatch
      functions registered again in both tables), the bound set to 1,000 (the evaluator's 10,000 calls stop an evaluated
      printer near 2,000 levels of maps), and judged by the test with its bound from the environment (84 checks there:
      the map and record in `pprint` four more, the bound's equality with the field left to a build): the branch passes
      all 84; round one's tip (f8d60bdd2), evaluated the same way, fails 27 (H1's chains, L1's atom, the meta one level
      deeper); stage 0's compiled printers, the base, refuse none past the bound and die at 1,000,000 (exit 2); eighteen
      mutants each fail it: round one's eight, the review's three (a meta uncounted, `write-out` without its `finally`,
      now caught by name since the checks print on the original stream, a record uncounted) and seven of the fixes' (a
      `:tag`, a tagged literal and a conditional uncounted, a reader macro and a `pprint` meta unchecked, no backstop,
      an atom two levels). The reader's change (M1) is judged 829's way: the branch's `LispReader829`, evaluated at a
      bound of 1,000, passes `test/clojure/reader-nest.ae` (48 checks) and 829's own judges; f8d60bdd2's fails the
      sections' check (80 read, 3,200 deep), and so do the two mutants (no cost inside a syntax-quote; the unquote's
      cost not reset, which reads an unquoted list only 188 deep).

42. **A static method of a non-public class called as it is** (2026-12-21, item 344, branch `java-repl-344-1221`; built
    on the branch's recommendation, **ruled by the user, 2026-12-21: call it**; item 347, an instance method of a
    non-public class: **keep upstream's refusal**, the user, 2026-12-21). `arbace/lang/Reflector.ae`'s `selectMatchingMethod` looks
    for an accessible base's method (`getAsMethodOfAccessibleBase`) for an instance method only; a static method it
    chose is called as it is. Upstream looks for one for a public static method of a non-public class too, from the
    context class of a static call, which is nil: a `NullPointerException` (`getInterfaces` of null), on the JVM as on
    Go (the frozen v4 jar on 2026-12-21: `(def d (jn.B/four))`, a call whose overload is chosen when it runs,
    `Reflector/invokeStaticMethod`). On Go every call of such a method came to it: the evaluator's (`CodeHostStatic`,
    `Evaluator.directOk` sending a method of a non-public class to Reflector; `CodeHostStaticReflect`;
    `StaticMethodExpr.eval`) and c2j's (`emit-static-method`: such a method is not `direct-static?`), so that
    `(. B four)` and `(B/four)` threw where `(.invoke (.getMethod B "four" ...) nil ...)`, `B/sf` and `(B. 5)` answer.
    On the JVM the compiled call fails the JVM's access check instead (`IllegalAccessError`: the eval class is of
    another runtime package) and `Method.invoke` too (`IllegalAccessException`); jrt checks no access, and Arbace now
    calls the method, as it reads a static field of such a class and calls its constructors (below, "Dialect
    divergences"). An instance method of a non-public class keeps upstream's rule: called through an accessible base's
    method, else refused (`Can't call public method of non-public class`). The check: `bin/arbace-go`'s smoke (the
    step go-smoke), "Java forms: public static methods of non-public classes, called directly".
43. **`ex-info`'s stack trace is made when it is asked for** (2026-12-24, branch `exinfo-lazy-1224`). Upstream's `ex-info` takes its
    own frames off the new exception's trace by `elide-top-frames` (`getStackTrace`, `drop-while`, `setStackTrace`), which makes
    the whole trace of every exception; on jrt that was about nine tenths of an `ex-info`'s time (0.8 ms at 25 frames, 3 ms at 112, where the
    exception alone takes 0.08 and 0.2), paid by every front that throws one as control flow. Now `arbace/lang/ExceptionInfo.ae`'s
    constructor asks jrt (`elideTop`, a private native; `Throwable.ElideTop`) to leave the leading frames of `arbace.core$ex_info`
    out of the trace when it is made, on first use; `elide-top-frames` is gone. The trace is the same frame for frame, however it is
    asked for (test/clojure/ex-info-trace.ae, in `bin/arbace-go`'s smoke). The one difference: a direct `(ExceptionInfo. ...)` asks for
    it too, which has no such leading frames.

## Dialect divergences

Where Arbace behaves differently from upstream Clojure on purpose, beyond the renaming
(`clojure.*` → `arbace.*`) and Java 26: code written for one may not behave the same on the
other. The list for repr/clojure, the Clojure → Arbace translator (doc/REPR-CLOJURE.md, which says per entry
which rule answers it or why none can), and for anyone porting code. Included: differences in what code computes, prints or can name;
the runtime-visible renames are listed once, as repr/clojure's mechanical part.

- **`reduce` without an init on an `IReduceInit`-only reducible** (hand change 18; on
  `arbace-for-java-26` from v4, hand change 17): Arbace reduces it, seeded with the first item;
  upstream throws `ClassCastException` by design, or, for `eduction`, works or throws depending
  on the JVM's class archive (CLJ-2656).
- **A text nested past 100,000 levels** (hand change 40): `read`, `read-string` and `arbace.edn`'s readers refuse it
  with an `ExceptionInfo` naming the depth and the bound (`{:depth 100001 :max-nest 100000}`), and a syntax-quoted form
  past 19,998 levels (its expansion counted 5 a level, and each level read inside it, an unquote's form 1 a level);
  upstream reads it while the thread's stack lasts, then throws
  `StackOverflowError`.
- **A form nested past 100,000 levels prints by refusal** (hand change 41): `pr`, `pr-str` and `pprint` refuse it with
  an `ExceptionInfo` naming the depth and the bound (`{:depth 100001 :max-nest 100000}`); upstream prints it while the
  thread's stack lasts, then throws `StackOverflowError`.
- **A multimethod's ambiguity message** (hand change 14) names two classes in the order of
  their names, not of the method table.
- **`bean`** (hand change 15) ignores explicit `BeanInfo` classes: for `javax.swing.JLabel` it
  lists all of `java.awt.Component`'s properties.
- **Optional modules** (hand changes 16, 17; the JVM's, on the branch `arbace-for-java-26`: on
  main since S4 there is no runtime image, the Go build holds `java.sql.Timestamp`, and the three
  namespaces are removed, below, "Without the JVM"): without `java.sql`, `#inst` still reads (to a
  `java.util.Date`; upstream then has no `#inst`); without `java.xml` or
  `java.desktop`, `arbace.xml`, `arbace.inspector` and `arbace.java.browse-ui` throw an
  `UnsupportedOperationException` naming the module when loaded.
- **Source files** (hand change 19): Arbace's own sources are `.ae`; a namespace loads from
  its `.ae` before its `.clj` (a library may ship both: Arbace takes the `.ae`), and the
  not-found message names four files.
- **Names `arbace.core` adds** (hand change 3 and the Java forms since): the Java forms'
  macros and operators (`return`, `switch`, `label`, `lambda`, `bit-and-int`, ..., marked
  `{:added "arbace"}`) are public in `arbace.core` and referred into every namespace: a file
  defining a var of one of those names replaces the referral with a warning (`return already
  refers to: #'arbace.core/return`; test.check's `generators` defines `return`), where
  upstream, which has no such var, is silent.
- **The REPL's banner and `*arbace-version*`** (hand change 20): the banner says `Arbace
  <git describe> (<short commit>)`, not `Clojure <version>`; `arbace.core` has
  `*arbace-version*` and `arbace-version` (a name upstream lacks: a library defining its own
  `arbace-version` in a namespace referring all of core gets a warning), and the system
  property `arbace.version`, when set, overrides the version on the JVM too.
  `*clojure-version*` is upstream's.
- **`data_readers.ae`** (hand change 21) at a class path root is read, before
  `data_readers.clj` and `.cljc`; upstream ignores it.
- **The store** (hand change 22): `arbace.box`, a namespace upstream lacks; `arbace.main`
  takes `ref:NAME` for a script or an `-i` file (upstream would look for a file of that name);
  with `ARBACE_PATH` set, a namespace the class path lacks is looked for in its directories and
  store entries before `require` fails, and a source of the class path inside one of its
  directories loads in `ARBACE_PATH`'s order.
- **Runtime-visible names** (hand change 2, step 4's cleanups): agent, socket server and process
  thread names, the error report files' prefix and the proxy methods (`__initArbaceFnMappings`
  and the rest, the field `__arbaceFnMap`) say `arbace`, not `clojure`.
- **A public static method of a non-public class** (hand change 42; ruled by the user, 2026-12-21: call it) is called
  from any namespace, as its static fields are read and its constructors called: on the JVM the compiled call fails
  the JVM's access check (`IllegalAccessError`), and a call through upstream's Reflector throws a
  `NullPointerException`.
- **`reify` of Go interfaces** (hand change 29): `reify` accepts a Go interface of goi's table
  among its specs (upstream has no Go); its object is also an `arbace.lang.GoReify`.
- **Without the JVM** (hand change 23, D13): `gen-class` defines its class when evaluated, not
  when compiling (since hand change 31; until then it did nothing and `ns`'s `:gen-class` was ignored); `compile` writes no class files; interfaces, protocols' interfaces, proxies and
  deftypes are made at run time with no class file, so annotations in their metadata are carried
  by none; `add-classpath` throws, `*loader*` is nil, and no `DynamicClassLoader` exists;
  `:direct-linking` is ignored; `arbace.reflect`'s `AsmReflector` throws; the namespaces
  `arbace.repl.deps`, `arbace.java.basis`, `arbace.tools.deps.interop` and
  `arbace.java.browse-ui` do not exist; `arbace.java.browse`, `arbace.java.javadoc`,
  `arbace.inspector` and `arbace.xml` exist (since hand change 30), their Swing, AWT and SAX
  classes cut.

## Spec (2026-10-07)

The seed stubbed clojure.spec out of the baseline (journal, 2026-10-06), so 32 assertions of
the suite, which expect spec's messages, failed on the baseline and on the stages. Arbace now
vendors spec and behaves as upstream Clojure with it: macro calls are checked against
core.specs at macroexpansion, `ex-triage` and the REPL print spec's explanations, `doc` shows
specs. The frozen `clojure/` keeps the stub.

**Vendored** (`bin/vendor-spec`, which replays it into `.tmp/vendor-spec/`; on the branch
`arbace-for-java-26` only): the versions
upstream Clojure `98d735fab02f` depends on in its `pom.xml`, from their repositories at those
tags (the `.clj` sources equal those in the Maven jars, checked with `cmp`):

| library | tag (commit) | files | vendored as |
|---|---|---|---|
| https://github.com/clojure/spec.alpha | `v0.6.249` (`3d1efb353b8a95c699b4051ba8273568c21f874e`) | `src/main/clojure/clojure/spec/alpha.clj`, `gen/alpha.clj`, `test/alpha.clj` | `arbace/spec/alpha.ae`, `gen/alpha.clj`, `test/alpha.clj`: `arbace.spec.alpha`, `arbace.spec.gen.alpha`, `arbace.spec.test.alpha` |
| https://github.com/clojure/core.specs.alpha | `v0.6.133-alpha10` (`75875946b7e827a1cec91ce645d5e1dcfc475e49`) | `src/main/clojure/clojure/core/specs/alpha.clj` | `arbace/core/specs/alpha.ae`: `arbace.core.specs.alpha` |

Both are EPL-1.0 (`LICENSE.md` says which files). `arbace.j2c.rename/vendor-lib!` renames path
and text and adds an origin comment after each file's notice. The renaming rules gained
`clojure.spec` as a prefix (`clojure.spec.alpha`, `.gen.alpha`, `.test.alpha`,
`:clojure.spec.alpha/problems`, `clojure/spec/alpha`, the system properties
`clojure.spec.check-asserts`, `clojure.spec.skip-macros`, `clojure.spec.compile-asserts`) and
the namespace `clojure.core.specs.alpha`; the suite is renamed with the same rules, so it
expects `arbace.spec.alpha`'s keywords and `arbace.core/let`'s spec errors. `clojure.test.check`
(spec's optional generator library, loaded lazily by `arbace.spec.gen.alpha` as upstream) keeps
its name.

**One hand edit** in the vendored files: `arbace/spec/gen/alpha.ae` excludes `return` from
`arbace.core` (`:refer-clojure :exclude`), since `arbace.core` has the Java form `return` and
`gen/return` would replace it with a warning on every load. (test.check's
`clojure.test.check.generators` gives the same warning; it is not vendored and stays as it is.)

**Un-stubbed** (upstream's code, renamed; compare upstream `98d735fab02f` with `clojure/`):

- `arbace/main.ae`: `(:require [arbace.spec.alpha :as spec])`; the REPL binds
  `arbace.spec.alpha/*explain-out*`; `ex-str` prints the explanation of a spec error
  (`with-out-str` of `spec/explain-out`) for macro syntax errors and instrumented calls; the
  core namespace list names `arbace.spec.*`.
- `arbace/repl.ae`: `(:require [arbace.spec.alpha :as spec])`; `doc` prints a fn's spec
  (`spec/get-spec`) and documents a spec given a keyword (`spec/describe`).
- `arbace/lang/RT.ae`: `instrumentMacros` is `(not (Boolean/getBoolean
  "arbace.spec.skip-macros"))`, not `false`; `checkSpecAsserts` reads
  `arbace.spec.check-asserts`.
- `arbace/lang/Compiler.ae`: `ensureMacroCheck` loads `arbace/spec/alpha` and
  `arbace/core/specs/alpha` and finds `arbace.spec.alpha/macroexpand-check`; `SPEC_PROBLEMS` is
  `:arbace.spec.alpha/problems` (these strings had been left unrenamed).
- `arbace/lang/Compile.ae`: `(RT/load "arbace/core/specs/alpha")` before compiling, as upstream
  `Compile.java` ("force load to avoid transitive compilation during lazy load"; one of the two
  seed fixes had dropped it from `clojure/`).

**Build** (`bin/build-arbace`): after the stage's namespaces, a second `arbace.lang.Compile`
run compiles `arbace.spec.alpha`, `arbace.spec.gen.alpha`, `arbace.spec.test.alpha` with
`-Darbace.spec.skip-macros=true`, as spec.alpha's own `pom.xml` compiles its jar, and then
`arbace.core.specs.alpha`, which upstream ships as source: compiled, the first macro call of a
session costs about 40 ms instead of loading it from source. A separate run because `Compile`
loads core.specs (and so spec) before compiling; compiling spec in that JVM would reload it and
redefine its protocols under the specs core.specs has registered. The main run so compiles the
core namespaces with macro checking on, as upstream's build does. Each stage: 5,625 classes
(815 class-form classes, 4,810 namespace classes, 534 of them spec's), stages 1, 2 and 3
byte-identical, all verified; the jar has 5,890 entries, the AOT cache is 39 MB.
`bin/arbace -e 1` launches as before (about 0.18 s, the time within noise; `arbace.main` now
loads `arbace.spec.alpha`, as upstream's does); `-e "(let [a 1] a)"`, the first macro, takes
about 40 ms more (core.specs and the check).

Running a stage after editing `arbace/spec/**` or `arbace/core/specs/alpha.ae` without
rebuilding loads the edited namespace from source with macro checking on, which can trip
`Cyclic load dependency` (spec's `ns` form triggers the check, which loads core.specs, which
requires spec): rebuild, or run with `-Darbace.spec.skip-macros=true`. Upstream has the same
property; it ships spec compiled.

**The suite**: `test/arbace-results.edn` is the reference for Arbace's stages, and
`bin/clojure-tests` uses it by default in rename mode (`CLOJURE_TESTS_RENAME=arbace`): all
passing, 83 namespaces, 809 tests, 20,750 / 20,750 assertions, test.generative 27 / 27, as
upstream's control run. `test/baseline-results.edn` stays the frozen baseline's reference (the
default run of `bin/clojure-tests`), with its 32 spec failures. Result on stages 1 and 2:
20,750 / 20,750, no regressions. spec.alpha's own tests (its `src/test/clojure`, renamed, with
the renamed test.check 1.1.3) pass on stage 2: 13 tests, 174 assertions.

## The binary seed (2026-10-08)

(Replaced at standalone S4, 2026-10-12, by the Go-source seed `seed/arbace-seed-go.tar.xz`:
doc/STANDALONE-NOTES.md, "S4: the Go-source seed" and "S4: the JVM removed". The jar and
`bin/seed`'s jar modes are on the branch `arbace-for-java-26`.)

After the freeze (doc/FREEZE.md), main's stage 0 is no longer the frozen `clojure/` but a binary
seed, as Go bootstraps from a previous Go toolchain: `seed/arbace-seed.jar`, the
`target/arbace.jar` that `bin/build-arbace` makes at the tag `arbace-for-java-26-v1` (commit
`38a652d`), committed in the repository and pinned by its SHA-256 in
`seed/arbace-seed.jar.sha256` (sha256sum format):

    561b4cc5f5a340b9da5ee07f7d2c193017890e1a5799396dbb901131b1239f4d  arbace-seed.jar

**What it is.** A Clojure runtime under `arbace.*` (7.5 MB, 6,023 entries): stage 2's classes at
the freeze (the Java forms of `arbace.lang`, `arbace.asm`, `arbace.java.api`, and the
namespaces AOT-compiled with direct linking, the Java forms compiler `arbace.classes` and spec
included) and the tag's `arbace/*.clj` sources; its main class is `arbace.lang.Main`. It holds
code under the licenses of the `arbace/` files it comes from (`LICENSE.md`).

**How it is made.** In a fresh worktree of the tag: `find clojure -name '*.class' -exec touch
{} +`, then `bin/build-arbace`; its `target/arbace.jar` is the seed. The jar is reproducible
(fixed entry order, times and manifest; "Compiled namespaces, the jar and the AOT cache" above):
built so on 2026-10-08 it had the hash above, the same as the jar the freeze commit had built in
the main checkout before. The JDK it was built with: OpenJDK 26.0.2.1 (a jdk26u build).

**How it is checked.** `bin/seed --check` compares the committed jar with the pinned hash (and
`bin/build-arbace` does the same before using it, failing on a mismatch). `bin/seed --verify`
rebuilds the jar from the tag, in a temporary worktree `.tmp/seed-verify` (removed afterwards),
and checks that the rebuilt jar has the pinned hash: the seed is exactly the tag's jar, so it is
derived from the recorded sources, not trusted as a binary. (The tag still holds `clojure/`,
which its own build needs as its stage 0; the chain thus goes back to the frozen baseline.)

**How stage 0 works now.** `bin/build-arbace` runs the seed from the jar alone:

    java -cp seed/arbace-seed.jar arbace.lang.Main -e "(require 'arbace.classes.boot)
      (arbace.classes.build/-main ROOT target/stage1 arbace/lang arbace/asm ...)"

The seed's own `arbace.classes` (the compiler as it was at the freeze, AOT-compiled into the jar)
compiles the checkout's Java forms into `target/stage1`, reading them as files under ROOT;
then, as at every stage, stage 1's runtime AOT-compiles the checkout's namespaces into
`target/stage1`. Stage 1 builds stage 2 and stage 2 builds stage 3 as before.

Since the `.ae` rename (hand change 19) ROOT is `target/seed-view`: the seed's compiler lists a
package's Java forms as its `*.clj` files, and the checkout's are `*.ae`, so `bin/build-arbace`
makes a mirror of the five package directories whose `.clj` files are symbolic links to the
`.ae` sources (the seed stays as it is). The Java forms compiler writes no `SourceFile`
attribute, so the view's names leave no trace in stage 1's classes. Stage 1's namespaces are
compiled by stage 1's own runtime, which reads the `.ae` sources directly, as stages 2 and 3
do.

Nothing of the checkout is on the seed's class path. That matters because of `RT.load`: it takes
a namespace's `__init` class only when the class is strictly newer than the source found on the
class path. In the jar the sources are dated 2000-01-01T00:00:00Z and the classes ten seconds
later, so with the jar alone (or first) on the class path each namespace finds the jar's own
source and its own newer class, and loads the class. With the checkout ahead of the jar, the
checkout's sources (newer) would win, and the seed would compile today's `arbace/*.clj` with its
compiler instead of running its own namespaces (checked with `-verbose:class`: `arbace.core__init`
then is not loaded, and the start takes 4.4 s instead of 0.8 s). Extracting the jar into a
directory with fresh file times was the alternative; it would work too, but adds a copy whose
times must be managed, while running the jar alone uses exactly the bytes the hash covers.

`arbace.classes.boot`'s stage-0 path (reading `arbace.X` as `clojure.X` on the frozen runtime) no
longer runs in the bootstrap: the seed is an Arbace runtime, so boot takes its stage-1 path.

**Stage 1 and stage 2.** Stage 1 is the current sources compiled by the seed's compiler; stage 2
and stage 3 by the current compiler. Stage 2 = stage 3 stays the hard check (the fixpoint).
Stage 1 = stage 2 is reported but no longer required: it holds as long as the compiler's output
for these sources has not changed since the freeze, and breaks legitimately when it does (as
Go's toolchain1 differs from toolchain2). On 2026-10-08 `arbace/` is unchanged since the tag, so
stages 1, 2 and 3 are byte-identical, all 5,756 classes, and the built `target/arbace.jar` equals
the seed byte for byte. Compiling stage 1's Java forms takes about 14 s with the seed, against
about 22 s on the frozen `clojure/` (whose stage 0 loaded the compiler from source).

**When the seed must move.** The seed must be able to compile the current Java forms: as with
Go's minimum bootstrap toolchain, if the Java forms come to use a construct the seed's compiler
does not know, either the change waits or the seed is replaced by a newer reproducible jar (a
new tag), recorded in the journal with its hash.

## Step 4's open decisions, all taken

1. (decided, above) `arbace.clj` and the class `arbace.main`.
2. (decided, above) the leftover `clojure` identifiers.
3. (done, `9cfc9b9`) `CLAUDE.md`'s layout section names the vendored tree and
   `bin/build-arbace`.
4. (done, item 3 of "After vendoring") the Java forms native at stage 1.
