# j2g's translation cache, and j2g on the Mac against the host: survey (write-ahead)

The task (queue 657, 2026-12-10): j2g's whole-program runs take most of every key window. At window-1210 the host (an AMD
EPYC 7763 VM, 64 vCPUs, `J2G_JOBS` at most 16) spent 5,089 s of the gate build's 7,316 s in j2g (893 s, then 1,704 s for
the shipped program and 2,492 s for the test build) and 6,280 s of javac's tool's 8,076 s (3,176 s and 3,104 s, its two
passes): about 11,400 s of j2g per key window. Part A asks whether a translation cache can cut that, and what cheaper
levers come first. Part B is the user's question: "esp. i am curious if mac performs better for this task, though having
less cores, but more memory bandwidth". It measures j2g on the Mac VM and gives the host a script for the same runs.

**The conclusion (§9): the least time within reasonable memory.** Raise `J2G_GOMEMLIMIT` from 20 to 30 GiB (declaration
35) on the host now, and to 36 GiB (declaration 41) where the job may run nearly alone (the night's builds, the Mac); run
every j2g pass compiled (E = 0: J2C2 for the gate build's later passes, a re-seed cadence, J2C3, for the first); then
unit-local names and the cache (J2C4-J2C8). Measured on the Mac's program pass (47,131 classes, 16 jobs): 1,353 s at
20 GiB, 1,108 s at 24, 570 s at 30 and 376 s at 36, the same bytes at every limit; j2g evaluated costs 1.33 times the wall
at 36 GiB (1.74 times outside the collector) and prints the same bytes; a cache hitting 71% or 95% of the classes would take
376 s to about 222 or 169 s (a model). The pass is bound by the collector, not the cores: at 20 GiB it marks 83% of the
time, and past 8 jobs on the Mac's 8 vCPUs nothing gains. On the host the limit may be a smaller lever (its free Ps take
the collector's dedicated and idle work); its two rows (20 and 36 GiB) decide.

This survey changes no code. It adds this file alone. Its measurements use only existing hooks: j2g's own timing lines,
`J2G_JOBS`, `J2G_SOURCES`, `J2G_GOMEMLIMIT`, `J2G_STREAM`, `ARBACE_LOAD_TIMES`,
`ARBACE_LOADED_LOG`, `GODEBUG=gctrace=1`, `busybox time -v`, and `/proc`.

Sources:
- the task's numbers from the host (window-1210's gate build and javac's tool, the churn of the shipped program's j2g
  output between next `7ba746101d6c` and window-1210 `81a76a4d66ce`);
- j2g's code at next `e4316b396` (`arbace/j2g/`, `arbace/classes/`, `bin/j2g`, `bin/arbace-go`, `bin/lib/program.bash`) and
  doc/go/J2G-SPEC.md §4.1;
- the Mac's runs of 2026-12-10, appendix A's script (extracted from this file), their rows below and their files in the
  worktree's `.tmp/j2g-bench/`.

## 1. How j2g runs as a whole program

### 1.1 The phases

j2g (`arbace/j2g/`, doc/go/J2G-SPEC.md §4.1) runs four phases, each timed on its stdout (`j2g: load (s)`, `j2g: N files,
N classes analyzed in S s`, `j2g: reachability: ... (S s)`, `j2g: steps (s): ...`, `j2g: translated in S s, written in S
s`) and in `report.edn`'s `:times`:

| phase | what | parallel? |
|---|---|---|
| load: read | the Java forms files read and parsed (`w/load-world`) | yes, `J2G_JOBS` threads |
| load: declare, headers, members, bridges | every class entered into one class environment, its headers and members resolved, bridges added | no: one thread, in the files' order |
| load: analysis, first round | the runtime's and the JDK's classes (`arbace/lang`, `jdk/forms`) analyzed (`analyze!`) one after another, on one thread, in one id space | **no** (javac's rules: a local class's captured variables make one class's analysis depend on another's) |
| load: analysis, second round | the compiled namespaces' classes (`--input`, c2j's output) in groups by nesting height, each class a task in an id space of its own | yes, beside the first round |
| reach | the classes and methods reachable from the roots (`arbace.j2g.reach`) | its code plans in parallel, the fixpoint on one thread |
| translate: classes | each reached class translated on its own (`apart`), the costliest first, then merged in class order (`merge-apart!`) | yes |
| translate: the rest | the dynamic classes (`dyn`), the adapters, the registrations (`j2g_classes.go`), the pools, the collisions' and overrides' checks | partly |
| write | each file's text (`out/file-text`, the literal renames applied), the embedded resources compressed (`zlib.ae`), the files written | yes, written in order |

The parallel steps scale with `J2G_JOBS`. The declaring, the first round of the analysis, the reach's fixpoint and the
merge do not. §8 measures the split.

### 1.2 What one class's output reads

A class's translation (`translate-one`, `d/class-forms`) is a function of its own analyzed forms and of facts of the
whole world. Read from the code:

| input | where | unit-local? |
|---|---|---|
| the class's Java forms, its variant (`overlay/`), its analysis | `w/load-world`, `arbace.classes.analyze` | yes, except the analysis's temporaries' names (§1.3) |
| other classes' declarations: supertypes, members, flags, descriptors | `a/decl`, `m/info`, `find-sam`, `ctor-real-desc` | no: each class read is a fact |
| other classes' analyzed bodies: whether a static initializer is trivial or benign (`m/trivial-init?`, `m/benign-init?` read the class's `:clinit` and `:clj-consts` state, over its superclasses and superinterfaces) | `arbace.j2g.model` | no |
| the hierarchy downward: the direct subclasses (`m/subclasses`, one index of the whole world), the virtual methods (`vmethods-cache`) | `arbace.j2g.model` | no: a class added anywhere can change another's dispatch |
| the reached set (`d/*reached*`: which methods of which classes are translated), the absent members (`out/*absent-members*`) | `arbace.j2g.reach` | no: a root added elsewhere changes it |
| the edge's answers (`jdk/edge.edn`, `jdk/javac/edge.edn`: the classes outside the forms) | `arbace.j2g.edge` | per question, recorded already (`edge-asked.edn`) |
| the Go names: packages (`nm/pkg-of`, the compiled namespaces' `packages.edn`, a split program's packages), identifiers (`go-class-name`, `munge-name`) | `arbace.j2g.names` | mostly: a pure function of the name, the run's prefixes (`qualified-prefixes`, `program-classes`) and the split; uniqueness is checked after the fact (`checks/collisions`), never repaired by renaming |
| the package's literal pool (`Lit_n`, numbered in order of first use across the package's classes in class order) | `merge-apart!`, `out/*renames*` | **no**: a literal new in an early class renumbers every later class's literals |
| the package's sets (the `Up_` conversions, the lambdas' adapters, the cut classes, the race candidates) | `*pkgstate*` | recorded apart and replayed in the merge; they feed the generated files, not the class's own forms |
| the program's entry, properties, resources, namespaces' list | `--entry`, `--property`, `--resources`, `embed` | the main package and the resources, not the classes |

So the classes' translated forms are a function of the class and of a set of global facts that differs from class to
class: small for most (its supertypes' declarations, a few callees' signatures), large for a few (a class whose methods
dispatch over a wide hierarchy). The generated files of a package (`j2g_classes.go`, `j2g_dyn.go`, the pools, the
reflection tables) are functions of the whole package and are always made again; they are cheap (§9.1).

### 1.3 The counters

Four counters name things in j2g's output or around it:

1. **The analyzer's temporaries** (`arr_100417`, `tmp_...`): `RT/nextID`, gensym's counter. j2g first advances it to
   `id-floor` (100,000), so that loading j2g, compiled or evaluated, does not move it (SA13). The second round of the analysis
   (the compiled namespaces) gives each class a thread-local id space starting at `analysis-id-base` (100,000; RT's
   `ID_SPACE`, SA143): its names depend on the class alone. **The first round does not**: the runtime's and the JDK's classes
   are analyzed one after another in one id space that starts where the sequential part (declaring, headers, members,
   bridges, itself in a space starting at 100,000) left it. A class's temporaries are therefore numbered after every
   earlier class's, in the files' order: a temporary added to `java/lang/String`'s analysis shifts the numbers of every
   class after it. This is the host's churn: 1,901 of the 2,084 files that differed between next `7ba746101d6c` and
   window-1210 `81a76a4d66ce` differed only by such numbers, and 1,993 of the 2,084 are in `go/arbace/jrt`, the JDK's
   package, which the first round analyzes.
2. **The translation's own gensyms** (`f`, `fn`, `lambda`: `:fn-id`): unique across threads (`RT/nextID` is atomic), never
   printed (J2G-SPEC §4.1, "The run in parallel"). They do not reach the output.
3. **The local names** (`fresh`, `tmp`, labels): counted per Go function (`new-counter!` on the function's `:counter`). They
   are local already.
4. **The literal pool** (`Lit_n`): per package, numbered in class order at the merge (above). It is global within the package.

The parallel output equals the sequential one because (1) is taken entirely in the load, before any translation, (2)
is never printed, (3) is per function, and (4) is replayed in class order by the merge (`Lit?i_k` names apart, renamed
when the files are written). None of this makes a class's text depend on the class alone: (1) and (4) depend on the
classes before it.

**Making the names unit-local.** For (1): an id space for each top-level class of the first round, starting at the same
base, pushed when its analysis starts and popped when it ends. A class whose analysis analyzes another in place (the
captured variables of a local class) gives that one its own space too, so the numbers depend on the nest alone, not on
which class came first. The output stays deterministic, and the parallel output still equals the sequential one: the
first round stays sequential, only its numbering changes. For (4): literals named by their content (`Lit_` and a short
hash of the string, with a collision check) or a pool per file. Either is a change to j2g and to the analyzer's id
handling, about a day with its tests. It rewrites most of `go/arbace/jrt` once, a churn of one window. It does not need a
re-seed: the fixpoint compares G2 with G3, and both are built by the new j2g.

## 2. The churn, and what a cache could save

The host's measurement (window-1210 against next's `7ba746101d6c`, the shipped program's `KEY20/amd64/j2g/prog`):

| | files |
|---|---|
| in both | 7,567 |
| byte-identical | 5,483 (72% of 7,567) |
| differing only by the counters' numbers (`s/_[0-9]{4,}\b/_N/`) | 1,901 |
| really different | 183 |
| new, gone | 143, 1 |
| changed with unit-local names | about 327 of 7,710 (4%) |

window-1210 was a large window (JB1-JB4's world growth, JV4's loader batch, D628-2, GG1, GG2). With unit-local names a
cache keyed per class would have hit about 96% of the files, against 72% without them. The 3% of really different files
are what the window changed.

A cache also pays **inside** one key window, which the churn above does not show:
- the gate build's shipped program runs j2g twice when stage 0's runtime is not the checkout's: first without the compiled
  namespaces, then with them (bin/arbace-go's two-run build). The test build runs it a third time with the same world and
  the fixtures. The runtime's and the JDK's classes are the same in all three runs, and so are most of the facts their
  translation reads: the second and third runs would hit them;
- javac's tool runs j2g twice over javac's world (56,952 classes): the first tool compiles repr/java's reader, the second
  embeds it. The second run's world is the first's plus the compiled reader, so it would hit nearly every class.

## 3. Three cheaper levers first

### 3.1 (i) The later passes on the program just built

The gate build's three j2g runs all run on stage 0 (bin/arbace-go: `host2=$hostexe` for the second run, "so that the
second run translates as a one-run build's host would"; the test build's `hostexe` is stage 0 too). Stage 0 embeds the
seed's j2g: the seed is c8aea390, printed from a53c2f839 on 2026-11-30. Since then most of j2g's 24 namespaces and
`arbace/classes`' `env` and `analyze` have changed (the host counted 72 commits and about 3,350 lines; between 8334716aa and
next, `arbace/j2g/` and `arbace/classes/` have 63 commits in 21 files, +3,235/-296). RT.load's toolSource rule loads the changed
ones from the checkout and evaluates them: measured on the Mac at next with `ARBACE_LOAD_TIMES=1`, 20 namespaces, 18 of j2g's
and `env` and `analyze` (the host counted 21); `access`, `jrt`, `jvm`, `start`, `vh` and `zlib` run compiled. The first run's program has the checkout's j2g compiled in. The second run and the test
build could run on it.

§8.3 measures the factor: evaluated against compiled on identical inputs.

### 3.2 (ii) A re-seed cadence

A re-seed (bin/seed --make from the fixpoint's G3, then --verify) puts the checkout's tools into stage 0. Right after it
nothing is evaluated. The evaluated share then grows with every change to j2g, the analyzer, repr/go or c2j. A cadence
(for example after each merge window that touches `arbace/j2g`, `arbace/classes` or `arbace/c2j`) keeps the factor of
§8.3 away from every gate build in between. Its cost is a fixpoint (three Go-hosted builds) and a verify, about the price
of one gate build. It also helps lever (i) for the first run, which (i) cannot help.

### 3.3 (iii) Their effect on the output

Does the host's state change j2g's bytes? The code says no for (1)-(3) of §1.3: `id-floor` absorbs what loading took, the
analysis runs in id spaces, and the evaluator's lazy compilation of an evaluated fn takes ids only on the thread's id
space or below the floor (SA143: "a tool loaded from source compiles its fns as they are first called, taking ids", the
reason the sequential part got an id space of its own). §8.3 tests it: the same checkout and inputs, j2g compiled
against j2g evaluated from the same sources (`J2G_SOURCES`), compares the digests of the two outputs. They are equal (§8.3: `160777bd7a28cb6f` both).
- If they are equal, levers (i) and (ii) change no byte. The fixpoint (G2 = G3) is unaffected: G2 and G3 are each built
  by an executable that has the checkout's j2g compiled, and G1's output may differ from G2's only by the j2g that made it.
- If they differed, the output would depend on the host. That would not be acceptable for reproducibility (the same
  checkout would print different modules on stage 0 and on the gate's executable) and it would cost the fixpoint its
  meaning. Unit-local names (§1.3) would remove the dependence: every id would then be taken in a space the class owns,
  after a base no host state can reach.

## 4. The cache

### 4.1 Its unit

The parallel translation has a unit already: `apart` runs one class's translation with its effects on the package's
state recorded instead of applied (its literals named apart, `Lit?i_k`; its `Up_` conversions, adapters, cuts and race
candidates in order; what it printed), and `merge-apart!` replays them in class order. A cache of that result is a cache
of exactly what a parallel job computes. The merge and everything after it run as today on the results, cached or fresh:
the generated files, the checks and the texts.

| unit | for | against |
|---|---|---|
| a class (its `apart` result) | the unit j2g already isolates; a hit skips its translation; the merge reproduces today's output whatever came from the cache | the texts are still computed (with content-named literals, §1.3, a file's text could be cached by its forms' digest too) |
| a Go file (a top-level class's file text) | skips translation and text together | its classes' literal names come from the package's pool (`Lit_n` renames), so without content-named literals the text is not a function of the file |
| a Go package | the build's unit (repr/go's print cache keys packages) | jrt is one package of 4,000 files: one class changed misses all of it |

### 4.2 Its key

The class's key has three parts:
1. what it is: the class's analyzed Java forms (the digest of its forms file, its variant, its top-level class's
   `:source-of`), the flags that change translation (`--program`, `--split`, `J2G_SPLIT_*`, `out/*absent-members*`), and its
   place (`i` names the literals apart, `Lit?i_k`, but the merge renames them, so `i` need not be in the key);
2. what translates it: the digest of j2g's and the analyzer's sources (`arbace/j2g/`, `arbace/classes/`), as RT.load
   would load them (the checkout's when they differ from the executable's: the same bytes compiled or evaluated give the
   same output, §8.3), and of `arbace/lang`'s Go-build variants that j2g reads;
3. **what it read**: each global fact the translation consulted, recorded as the edge records its questions
   (`env/*asked*`, `edge/*asked*`, written to `edge-asked.edn`). The recorder sits on the accessors of §1.2: `a/decl` and
   `m/info` of a class (its declaration's digest), `m/trivial-init?` and `m/benign-init?` (the answer), `m/subclasses` and
   the virtual-methods table of a class (the answer), the reached methods of a class (`d/*reached*` restricted to it), the
   edge's answers, `nm/pkg-of` (the answer). A fact is recorded as `[kind subject digest-of-answer]`.

The cache holds, under the first two parts' digest, the list of facts the last translation read with its value. A lookup
recomputes each fact in the new world (they are cheap: a hash map look-up and a digest), and hits when all are equal. This
is the "manifest" scheme of ccache's direct mode: the key is known only after a first translation, and a fact the
translation did not read cannot make it miss.

What the recorder needs: a dynamic var bound per job (as `c/*pkgstate*` is), the accessors appending to it, and a digest
of a declaration that is stable (its printed EDN, sorted maps). About 2 days; the risk is an accessor missed (§5).

### 4.3 Its value, size and place

The value is the `apart` result printed as data (`pr-str` of the forms, the recorded effects and the output), compressed.
Its size is about that of the translated forms: the shipped program's `prog/` is 733 MB in 7,710 files on the host, of
which the generated part (`gen/`) is the larger. Compressed with deflate (`arbace/j2g/zlib.ae`), Go forms shrink about
eight to ten times (a measured ratio is §10's), so one build's entries take about 50-100 MB, and a window's three runs plus
javac's tool about 200-400 MB.

It lives in the main checkout's `.tmp/j2g-cache/`, shared by the worktrees like `.tmp/repr-go-print-cache`. It is a row
of `test/gate/caches.edn` with its rule: least recently used, trimmed to a cap (for example 4 GiB), entries written
through a temporary name and renamed (the print cache's protocol), a reader never seeing a half-written entry.

### 4.4 What it saves

A hit skips the class's translation (`steps: classes`) and nothing else. The load (reading, declaring, the analysis) still
runs whole, because the facts of the key are facts of the analyzed world, and so do the reach, the merge, the generated
files and the texts. §9.1 gives the shares measured on the Mac: the classes' translation is the share a cache can take.
Two extensions take more, at more cost:
- **texts**: with content-named literals a file's text is a function of its forms, so the text can be cached under its
  forms' digest (the write step's `texts`);
- **the analysis**: a class whose translation hits needs its body analyzed only if another class reads it (the
  `trivial-init?` facts read static initializers only). A lazy analysis, run on demand, would skip most bodies, but the
  first round is sequential because one class's analysis can need another's (§1.1), and analyzing a class later, out of
  order, must give the same names. With unit-local ids (§1.3) it would. It is the larger saving and the larger change
  (§7).

## 5. Correctness

**The claim**: a build with the cache gives j2g's output byte for byte as a build without it.

**The proof a gate build can afford**:
- the merge runs on every class's result, cached or fresh, so the generated files, the literal pool, the registrations
  and the checks are made as today. What the cache can get wrong is one class's `apart` result;
- each gate build translates a sample of the hits afresh and compares the results (printed) with the cached ones. For
  example, each hit whose key's hash falls in a rotating 1/16 of the space: every entry checked within 16 builds. The
  first build of a window that changed j2g's sources misses everything (part 2 of the key), so a change to j2g never
  rides on stale entries;
- the fixpoint (`--fixpoint`, weekly) builds G2 and G3 without the cache (`J2G_CACHE=0`) and compares them with the
  cached build's G1 output: the whole proof, weekly;
- the negative controls, as every check family has them (GTS81 (a)): a fact the unit read changed in the world (a
  superclass's method added, a callee's descriptor changed, a class's static initializer made non-trivial, a subclass
  added) must miss; the unit's own forms changed must miss; j2g's sources changed must miss; a cached entry corrupted
  (a byte flipped) must be caught by the sampled comparison when sampled, and rejected by its own digest always.

**What can still go wrong**: an accessor the recorder does not cover reads a fact that changes, and the cached result
is stale. The sampled comparison catches it with a probability that grows with the builds; the weekly fixpoint catches it
for sure. Before the cache is trusted, a measurement: every class of two consecutive gate builds translated both ways,
the facts recorded, every difference explained.

**How the gate keys it**: the cache is an input of no key. The gate build's key (`gate_key`) is what it is built from,
and the cache changes only how long it takes. The store's pass for a gate build is unchanged; its log records the hits,
misses and sampled comparisons (a line `j2g: cache: H hits, M misses, S sampled, 0 differ`), and a sampled difference
fails the build.

## 6. c2j and javac's tool

### 6.1 c2j

c2j (`arbace/c2j/`) compiles the program's namespaces after the host has prepared them: every embedded namespace loaded
from source with `ARBACE_COMPILE` set (the units recorded), then each source's units emitted as Java forms classes. Measured on
the Mac (§8.6): the namespaces of 8334716aa, 247 sources, 36,840 classes, compiled by stage 0 in 168 s of wall and 482 s of
CPU, 16.8 GB peak. The host's 627 s at window-1210 compiles more (the crops embedded since). Most of the wall is the
preparation (loading the namespaces, macroexpansion), which a cache could not skip: a namespace's expansion needs its
requires loaded. The emit is per source, and a source's output depends on its units and on the vars and macros of its
load closure. A cache per source, keyed by the source, its load closure's sources (RT.load's `ARBACE_LOADED_LOG`, as
the reader's key does: `reader_closure`), the runtime key and c2j's sources, would skip the emit of unchanged sources.
The emit is the smaller part: a profile of the split needs `ARBACE_LOAD_TIMES` and c2j's own timing, which it does not print
per phase. Not worth doing before j2g's cache.

### 6.2 javac's tool's two passes

bin/arbace-go `--build-java` (`build_java`) builds a whole first tool (j2g over javac's world, 3,176 s on the host, and a
Go build) when the compiled reader's key (`reader_key`: the reader's load closure, the part of the runtime the reader's
compilation depends on, javac's forms, the edges) is not the one recorded. It does so only to have an executable that
holds javac's classes, on which `reader_compile` requires repr/java's namespaces and compiles them by c2j: their interop
resolves against javac's classes (`com.sun.tools.javac.*`), so those must exist when the reader is required. Options:
- the cache (§4): the second pass's world is the first's plus the compiled reader, so it would hit nearly every class of
  the first. It saves most of the second pass (3,104 s), not the first;
- the reader compiled on the gate's executable with javac's world **interpreted**: the Java forms' interpreter
  (`arbace.classes.interp`, which Java's interp level runs) defines javac's classes from `jdk/javac/forms` at the REPL,
  and c2j compiles the reader against them. This removes the first tool build. Unproven: c2j's output must not depend on
  whether a class it resolves against is interpreted or translated (its emitted forms name classes and descriptors, which
  are the same; but a fact c2j asks of a `Class` may differ between the two). The proof would be the aot-reader tree made
  both ways, byte for byte. Loading 57,000 classes in the interpreter takes memory (the world's analysis is 17.7 GiB in
  j2g) and time; a spike would measure both;
- the reader's key narrowed further, so that the first pass runs less often: `arbace_reader_runtime_key` already leaves
  out what the compilation does not run. The first pass ran at window-1210 because the runtime changed, which it must.

## 7. Decisions for the user (J2C1-J2C10)

- **J2C1 The memory j2g runs in.** (a) `J2G_GOMEMLIMIT` raised for the whole-program runs where the host has the room (the
  gate build's and javac's tool's j2g, alone under the heavy lock), to 30 GiB (declaration 35) now and 36 GiB (declaration 41) where the job may run nearly alone, the steps'
  `:mem-gib` raised to match (§8.4, §9.3) and streaming kept on (§8.5); (b) as now, 20 GiB for every run; (c) the world made smaller in memory first (the
  vectors' empty roots, `EMPTY_NODE`, on stage 0 after the next re-seed: J2G-SPEC §4.1, "The run in bounded memory"), then
  (a)'s limit lowered again. *Recommended: (a), then (c)*. The program pass spends three quarters of its CPU in the
  collector at 20 GiB and runs 2.37 times faster at 30 GiB, 3.60 times at 36 (§8.4), the same bytes: a configuration change
  with no effect on the output. The host's two rows say how much of it holds there (§9.4).
- **J2C2 The later passes on a compiled j2g** (lever (i)). (a) The gate build's second j2g run and the test build's run on the
  program the first run built, when the host's j2g sources differ from the checkout's (RT.toolSource would evaluate them),
  and the first run's output checked equal by the fixpoint as now; (b) as now, every run on stage 0. *Recommended: (a)*: §8.3's
  digests are equal (j2g compiled and evaluated print the same bytes), and evaluation costs 1.33 times the wall at 36 GiB.
- **J2C3 A re-seed cadence** (lever (ii)). (a) A re-seed after each window that changes `arbace/j2g`, `arbace/classes` or
  `arbace/c2j` by more than a threshold (the gate build prints how many of the tools' namespaces stage 0 evaluates); (b) a
  re-seed every N windows; (c) as now, by hand. *Recommended: (a)*: it helps the first run, which J2C2 cannot.
- **J2C4 Unit-local names.** (a) An id space per top-level class of the analysis's first round (as the second round
  has), and the literals named by their content (`Lit_` and a short hash, collisions refused); (b) the id spaces, and a
  literal pool per file; (c) as now. *Recommended: (a)*. About a day with its tests. The output's churn between windows
  falls from 28% of the files to the files a window really changes (§2), and the output no longer depends on the order
  of the analysis. It is the cache's prerequisite and helps the reviews of every window's diff.
- **J2C5 The cache's unit.** (a) A class's `apart` result, the merge and the texts made as today; (b) a Go file's text;
  (c) a package. *Recommended: (a)*, then (b)'s texts on top once J2C4 makes a text a function of its forms.
- **J2C6 The cache's key.** (a) The class's forms, j2g's and the analyzer's sources, and the facts its translation read,
  recorded per class as the edge records its questions (a manifest per entry, checked in the new world); (b) a static key:
  the class's forms and the declarations of every class its forms name, with the reached set and the subclass index whole;
  (c) the whole world's digest (only an identical world hits). *Recommended: (a)*. (b) misses on every root added and
  on any class's change of declarations elsewhere; (c) misses between the three runs of one window.
- **J2C7 The proof.** (a) Each gate build translates a rotating sixteenth of its hits afresh and compares them, the weekly
  fixpoint runs without the cache, and the negative controls of §5 run in `gate-tests`; (b) every hit checked (no saving);
  (c) no check. *Recommended: (a)*.
- **J2C8 Where it lives.** (a) The main checkout's `.tmp/j2g-cache/`, a row of `test/gate/caches.edn`, least recently used
  over a cap of 4 GiB, entries renamed into place; (b) per worktree. *Recommended: (a)*, as the print cache.
- **J2C9 The serial phases.** (a) The analysis's first round in tasks, as the second round already is (groups by nesting
  height, each class in its own id space: J2C4 gives it), the reach's fixpoint left serial; (b) as now. *Recommended: (a)*
  after J2C4: on the program pass it overlaps the second round, but on the first pass (no compiled namespaces) it is
  §8.6's largest serial share.
- **J2C10 javac's tool's first pass.** (a) The cache (J2C5-J2C8): the second pass hits nearly every class of the first;
  (b) a spike: repr/java's reader compiled on the gate's executable with javac's world interpreted, the aot-reader tree
  compared byte for byte with the first tool's; (c) as now. *Recommended: (a), and (b) as a measured spike*.

### 7.1 Decided (the user, 2026-12-10)

- **J2C1**: 36 GiB, j2g's default (`bin/j2g`, branch `j2g-mem36-1210`, the next window): `J2G_GOMEMLIMIT` wins outright, else
  the gate's `GATE_STEP_MEM_GIB` or the heavy lock's `HEAVY_MEM_GIB` caps it at the declaration less 5 GiB (never under 20 or the
  declaration), an inherited lower `GOMEMLIMIT` kept, and a lock j2g takes itself declares the limit plus 5; `go-build` declares
  41, `javac-tool` 44 (doc/go/J2G-SPEC.md §4.1). While the host's balloon holds it at 44 GiB the runs by hand take 32 GiB.
- **J2C2 (a)** and **J2C3 (a)**: the later passes on the compiled j2g, and a re-seed after each window that changes
  `arbace/j2g`, `arbace/classes` or `arbace/c2j` beyond the threshold; after the great-great milestone.
- **J2C4-J2C10**: every recommended (a), after the milestone, in that order: J2C4 first, then the cache (J2C5 (a), J2C6 (a),
  J2C7 (a), J2C8 (a)), J2C9 (a) after J2C4, J2C10 (a) with (b) as a measured spike.

## 8. Part B: j2g on the Mac against the host

### 8.1 The machines

| | the Mac VM | the host |
|---|---|---|
| CPU | Apple M2 Max: 8 performance cores (perflevel0) and 4 efficiency cores (perflevel1), `sysctl` | AMD EPYC 7763 VM, 64 vCPUs |
| the VM's CPUs | 8 vCPUs (`/sys/devices/system/cpu/online` 0-7); `/proc/cpuinfo` gives implementer 0x61 (Apple), part 0x000 for all eight: the guest cannot tell core types apart | 64 vCPUs |
| which cores run them | macOS's `powermetrics` (the user, 15:52:00-15:52:55 UTC, during the prog-compiled run at 16 jobs): both P-clusters (all 8 P-cores) 97-100% active in 10 of 12 samples at 3.26 GHz all-core (3.5 GHz per CPU); the E-cluster about 56% resident but each E-core 3-20% busy at 912 MHz, macOS's own work; the package at 19-21 W. **Under load, macOS gives the VM's 8 vCPUs the 8 P-cores at full all-core clock; the E-cores do not carry the VM's work** | to be read from the host's `env.txt` |
| memory | 64 GB (MemTotal 62.7 GiB) | 62 GB |
| Go | stage 0 c8aea390, linux/arm64, GOMAXPROCS unset (8: gctrace's `8 P`) | stage 0 c8aea390, linux/amd64 |

### 8.2 The runs

Every run is one `bin/j2g --program` pass on stage 0 c8aea390 (the seed both hosts' stage 0 is built from; its
version map names a53c2f839, runtime key `e9fdeeb4`), started by appendix A's script, one at a time, under `ulimit -v`
48 GiB (54 GiB for the 36 GiB row), `GOGC=400`, `GOMEMLIMIT` set explicitly (`J2G_GOMEMLIMIT`), `GODEBUG=gctrace=1`.
Two passes:

- **The first pass** (the variants `eval` and `compiled`): `bin/j2g --program` alone, the runtime and the JDK's forms, 8,832
  classes, as bin/arbace-go's two-run build makes its first program when the host's runtime is not the checkout's. It
  needs no gate build, but it is short: 45 s compiled and 81 s evaluated at 16 jobs on the Mac, far from the task's 10
  minutes on the host. Kept as variant 1 (`eval`: the checkout at next e4316b396, where stage 0 evaluates 20 of j2g's and the
  analyzer's namespaces, `ARBACE_LOAD_TIMES=1` lists them: `arbace.classes.env`, `arbace.classes.analyze` and 18 of
  `arbace.j2g`'s 24; `access`, `jrt`, `jvm`, `start`, `vh` and `zlib` run compiled. The host counted 21) and as its compiled
  counterpart at 8334716aa (`compiled`).
- **The program pass** (the variants `prog-*`): the shipped program's one-pass j2g, `bin/j2g --program --input AOT`, 47,131
  classes, the run a gate build makes. Every `--program` run of the shipped program needs compiled namespaces, and at next
  only a gate build (or a first build) can make them: stage 0's runtime (`e9fdeeb4`) is not next's (`1f8fd557`), so
  `target/seed/aot` does not apply (`host_compiles` refuses). At **8334716aa**, the commit that pins seed c8aea390 (its
  `arbace/`, `go/`, `jdk/` and `overlay/` are a53c2f839's byte for byte, `git diff` empty), stage 0's runtime is the
  checkout's: `bin/arbace-go --compile-aot STAGE0 DIR` compiles its namespaces (c2j: 247 sources, 36,840 classes; on the Mac
  168 s of wall, 482 s of CPU, 16.8 GB peak). There j2g's sources equal stage 0's embedded copies, so nothing is evaluated
  (`ARBACE_LOAD_TIMES=1` lists none): this is the compiled pass. `prog-forced-36g` is the same pass, at 36 GiB, with `J2G_SOURCES` naming
  the namespaces next evaluates that exist at 8334716aa (18: `arbace.j2g.prune` and `split` are newer), loaded from the
  checkout's sources and evaluated: the same inputs and the same j2g, evaluated.

The output's digest (every file but `report.edn`, which holds the run's times, and `edge-asked.edn`) is the same at every
`J2G_JOBS` within a variant. `edge-asked.edn`, the questions asked of the edge, differed in every run: in content, not order, by two
strings that carry the reader's gensym counter (§8.7; its digest is the rows' `edge_asked`, a copy kept beside each row). The first rows were made before the script
left it out, and their digests are recomputed from their file lists the same way: the six `eval` runs give
`59f2ce482b64f730`; `compiled`'s run at 8334716aa has no `edge-asked.edn` (the own recorder is newer) and gives
`409bbbe7cd858893`.

The runs went one at a time, each quiet (the rest of the system under 0.5 CPU, the threshold) and valid (every run's
`Cpus_allowed_list` 0-7, the online CPUs; no pin during the series), in this order on 2026-12-10 (UTC): `compiled` 16
(15:29), `eval` 16 (15:30), `prog-compiled` 16 at 20 GiB (15:36), `eval` 8, 4, 12, 2, 1 (15:59-16:09), `prog-compiled` 16
at 30 GiB (16:09) and at 36 GiB (16:19), `eval-edge` 16 twice (16:25), `prog-compiled-nostream` 16 at 20 GiB (16:28),
`prog-forced-36g` 16 (16:54), `prog-compiled` 16 at 24 GiB (17:03). The program pass's sweep over `J2G_JOBS` was dropped
by the user's choice: first 1, 2 and 12 for time, then 8 and 4 once the 20 GiB rows showed that the collector, not the
cores, bounds it. No `dmesg` OOM line was added by any run (61 before and after, the last before the series). The first
row (`compiled` 16, in `rows-v1.tsv`) was made before the script recorded the load: its load is "not recorded".

The Mac's rows (appendix A's `rows.tsv`, the digests without `edge-asked.edn` and `report.edn`; the program rows at
8334716aa, their input the compiled namespaces `8bf180364d7a5ec4`):

| variant | pass | GOMEMLIMIT | J2G_JOBS | wall s | CPU s | CPU/wall | peak RSS GiB | GC CPU s | GC share | Go's GC % | cycles | digest | load | start (UTC) |
|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|
| eval | first, next | 20GiB | 16 | 81.2 | 312.5 | 3.85 | 19.84 | 42.0 | 0.134 | 5 | 18 | 59f2ce482b64f730 | quiet | 15:30:40Z |
| eval | first, next | 20GiB | 8 | 81.7 | 312.9 | 3.83 | 19.76 | 42.8 | 0.137 | 5 | 18 | 59f2ce482b64f730 | quiet | 15:59:26Z |
| eval | first, next | 20GiB | 4 | 92.0 | 278.5 | 3.03 | 20.11 | 40.2 | 0.144 | 3 | 18 | 59f2ce482b64f730 | quiet | 16:00:49Z |
| eval | first, next | 20GiB | 12 | 81.5 | 314.9 | 3.86 | 19.73 | 42.9 | 0.136 | 5 | 18 | 59f2ce482b64f730 | quiet | 16:02:22Z |
| eval | first, next | 20GiB | 2 | 124.3 | 257.7 | 2.07 | 18.34 | 40.6 | 0.158 | 1 | 18 | 59f2ce482b64f730 | quiet | 16:03:44Z |
| eval | first, next | 20GiB | 1 | 202.4 | 243.2 | 1.20 | 19.06 | 35.6 | 0.146 | 0 | 17 | 59f2ce482b64f730 | quiet | 16:05:49Z |
| eval-edge | first, next | 20GiB | 16 | 80.9 | 306.6 | 3.79 | 19.65 | 42.0 | 0.137 | 4 | 18 | 59f2ce482b64f730 | quiet | 16:25:20Z |
| eval-edge | first, next | 20GiB | 16 | 80.9 | 308.7 | 3.82 | 19.93 | 40.8 | 0.132 | 5 | 18 | 59f2ce482b64f730 | quiet | 16:26:42Z |
| compiled | first, 8334716aa | 20GiB | 16 | 45.1 | 191.3 | 4.24 | 19.86 | 35.7 | 0.187 | 7 | 16 | 409bbbe7cd858893 | not recorded | 15:29:22Z |
| prog-compiled | program | 20GiB | 16 | 1353.2 | 10232.2 | 7.56 | 24.02 | 7785.5 | 0.761 | 35 | 310 | 160777bd7a28cb6f | quiet | 15:36:02Z |
| prog-compiled-24g | program | 24GiB | 16 | 1108.1 | 8284.7 | 7.48 | 26.15 | 6136.6 | 0.741 | 34 | 216 | 160777bd7a28cb6f | quiet | 17:03:07Z |
| prog-compiled-30g | program | 30GiB | 16 | 570.0 | 4153.8 | 7.29 | 31.14 | 2721.3 | 0.655 | 34 | 126 | 160777bd7a28cb6f | quiet | 16:09:15Z |
| prog-compiled-36g | program | 36GiB | 16 | 375.6 | 2604.2 | 6.93 | 37.01 | 1420.2 | 0.545 | 31 | 65 | 160777bd7a28cb6f | quiet | 16:18:57Z |
| prog-compiled-nostream | program, J2G_STREAM=0 | 20GiB | 16 | 1592.9 | 11771.4 | 7.39 | 30.27 | 9536.7 | 0.810 | 35 | 281 | 160777bd7a28cb6f | quiet | 16:28:05Z |
| prog-forced-36g | program, evaluated (18) | 36GiB | 16 | 499.8 | 3330.4 | 6.66 | 36.12 | 1270.3 | 0.381 | 25 | 68 | 160777bd7a28cb6f | quiet | 16:54:44Z |
| **host: prog-compiled** | program | 20GiB | 16 | *to be filled from the host's run* | | | | | | | | | | |
| **host: prog-compiled-36g** | program | 36GiB | 16 | *to be filled from the host's run* | | | | | | | | | | |

### 8.3 Evaluated against compiled, and the output's dependence on its host

The clean factor is `prog-forced-36g` against `prog-compiled-36g`: the same checkout (8334716aa), the same inputs, the same
stage 0, the same limit (36 GiB, where the collector is not dominant), and j2g compiled in the one and evaluated from the
same sources in the other (`J2G_SOURCES`, the 18 namespaces next evaluates that exist at 8334716aa). The first pass's `eval`
and `compiled` rows (§8.6) are not this factor: their j2g differ in source as well.

| program pass, 36 GiB, 16 jobs | wall s | CPU s | GC CPU s (assist + dedicated + STW, idle) | non-GC CPU s | cycles | allocated GB | live GB, mean (max) | peak RSS GiB | digest |
|---|---|---|---|---|---|---|---|---|---|
| compiled | 375.6 | 2,604 | 1,420 (936, 484) | 1,184 | 65 | 515 | 14.5 (18.4) | 37.01 | `160777bd7a28cb6f` |
| evaluated (18) | 499.8 | 3,330 | 1,270 (1,014, 256) | 2,060 | 68 | 554 | 14.2 (19.3) | 36.12 | `160777bd7a28cb6f` |
| factor | **1.33** | 1.28 | 0.89 | **1.74** | 1.05 | 1.08 | | | equal |

- **The factor**: 1.33 on the wall at 36 GiB, 1.74 on the CPU outside the collector (the evaluator's own cost). By phase:
  load 106 s against 81 s, reach 22 against 13, translate 349 against 264, write 23 against 24.
- **E and L interact, weakly**: evaluation allocates 8% more (554 GB against 515) and leaves the live heap where it was, so
  it adds cycles in proportion to its allocation and changes no headroom. The collector's total is lower evaluated (the idle
  workers find fewer idle Ps: 256 s against 484), its assists and dedicated marking about the same (1,014 s against 936).
  At a lower limit the 8% more allocation costs 8% more cycles, each dearer: at 20 GiB about 90 s of wall on the Mac (§9).
- **The output does not depend on its host**: the digests are equal. Lever (iii)'s question (Part A §3.3) is answered for
  this pass: running j2g compiled or evaluated changes no byte, so J2C2 and J2C3 change no output, and the fixpoint (G2 = G3)
  keeps its meaning. (Unit-local names are still J2C4's subject, for the churn between windows, not for this.) The one
  exception found is `edge-asked.edn`'s two gensym strings (§8.7), outside the program's tree.

### 8.4 The memory limit (J2C1)

The program pass at 16 jobs, the same inputs and output (digest `160777bd7a28cb6f` at every limit), `GOGC=400`:

| GOMEMLIMIT | wall s | CPU s | GC CPU s (STW, assist, background, idle) | GC share | cycles | allocated per cycle GB | mark phase, share of the wall | live heap GB (mean of the big cycles) | heap goal GB | peak RSS GiB | other CPU s |
|---|---|---|---|---|---|---|---|---|---|---|---|
| 20GiB | 1,353 | 10,232 | 7,786 (4, 1,595, 2,237, 3,950) | 0.76 | 310 | 1.74 | 83% | 14.0 | 14.3 | 24.02 | 2,446 |
| 24GiB | 1,108 | 8,285 | 6,137 (3, 1,270, 1,806, 3,057) | 0.74 | 216 | 2.44 | 81% | 14.6 | 15.7 | 26.15 | 2,148 |
| 30GiB | 570 | 4,154 | 2,721 (7, 756, 817, 1,141) | 0.66 | 126 | 4.12 | 72% | 14.6 | 18.6 | 31.14 | 1,433 |
| 36GiB | 376 | 2,604 | 1,420 (11, 444, 481, 484) | 0.55 | 65 | 7.92 | 64% | 16.3 | 24.5 | 37.01 | 1,184 |

(GC CPU is gctrace's per-cycle CPU summed; "other CPU" is the run's user+system less it: the mutator, the sweeping, the
scavenger. Allocated per cycle is the run's allocation, about 520 GB at every limit, over its cycles.)

**The model.** j2g allocates about A = 520 GB over the pass whatever the limit, and keeps a live heap L of about 14.5 GB
(13.5 GiB) through the translation. With `GOGC=400` the collector's own goal would be 5L, about 70 GB, so the memory limit
sets the goal: the heap may grow by h = goal - L between cycles, and the run takes A / h cycles. Each cycle marks the
live heap: 25.1, 28.4, 21.6 and 21.8 s of CPU at 20, 24, 30 and 36 GiB. So the GC's CPU is about 21-28 s x A / h, and the
run's wall follows the GC's CPU:

- wall = 158 s + 0.154 x GC CPU, the line drawn through 20 and 36 GiB, predicts the two rows it was not drawn from: 576 s
  at 30 GiB (570 measured) and 1,100 s at 24 GiB (1,108 measured);
- h grows faster than the limit: 1.74, 2.44, 4.12 and 7.92 GB at 20, 24, 30 and 36 GiB. Each GiB of limit adds about 0.16 GB
  of headroom from 20 to 24, 0.28 from 24 to 30 and 0.63 from 30 to 36 (the limit less the heap goal is 7.2, 10.1, 13.6 and
  14.1 GB: the runtime's other memory grows with the heap, then stops): at 20 GiB the goal sits on the live heap (the runtime's other memory,
  spans and fragmentation, takes the rest of the limit) and the collector runs back to back, its mark phase covering 83% of
  the wall; the GC's CPU limiter lets the heap past the limit (the peak RSS, 24 GiB, is 4 GiB over it);
- the "other CPU" falls too, from 2,446 to 1,184 s: during the mark the mutator runs with the write barrier on and the
  allocator's slow paths, and near the limit the scavenger returns memory that is soon faulted back. Less marking is less
  of both.

**The held-out row.** Predicted for 24 GiB before it ran, h interpolated linearly (2.7 GB) and 24 s a cycle: about 190
cycles, 4,600 s of GC and 884 s of wall. Measured: 216 cycles, 6,137 s, 1,108 s: 25% more. The wall's line holds (1,100 s
from the measured GC CPU); the GC CPU's dependence on the limit does not interpolate: it is convex and measured at four
points only. A limit between them should be read off a measured row, not the line.

**Beyond 36 GiB** the returns shrink: at 36 GiB the GC share is still 55%, but most of it is the idle workers' (484 s of
1,420) on CPUs the mutator leaves free; the mutator's own parallelism (1,184 s of other CPU over 376 s, about 3.2 CPUs of 8)
then bounds the wall. An extrapolation, unmeasured and less sure than the 24 GiB interpolation that missed by 25%: h about 12 GB at 42 GiB would
give about 45 cycles and a wall near 320 s.

**The other runs.** javac's tool's j2g translates a larger world (56,952 classes) and its live data was 18.4 GiB under a
40 GiB limit (bin/j2g's header): about 5 GiB more than the program pass's. Its headroom at a limit X is about the program
pass's at X - 5 GiB, so at 20 GiB it has almost none (its 3,176 s and 3,104 s are consistent with a collector running back
to back), at 30 GiB about the program pass's at 24-25 GiB, at 36 GiB about its 30 GiB. The test build's run (the shipped
program plus the fixtures) sits between the two.

**The declarations.** Measured peaks on the Mac, and HEAVY_MEM_GIB = measured peak x 1.1, rounded up:

| J2G_GOMEMLIMIT | program pass peak (measured) | go-build `:mem-gib` / HEAVY_MEM_GIB | javac's tool's j2g (modelled: the limit + 4 GiB, until the host measures it) | javac-tool `:mem-gib` |
|---|---|---|---|---|
| 20GiB (today) | 24.02 GiB | 27 (the step declares 33 today) | about 24 GiB | 27 (33 today) |
| 24GiB | 26.15 GiB | 29 | about 28 GiB | 31 |
| 30GiB | 31.14 GiB | 35 | about 34 GiB | 38 |
| 36GiB | 37.01 GiB | 41 | about 40 GiB | 44 |

An explicit `J2G_GOMEMLIMIT` is taken as it stands (bin/j2g:80-88): only j2g's default, 20 GiB, passes through `bin/gate-policy
mem`, which caps it at a gate step's admission (the larger of `:mem-gib` and 1.1 times its recorded peak), and then through
the rule that an inherited lower GOMEMLIMIT wins. So `J2G_GOMEMLIMIT=36GiB` stays 36 GiB under the gate too. What bounds a
gate step is the heavy lock: its job's cgroup is capped at 125% of the admission (41.25 GiB for 33), against a program-pass
peak of 37.01 GiB at 36 GiB, which fits but only just, and javac's tool's modelled 40 GiB, which leaves almost nothing. So
when 36 GiB becomes j2g's limit in go-build and javac-tool, raise their `:mem-gib` to 41 (javac-tool to 44 by the 1.1 rule
on its modelled peak, until the host measures it); 30 GiB fits today's 33. What the lever costs is admission: under the
heavy lock's memory rule two jobs declared at 35 need 70 GiB, which a 62 GiB host does not have, so a 30 GiB j2g runs beside
small jobs only.

### 8.5 Streaming (J2G_STREAM, J2G_WINDOW)

A `--program` run of 10,000 classes or more is streamed by default: its classes translated and written 2,048 at a time
(doc/go/J2G-SPEC.md §4.1, "The run in bounded memory"; 8334716aa has it as next does). The program pass at 20 GiB, 16 jobs, streamed and
not (`J2G_STREAM=0`), the same output:

| | wall s | CPU s | GC CPU s (share) | cycles | GC CPU a cycle | peak RSS GiB | live heap GB, mean (max) | translate s | write s |
|---|---|---|---|---|---|---|---|---|---|
| streamed, 2,048 a window | 1,353 | 10,232 | 7,786 (0.76) | 310 | 25 s | 24.02 | 14.0 (15.7) | 1,049 | 60 |
| `J2G_STREAM=0` | 1,593 | 11,771 | 9,537 (0.81) | 281 | 35 s | 30.27 | 16.4 (22.7) | 760 | 492 |

Without streaming the merged output stays resident until the write: the live heap climbs to 22.7 GB in the write (the
texts step alone 479 s), each cycle marks more (35 s of CPU against 25 s), and the peak is 6.25 GiB higher. Streaming saves
15% of the wall and the 6.25 GiB at 20 GiB. It is the reason the program pass's live heap stays at the analyzed world's
size (§9.1). A smaller window (`J2G_WINDOW`) was not measured: the live heap in the translation is already within 1-2 GB of
the load's, so a smaller window could save at most that. Keep it on at every limit.

### 8.6 The first pass, and c2j

The first pass (`bin/j2g --program`, no input: the runtime and the JDK's classes, 8,832 analyzed, 8,691 reached) is the
run a two-run build makes first and the run whose evaluated tools the re-seed removes. At next, stage 0 evaluates 20 of
its namespaces (`eval`); at 8334716aa it evaluates none (`compiled`). The two commits' j2g differ (63 commits in
`arbace/j2g/` and `arbace/classes/`, §8.2), so their ratio is **not** the evaluated/compiled factor (§8.3 gives that); it
is what a gate build at next pays on its first run against what the same run cost right after the re-seed:

| pass, J2G_JOBS 16 | wall s | CPU s | load s (of which the serial analysis) | reach s | translate s (classes) | write s |
|---|---|---|---|---|---|---|
| `compiled`, 8334716aa | 45.1 | 191.3 | 19.2 (15.3) | 2.0 | 12.5 (8.6) | 9.0 |
| `eval`, next | 81.2 | 312.5 | 37.0 (32.1) | 4.5 | 21.1 (13.7) | 13.6 |

The runtime's analysis (`analysis-runtime`) is serial: 32 s at every `J2G_JOBS` from 1 to 16 (31.9, 32.3, 32.5, 32.6, 32.1
at 1, 2, 4, 8, 16). It is 40% of the first pass's wall at 16 jobs, and with the reach and the serial steps of the write it is why the curve is flat past 8 (J2C9). The
parallel steps scale: `classes` 69.0, 36.3, 19.6, 13.7, 13.7 s and `texts` 45.4, 19.2, 12.2, 10.8, 10.9 s at 1, 2, 4, 8, 16
jobs, flat past 8.

c2j at 8334716aa (`bin/arbace-go --compile-aot STAGE0 DIR`, 247 sources, 36,840 classes): 168 s of wall, 478 s user and
3.3 s system, 16.76 GiB peak, on the Mac. It prints no phase split (§10). The host compiled the same input with the same
command: `aot.runtime` e9fdeeb4d245bec1, `aot.key` 80f714de7eef5555 and the tree's digest `8bf180364d7a5ec4` over 1,325 files,
the Mac's exactly, so c2j's output does not depend on the architecture and the two hosts' program-pass rows compare. Its c2j
took 451 s, beside a gate build's j2g pass at 16 jobs and another j2g: not quiet, so no ratio is drawn from it.

### 8.7 `edge-asked.edn` differs from run to run

The first pass at next writes `OUT/edge-asked.edn` (arbace/j2g/main.ae:2180, `edge/asked-text`, edge.ae:300), the
questions bin/j2g-edge verify answers. Its digest differed in every run (the rows' `edge_asked`), while the rest of the
output did not. Two runs at 16 jobs with both copies kept (`eval-edge`): the files are the same size (1,234,365 bytes) and
differ in one line, the `:exists` section's set, by two strings of its 474: `"java.io.File..p1__100548#"` against
`"java.io.File..p1__100550#"`, `"java.util.Date..p1__104513#"` against `"java.util.Date..p1__104163#"`. The set is printed
sorted in both: it is **content, not order**. A sorted write would not make it stable.

The cause: `cut-candidates` (arbace/j2g/embed.ae:185) scans every embedded source's text with `names` (embed.ae:150), which
reads it with `read-all` in `m/par-mapv`. Its import-list rule (embed.ae:164-167) takes any list whose head is
package-like and whose other elements are symbols for `(pkg Name ...)`. A constructor call with symbol arguments matches:
`(java.io.File. path)` gives `"java.io.File..path"`. In the `:exists` section 90 strings are of that form (`grep -o
'"[^"]*\.\.[^"]*"' | sort -u | wc -l`); 88 are the same in every run. The two that move come from `#(...)` literals,
`#(java.util.Date. %)` (arbace/spec/gen/alpha.ae:166) and `#(... (java.io.File. ^String %))` (arbace/cpp/check.ae:238,
arbace/asm/tablegen.ae:1031): the reader spells `%` `p1__N#`, N from its gensym counter, which the parallel readers share,
so N follows the schedule. `edge/jvm? :exists` (edge.ae:51) records each candidate as a question; the edge answers no,
and the translation is unaffected. Two fixes, for a later task: (a) `names` skips a head that ends with `.` (a constructor),
which removes all 90; (b) the reader's gensym counter fixed per text, which stabilises only the two.

The program-pass rows have no `edge-asked.edn`: they run j2g at 8334716aa, whose j2g has no writer (`git show
8334716aa:arbace/j2g/main.ae | grep -c edge-asked.edn` gives 0); it came with a2e3d46ec (2026-11-30, "j2g's edge without
the JVM"). The gate build's program passes write it (bin/arbace-go keeps `KEY20/amd64/{j2g,j2g-tests}/edge-asked.edn`). Its
absence here is a version fact, not a property of `--program --input`.

### 8.8 Where j2g is bound, and the hardware question

The user's question: does the Mac do better at this task, with fewer cores but more memory bandwidth? It stands on three
measurements: the first pass's curve from 1 to 16 jobs; the program pass at 16 jobs at 20, 30 and 36 GiB; and the host's
half, appendix A's script run there. The program pass's sweep over `J2G_JOBS` was dropped by the user's choice, for time,
once the 20 GiB rows showed that the collector, not the cores, bounds it. No figure below for the program pass at other
job counts is measured.

**The first pass** (`eval` at next, 20 GiB, quiet, every row valid):

| J2G_JOBS | 1 | 2 | 4 | 8 | 12 | 16 |
|---|---|---|---|---|---|---|
| wall s | 202.4 | 124.3 | 92.0 | 81.7 | 81.5 | 81.2 |
| CPU s | 243.2 | 257.7 | 278.5 | 312.9 | 314.9 | 312.5 |
| CPU / wall | 1.20 | 2.07 | 3.03 | 3.83 | 3.86 | 3.85 |
| speed-up over 1 | 1.00 | 1.63 | 2.20 | 2.48 | 2.48 | 2.49 |

The prediction (12 and 16 jobs oversubscribe 8 vCPUs, so no gain past 8) holds: 81.7, 81.5 and 81.2 s, within noise, and
the CPU the same. Past 4 the curve is set by the serial part, not the cores: the runtime's analysis (32 s at every job
count), the reach (4.5 s) and the serial steps of the write; an Amdahl curve with about 73 s of serial work (fitted at 1 and 16 jobs) is
within 15% at 2 and 4. The Mac's 8 performance cores at 3.26 GHz all-core take this pass; the host's 16 jobs on 64 vCPUs would do no better
than its 8 unless its serial part is faster per core.

**The program pass** is bound by the collector at 20 GiB: 76% of its CPU and a mark phase over 83% of the wall, the eight
vCPUs saturated (7.56 CPU per wall second) mostly by marking. At 30 GiB the same pass takes 2.37 times less wall, at 36 GiB
3.60 times less. Raising the limit is worth more than any core count could be on this host: at 16 jobs on 8 vCPUs the
pass already uses all eight, and the work it saves is the collector's. What remains at 36 GiB is the mutator's parallelism
(about 3.2 CPUs of 8 on average) and the collector's idle workers on the rest.

**What it predicts for the cache and for key-window builds on the Mac:**
- the cache (J2C5) takes the classes' translation, 75% of the program pass's wall at 20 GiB and 67% at 36 GiB; with the
  limit raised, the cache saves the mutator's work and the allocation it makes, and so also the collector's cycles in that
  step: the two levers compound rather than overlap;
- the Mac's key-window build would be bound by the same collector at the same limit; with 64 GB it can run a 36 GiB limit
  alone, as the host can under the heavy lock only beside small jobs (§8.4);
- the memory bandwidth question needs the host's rows: the collector's mark is pointer-chasing, bound by memory latency more
  than by bandwidth, and the Mac's per-core speed and memory both enter it. The host's `prog-compiled` rows at 20, 30 and 36
  GiB against the Mac's, at the same digest, answer it: if the host's 16 jobs on 64 vCPUs mark faster per cycle than the Mac's
  eight P-cores (24 s of GC CPU a cycle here), the host's wall at 20 GiB is lower; the cycles' count (310, 126, 65) depends on the
  limit and the allocation, not on the CPU, and should be about the same on both.

The host's 10 s for loading `arbace/j2g/main.ae` was measured beside a gate build; the Mac's 2.1 s (quiet) is not comparable
with it.

## 9. The mix: the least time within reasonable memory

Three levers move the program pass's wall: the memory limit L (`J2G_GOMEMLIMIT`, J2C1), the evaluated share E (the
namespaces stage 0 evaluates because the checkout's differ from its embedded copies: J2C2, J2C3), and the cache's hit rate H
(J2C4-J2C8). This section puts them in one model fitted to the Mac's rows, states "reasonable memory" as declaration caps,
and ranks the levers.

### 9.1 One model

The program pass splits into four phases. From the gctrace timestamps set against the `.phases` lines (each cycle assigned
to the phase it started in; the start offset is the wall less the phases' sum), the allocation and the collector's work by
phase, compiled j2g, 16 jobs:

| phase | wall s at 20 / 30 / 36 GiB | allocated GB (20 / 30 / 36) | GC cycles (20 / 30 / 36) | GC CPU s (20 / 30 / 36) | live heap GB, mean (max) at 30 GiB |
|---|---|---|---|---|---|
| start and load (read, declare, analysis) | 215 / 88 / 81 | 173 / 172 / 167 | 69 / 26 / 17 | 1,046 / 285 / 156 | 9.6 (14.7) |
| reach | 30 / 16 / 13 | 10 / 7 / 16 | 7 / 2 / 2 | 180 / 46 / 51 | 14.5 (15.1) |
| translate (`classes` and the generated steps) | 1,049 / 433 / 264 | 338 / 323 / 320 | 223 / 92 / 43 | 6,242 / 2,236 / 1,125 | 14.8 (17.0) |
| write (texts, resources) and exit | 60 / 33 / 24 | 18 / 18 / 12 | 11 / 6 / 3 | 317 / 154 / 88 | 16.0 (16.8) |

The allocation is the same at every limit (about 520 GB: 33% in the load, 63% in the translation); the live heap reaches
about 14.5 GB by the end of the load and grows by 1-2 GB in the translation. So the live heap is mostly the analyzed world,
which a per-class cache does not remove: **an estimate**, from the heap after each cycle by phase, not a heap profile (§10).

The model:

    wall(L, E, H) = F(E, H) + k x g(L) x A(H)

- A(H) = A_rest + A_tr x (1 - H): the allocation, A_rest = 195 GB (load, reach, write), A_tr = 325 GB (translation); a hit
  skips its class's translation and its allocation, nothing else;
- g(L) = the GC CPU per GB allocated, measured: 14.5, 11.6, 5.24 and 2.76 s/GB at 20, 24, 30 and 36 GiB (the GC CPU a cycle,
  21-28 s, over the allocation a cycle, h(L) = 1.74, 2.44, 4.12, 7.92 GB); convex in L, read off the rows, not interpolated
  (§8.4);
- k = 0.154 s of wall per s of GC CPU on the Mac (the fit of §8.4, all GC CPU: its 8 Ps are saturated);
- F(E, H) = the non-GC wall: 158 s compiled (the fit's intercept), of which the translation's 91 s (its wall at 36 GiB less
  k x its GC CPU) and the rest 67 s; E multiplies it by 1.74, the evaluated factor on
  the non-GC CPU (§8.3), and the allocation by 1.08; a hit saves its class's share of
  the translation's 91 s less the cost of reading the entry, taken here as 10% of a translation (an assumption: no entry
  exists to time).

Checks against the rows the line was not drawn from: 576 s at 30 GiB (570 measured), 1,087 s at 24 GiB from its measured
g (1,108 measured; 884 s from g interpolated, §8.4), and with E 511 s at 36 GiB (500 measured, prog-forced-36g).

**E and L interact, weakly**: evaluation allocates 8% more and leaves the live heap where it is (§8.3), so E multiplies
the GC term by 1.08 and does not move h(L). Those 8% cost about 87 s at 20 GiB and about 17 s at 36 GiB on the Mac; the rest
of E's cost is its own CPU (the 1.74), the same at every limit.

**H from the churn** of window-1210's shipped program against next's (Part A §2; 7,710 files): 5,483 identical, 1,901 that
differ only by gensym numbers, 183 changed, 143 new. With unit-local names (J2C4, Part A §3.3 (iii)) the gensym-only files
hit too: H is about 0.95 ((5,483 + 1,901) / 7,710). Without them only the identical files hit: H about 0.71. The files
stand in for classes (a file is a class's output, or a package's generated part); the cache's real H is measured only once
it records its keys (§10).

### 9.2 Predicted wall on the Mac (program pass, 16 jobs)

| L | peak RSS GiB | declaration (HEAVY_MEM_GIB) | E = 0, H = 0 | E = next's 20, H = 0 | E = 0, H = 0.71 | E = 0, H = 0.95 |
|---|---|---|---|---|---|---|
| 20 GiB | 24.02 | 27 | **1,353** (model 1,313) | 1,518 | 742 | 549 |
| 24 GiB | 26.15 | 29 | **1,108** (model 1,087) | 1,274 | 617 | 457 |
| 30 GiB | 31.14 | 35 | **570** (model 576) | 725 | 332 | 250 |
| 36 GiB | 37.01 | 41 | **376** (model 378) | **500** (model 511) | 222 | 169 |
| 42 GiB (extrapolated, no row) | about 43 | about 48 | about 317 | about 446 | about 188 | about 145 |

(In bold the measured rows; the rest is the model, with H's entry cost an assumption. Measured walls at 16 jobs, compiled j2g
at 8334716aa; E is the 18 namespaces next evaluates there.)

### 9.3 "Reasonable memory" as caps

The declaration is the measured peak x 1.1, rounded up; the peak is about L + 1 GiB at 30 and 36 GiB and L + 4 GiB at 20
GiB (the soft limit overrun when the collector runs back to back). The cache leaves the live heap about where it is (§9.1),
so the same caps hold with it.

| cap (declaration) | best L | best E, H | the Mac's wall, H = 0 / 0.71 / 0.95 | the host: what it leaves the other slots | the Mac VM (64 GB, one job) |
|---|---|---|---|---|---|
| 27 GiB (the 20 GiB limit's own need; go-build and javac-tool declare 33 today) | 20 GiB (24 GiB peaks at 26.15 GiB, declaration 29: just over; 22 GiB unmeasured) | 0, the highest | 1,353 / 742 / 549 s | 62 GB is about 57.7 GiB: with the cap counted at 125% (34 GiB), about 21 GiB for the other slots, one more mid-sized job | fits |
| 35 GiB | 30 GiB | 0, the highest | 570 / 332 / 250 s | counted at 44 GiB, about 12 GiB for the others: small jobs only | fits |
| 41 GiB | 36 GiB | 0, the highest | 376 / 222 / 169 s | counted at 51 GiB, about 5 GiB: the job runs nearly alone. By declaration alone (41 + 2 x 8) two small jobs beside it; two such jobs at once need 82 GiB, more than the host has | fits |
| 48 GiB | about 42 GiB (extrapolated: no row) | 0, the highest | about 317 / 188 / 145 s | not on the host | fits alone: MemTotal 62.7 GiB |

The best E is 0 and the best H the highest under every cap: they cost no memory (E's own effect on memory is none: its peak was 36.12 GiB
against compiled's 37.01 at 36 GiB).

### 9.4 The host's constants

The model's constants are the Mac's. The host's two rows (16 jobs at 20 and 36 GiB, appendix A's script, gctrace kept)
give its own:
- the cycles at each L: they depend on the allocation and the limit, not on the CPU, and should be the Mac's (310 and 65);
  if so, h(L) carries over;
- c_host, its GC CPU per cycle (the Mac's is 24-26 s): the row's GC CPU over its cycles;
- the split of that CPU by kind (gctrace's `A+B/C/D+E`): assist (B) runs on the mutator's own goroutines and costs wall;
  the dedicated workers (C) take 25% of GOMAXPROCS, 16 Ps of the host's 64, beside j2g's 16 jobs, so they take no core from
  the mutator; the idle workers (D) soak up the Ps the mutator leaves idle (up to 48 there). On the Mac all eight Ps are
  busy and the data do not separate the kinds well: wall fits all GC CPU within 1% at 30 GiB, assist plus dedicated plus STW
  within 4%, assist alone within 12%. On the host the wall should follow the assists and the STW mainly;
- F_host and k_host: wall = F_host + k_host x (assist + STW CPU), two rows, two unknowns. Its prediction at another limit
  is F_host + k_host x c_assist(L) x A / h(L), with c_assist(L) the assist CPU a cycle (the Mac's: 5.1, 6.0 and 6.8 s at 20,
  30 and 36 GiB).

On the Mac the assists are 1,595, 756 and 444 s at 20, 30 and 36 GiB. If they alone cost the host's wall, spread over the
mutator's 2 to 3 busy goroutines, L saves about 400-500 s of the host's program pass between 20 and 36 GiB, against 978 s on
the Mac: **L is likely a smaller wall lever on the host than on the Mac**, because the host's free Ps absorb the dedicated
and idle marking. The host's two rows decide it.

### 9.5 The ranking, and the recommendation

| lever | saves on the Mac's program pass (wall) | costs |
|---|---|---|
| L: 20 to 36 GiB | 978 s (1,353 to 376 s), measured | a line (`J2G_GOMEMLIMIT`) and the declarations (§8.4): one slot's worth of the host's memory while it runs |
| E: next's 20 evaluated to none | at 36 GiB 124 s (500 to 376 s), measured; at 20 GiB about 205 s (model) | a re-seed per window (a fixpoint and a verify, about a gate build) or the later passes on the gate build's own executable (J2C2, half a day) |
| H: 0.71 / 0.95 | at 36 GiB 156 / 209 s of 378 (model); at 20 GiB 571 / 764 s of 1,313 | J2C4 (a day) then the cache (three to five days) and its upkeep |

Per unit of cost, L comes first by far: a configuration change for the largest measured saving. E second: it costs no code
with a re-seed cadence, and J2C2 removes it from two of the gate build's three runs for half a day's work. H last: the
largest saving left once L and E are taken (at 36 GiB with E = 0: 378 s to 222 s at H = 0.71, 169 s at 0.95), and the most code.

**Recommended first: L at 30 GiB (declaration 35) on the host now, 36 GiB (41) where the job may run nearly alone (the
night's builds, the Mac), and E = 0 by J2C2 for the second run and the test build.** The next 10% after that
(from 376 s at 36 GiB: a 42 GiB limit is about 16% on the Mac alone, extrapolated and over the host's room; the
cache's first step, H = 0.71, is 41%) costs the cache: J2C4 first, then J2C5-J2C8.

## 10. What could not be measured without a code change

- **The cache's hit rate**: it needs the recording of each class's consulted facts (J2C6), which j2g does not do. §2's
  estimate stands on the host's churn of the output, not on keys.
- **The time per class beyond the slowest**: `J2G_CLASS_TIMES` prints the slowest 25 classes; a distribution of the
  `apart` times (what a hit saves per class) needs j2g to print them all.
- **The live heap by phase**: gctrace gives the live heap after each cycle; which phase holds it (the world's declarations,
  the analyzed bodies, the merged output) needs `J2G_MEM` per phase with a heap profile, which j2g does not write.
- **The compressed size of an entry**: needs the value's printed form (J2C5), which does not exist.
- **c2j's split** between preparing the namespaces and emitting the classes: c2j prints its total alone.
- **Memory bandwidth and the cores' stalls**: the guest has no PMU access to the Mac's counters; the host's `perf` could
  measure its side. Whether the collector's mark is bound by memory latency or by the cores is inferred (§8.8), not
  measured.
- **The program pass at the window's commits on the Mac**: compiled namespaces at next need a gate build (stage 0's runtime
  is not next's), about 3 to 4 hours on the host and not attempted on the Mac; the program pass at 8334716aa stands in for it.

## 11. Savings, cost and risks

Per key window, the host's j2g time is about 11,400 s (the gate build's three runs and javac's tool's two). In the order of
§7, each with what it saves of that and what it costs:

| step | saves per window (host, estimated) | cost | risk |
|---|---|---|---|
| J2C1 (a) the memory limit, 30 GiB | the program passes' GC: on the Mac 2.37x on the program pass (§8.4); if the host's runs are as GC-bound, about half of the 11,400 s | a configuration change and the declarations (§8.4); hours | a smaller admission margin under the heavy lock: two such jobs need 70 GiB declared |
| J2C2 (a) the later passes on a compiled j2g | the evaluated share of the second run and the test build: §8.3's factor applied to them | half a day: bin/arbace-go's host for the second run and the test build, the fixpoint's check unchanged | an output that depends on the host would show as a fixpoint failure; §8.3's digests test it first |
| J2C3 (a) a re-seed cadence | the same factor on the first run and on javac's tool's passes, which J2C2 cannot reach | a fixpoint and a verify per re-seed, about a gate build's price | the seed's churn in the history |
| J2C4 unit-local names | no time by itself; the output's churn between windows (§2) and the cache's prerequisite | about a day with its tests | every file's names change once |
| J2C5-J2C8 the cache | the classes' translation of the hits: on the Mac the program pass's `classes` step is 75% of its wall at 20 GiB and 73% at 30 GiB; across a window's runs, most of the second and third runs' and javac's second pass's | three to five days: the recording of the consulted facts, the store, the proof and its controls | a missed fact in the key gives a stale class; J2C7's rotating re-translation and the weekly run without the cache bound it |
| J2C9 the serial analysis in tasks | the first pass's serial 15-32 s on the Mac, a larger share on the host (§8.8) | about a day after J2C4 | the analysis's order is part of today's output (§1.3) until J2C4 |
| J2C10 javac's first pass | 3,176 s on the host when the reader's key moves | (a) with the cache; (b) a spike of a day | (b) unproven: c2j against interpreted classes |

The ordering: J2C1 first (no code, the largest measured lever), then J2C2 and J2C3 (small, and they only change which
executable runs j2g), then J2C4 and the cache.

## Appendix A: the benchmark script

Extract it with:

```
awk '/^<!-- j2g-bench.sh end -->$/ { p = 0 } p && !/^```/ { print } /^<!-- j2g-bench.sh begin -->$/ { p = 1 }' doc/go/J2G-CACHE-SURVEY.md > .tmp/j2g-bench.sh
```

**The host's runs.** The program pass needs the namespaces compiled at 8334716aa, the commit that pins seed c8aea390 (its
runtime key is stage 0's): in a detached worktree of 8334716aa, `bin/arbace-go --compile-aot STAGE0 .tmp/seed-aot` (the tree
in `.tmp/seed-aot/aot`, its digest `8bf180364d7a5ec4` over 1,325 files on both hosts). Then, from the extracted script, one
at a time (`K` the worktree, `S0` stage 0):

```
BENCH_ROOT=$K BENCH_INPUT=$K/.tmp/seed-aot/aot BENCH_EXE=$S0 BENCH_VARIANT=prog-compiled \
  HEAVY_MEM_GIB=27 bin/heavy-lock bash .tmp/j2g-bench.sh 16
BENCH_ROOT=$K BENCH_INPUT=$K/.tmp/seed-aot/aot BENCH_EXE=$S0 BENCH_VARIANT=prog-compiled-36g \
  BENCH_GOMEMLIMIT=36GiB BENCH_VMEM_KIB=56623104 HEAVY_MEM_GIB=41 bin/heavy-lock bash .tmp/j2g-bench.sh 16
```

HEAVY_MEM_GIB is the Mac's measured peak x 1.1, rounded up: 27 at 20 GiB (24.02 GiB), 29 at 24 GiB (26.15), 35 at 30 GiB
(31.14), 41 at 36 GiB (37.01); the first pass (no `BENCH_INPUT`, the checkout at next) 23 (20.11 GiB). Each row's digest
must be `160777bd7a28cb6f`, the Mac's.

<!-- j2g-bench.sh begin -->
```bash
#!/bin/bash
# j2g-bench.sh: one j2g whole-program pass timed at several J2G_JOBS (doc/go/J2G-CACHE-SURVEY.md, Part B, appendix A).
#
# The pass: bin/j2g --program --out DIR in the checkout BENCH_ROOT, on the executable BENCH_EXE: the runtime
# (arbace/lang) and the JDK's committed forms (jdk/forms) translated as the program's first pass when the host's
# runtime is not the checkout's (bin/arbace-go's two-run build); no --input of compiled namespaces, no --gotable,
# so it needs no gate build. Each run's row: wall, user+sys CPU, peak RSS (busybox time -v), the collector's CPU
# summed from GODEBUG=gctrace=1, the Ps the collector reports (GOMAXPROCS), the CPUs the run was allowed, and the
# digest of the output tree (report.edn left out: it holds the run's times).
#
# Usage: j2g-bench.sh [JOBS...]
#   JOBS: the J2G_JOBS values in run order; default 16 8 4 12 2 1, with 32 and 64 after 12 when the host has at
#   least that many CPUs online (/sys/devices/system/cpu/online, never nproc: a pin narrows nproc).
# Environment (every one optional):
#   BENCH_VARIANT   the row's variant name (default "eval"): eval (stage 0, the checkout's changed tools evaluated),
#                   compiled (a checkout whose tools equal the executable's embedded copies), forced (BENCH_EVAL_NS),
#                   gate (the gate's executable)
#   BENCH_ROOT      the checkout j2g runs in (default: the top of the git checkout holding the current directory)
#   BENCH_EXE       the executable (default ARBACE_HOST_EXE, else BENCH_ROOT/target/seed/ARCH/arbace)
#   BENCH_INPUT     a tree of compiled namespaces given to j2g as --input (bin/arbace-go --compile-aot HOST DIR's
#                   DIR/aot: the checkout's namespaces compiled by c2j on HOST, which needs HOST's runtime to be the
#                   checkout's); with it the pass is the shipped program's one-pass j2g run (bin/arbace-go --build)
#   BENCH_EVAL_NS   namespaces loaded from BENCH_ROOT's sources, evaluated, before j2g's (bin/j2g's J2G_SOURCES), in
#                   an order the script computes from their ns forms; "next20" names the 20 that stage 0 c8aea390
#                   evaluates at next e4316b396 (arbace.classes.env, arbace.classes.analyze and 18 of arbace.j2g)
#   BENCH_OUT       the results' directory (default .tmp/j2g-bench/VARIANT-ARCH in the invoking checkout)
#   BENCH_GOMEMLIMIT j2g's GOMEMLIMIT (default 20GiB, bin/j2g's own default, set explicitly: J2G_GOMEMLIMIT)
#   BENCH_GOGC      GOGC (default 400, bin/j2g's)
#   BENCH_VMEM_KIB  each run's ulimit -v in KiB (default 50331648, 48 GiB)
#   BENCH_J2G_ENV   more of j2g's environment for every run, words NAME=VALUE of J2G_* (J2G_STREAM=0: the whole run, not
#                   streamed; J2G_WINDOW=N: the streamed run's window), recorded in env.txt
#   BENCH_KEEP=1    keep each run's output tree (default: removed once digested; its file list and digests kept)
#   BENCH_QUIET_CPUS the quiet flag's threshold: a run is quiet when the rest of the system used under this many CPUs on
#                   average over it (default 0.5): /proc/stat's busy jiffies over the run less the run's own user+sys
# The host runs it under its big-job lock: HEAVY_MEM_GIB=<the survey's figure> bin/heavy-lock j2g-bench.sh.
# Files: OUT/env.txt (the conditions), OUT/evaluated.txt (the namespaces evaluated), OUT/rows.tsv (a row a run),
# OUT/run-VARIANT-JOBS.{log,gc,time,files,cpus,phases}.
set -uo pipefail
die() { echo "j2g-bench: $*" >&2; exit 1; }
home=$(git rev-parse --show-toplevel 2>/dev/null) || die "run it inside a git checkout"
root=$(cd "${BENCH_ROOT:-$home}" && pwd) || die "no checkout ${BENCH_ROOT:-}"
[ -x "$root/bin/j2g" ] && [ -d "$root/jdk/forms" ] || die "$root is not an Arbace checkout (bin/j2g, jdk/forms)"
case $(uname -m) in aarch64|arm64) arch=arm64 ;; x86_64|amd64) arch=amd64 ;; *) die "unknown machine $(uname -m)" ;; esac
variant=${BENCH_VARIANT:-eval}
exe=${BENCH_EXE:-${ARBACE_HOST_EXE:-$root/target/seed/$arch/arbace}}
[ -x "$exe" ] || die "no executable $exe (BENCH_EXE)"
for w in ${BENCH_J2G_ENV:-}; do case $w in J2G_[A-Z_]*=*) ;; *) die "BENCH_J2G_ENV: $w is not J2G_NAME=VALUE" ;; esac; done
[ -z "${BENCH_INPUT:-}" ] || [ -f "$BENCH_INPUT/packages.edn" ] || die "BENCH_INPUT $BENCH_INPUT holds no packages.edn"
[ -z "${BENCH_INPUT:-}" ] || BENCH_INPUT=$(cd "$BENCH_INPUT" && pwd)
exe=$(cd "$(dirname "$exe")" && pwd)/$(basename "$exe")
out=${BENCH_OUT:-$home/.tmp/j2g-bench/$variant-$arch}
mkdir -p "$out" "$root/.tmp/tmp" || die "cannot make $out"
out=$(cd "$out" && pwd)
export TMPDIR=${TMPDIR:-$root/.tmp/tmp}
memlimit=${BENCH_GOMEMLIMIT:-20GiB}
gogc=${BENCH_GOGC:-400}
vmem=${BENCH_VMEM_KIB:-50331648}
online=$(cat /sys/devices/system/cpu/online)
# the CPUs online, counted from the list (0-7,9 -> 9)
ncpu=$(echo "$online" | tr ',' '\n' | awk -F- '{ n += (NF == 2) ? $2 - $1 + 1 : 1 } END { print n }')
if [ $# -gt 0 ]; then jobs_list=("$@"); else
  jobs_list=(16 8 4 12)
  [ "$ncpu" -ge 32 ] && jobs_list+=(32)
  [ "$ncpu" -ge 64 ] && jobs_list+=(64)
  jobs_list+=(2 1)
fi
case ${BENCH_EVAL_NS:-} in
  next20) eval_ns="arbace.classes.env arbace.classes.analyze arbace.j2g.names arbace.j2g.model arbace.j2g.world
    arbace.j2g.reach arbace.j2g.meta arbace.j2g.edge arbace.j2g.embed arbace.j2g.prune arbace.j2g.code arbace.j2g.decls
    arbace.j2g.out arbace.j2g.dyn arbace.j2g.dyncf arbace.j2g.fromfn arbace.j2g.checks arbace.j2g.split arbace.j2g.outside
    arbace.j2g.main" ;;
  *) eval_ns=${BENCH_EVAL_NS:-} ;;
esac
# a namespace of the list without a source in BENCH_ROOT is left out (next20 at the seed's commit: arbace.j2g.prune and split are newer)
if [ -n "$eval_ns" ]; then
  keep=
  for n in $eval_ns; do
    if [ -f "$root/$(echo "$n" | tr .- /_).ae" ]; then keep="$keep $n"; else echo "j2g-bench: BENCH_EVAL_NS: $n has no source in $root, left out" >&2; fi
  done
  eval_ns=${keep# }
fi
# a small probe of the executable, 4 GiB at most, in BENCH_ROOT, ARBACE_PATH unset (the embedded sources)
probe() { (ulimit -v 4194304; cd "$root" && env -u ARBACE_PATH -u ARBACE_PATH_FIRST "$exe" "$@"); }

# --- the conditions -----------------------------------------------------------------------------------------------
{
  echo "date: $(date -u +%Y-%m-%dT%H:%M:%SZ)"
  echo "variant: $variant"
  echo "commit: $(git -C "$root" rev-parse HEAD)"
  for d in arbace jdk go overlay bin; do echo "tree $d: $(git -C "$root" rev-parse "HEAD:$d")"; done
  echo "dirty inputs: $(git -C "$root" status --porcelain -- arbace jdk go overlay bin | wc -l)"
  echo "seed pin: $(awk '{ print $1; exit }' "$root/seed/arbace-seed-go.tar.xz.sha256")"
  echo "executable: $exe"
  echo "executable sha256: $(sha256sum "$exe" | awk '{ print $1 }')"
  [ -f "$(dirname "$(dirname "$exe")")/pins" ] && echo "executable's pins (seed, Go, scripts): $(cut -d' ' -f1-3 "$(dirname "$(dirname "$exe")")/pins")"
  echo "executable's version: $(probe -e '(pr *arbace-version*)' 2>&1 | tail -1)"
  echo "checkout's runtime key: $(cd "$root" && . bin/lib/version.bash && arbace_runtime_key "$root")"
  echo "machine: $(uname -m), kernel $(uname -r)"
  echo "cpu: $(grep -m1 -E '^model name' /proc/cpuinfo | sed 's/.*: //')$(grep -E '^CPU (implementer|part)' /proc/cpuinfo | sort | uniq -c | tr -s ' \t' ' ' | tr '\n' ';')"
  echo "nproc: $(nproc)"
  echo "cpus online: $online ($ncpu)"
  echo "this shell's Cpus_allowed_list: $(awk '/^Cpus_allowed_list/ { print $2 }' /proc/self/status)"
  echo "MemTotal: $(awk '/^MemTotal/ { print $2, $3 }' /proc/meminfo)"
  echo "MemAvailable at the start: $(awk '/^MemAvailable/ { print $2, $3 }' /proc/meminfo)"
  echo "GOMAXPROCS: ${GOMAXPROCS:-unset}" "(unset: the CPUs the process may run on; the rows' P column is the collector's count)"
  echo "GOMEMLIMIT: $memlimit (J2G_GOMEMLIMIT)"
  echo "GOGC: $gogc"
  echo "ulimit -v (KiB): $vmem"
  echo "J2G_SOURCES (evaluated on purpose): ${eval_ns:-none}"
  echo "J2G environment: ${BENCH_J2G_ENV:-none}"
  echo "input: ${BENCH_INPUT:-none}"
  if [ -n "${BENCH_INPUT:-}" ]; then
    [ -f "$BENCH_INPUT/packages.edn" ] || echo "input: no packages.edn"
    echo "input key: $(cat "$BENCH_INPUT.key" 2>/dev/null || echo none)"
    echo "input digest: $(cd "$BENCH_INPUT" && find . -type f -print0 | LC_ALL=C sort -z | xargs -0 sha256sum | sha256sum | cut -c1-16) ($(find "$BENCH_INPUT" -type f | wc -l) files)"
  fi
  echo "jobs: ${jobs_list[*]}"
} > "$out/env.txt"
cat "$out/env.txt"
[ "$(git -C "$root" status --porcelain -- arbace jdk go overlay bin | wc -l)" = 0 ] || [ "${BENCH_DIRTY:-}" = 1 ] \
  || die "$root's inputs are not clean (BENCH_DIRTY=1 to run anyway)"

# J2G_SOURCES' order: the namespaces sorted so that each comes after those of the list it requires (from their ns
# forms, read by the executable); a namespace of the list loaded by a require instead (compiled) shows in the loaded log
if [ -n "$eval_ns" ]; then
  printf '%s\n' $eval_ns > "$out/eval-ns.txt"
  sorted=$(BENCH_NS_FILE=$out/eval-ns.txt probe -e '(let [ns (vec (line-seq (java.io.BufferedReader. (java.io.FileReader. (System/getenv "BENCH_NS_FILE")))))
      file (fn [n] (str (-> n (.replace "." "/") (.replace "-" "_")) ".ae"))
      deps (into {} (for [n ns] (let [f (with-open [r (java.io.PushbackReader. (java.io.FileReader. (file n)))] (read r))
                                       req (set (map str (flatten (map seq (filter seq? (filter coll? (rest f)))))))]
                                   [n (filter #(and (not= % n) (contains? req %)) ns)])))
      done (atom []) seen (atom #{})]
  (letfn [(visit [n] (when-not (@seen n) (swap! seen conj n) (run! visit (deps n)) (swap! done conj n)))]
    (run! visit ns))
  (println (apply str (interpose " " @done))))' 2>&1 | tail -1)
  [ "$(echo $sorted | wc -w)" = "$(echo $eval_ns | wc -w)" ] || die "BENCH_EVAL_NS: cannot order the namespaces: $sorted"
  eval_ns=$sorted
  echo "J2G_SOURCES in order: $eval_ns" | tee -a "$out/env.txt"
fi

# the namespaces the executable evaluates from the checkout for j2g (RT.load's toolSource rule: a tool's embedded
# source that the checkout's differs from; ARBACE_LOAD_TIMES prints each source loaded from text, not the compiled ones)
(ulimit -v 4194304; cd "$root" && ARBACE_LOAD_TIMES=1 ARBACE_PATH=$root "$exe" -e "(require 'arbace.j2g.main)") \
  2>&1 | grep '^load ' > "$out/evaluated.txt"
echo "evaluated from the checkout by require (ARBACE_LOAD_TIMES): $(wc -l < "$out/evaluated.txt")" | tee -a "$out/env.txt"
sed 's/^/  /' "$out/evaluated.txt"
[ -n "$eval_ns" ] && echo "evaluated by J2G_SOURCES: $(echo $eval_ns | wc -w)" | tee -a "$out/env.txt"

# --- the runs -----------------------------------------------------------------------------------------------------
rows=$out/rows.tsv
[ -f "$rows" ] || printf 'variant\tarch\tjobs\twall_s\tcpu_s\tcpu_per_wall\tpeak_rss_gib\tgc_cpu_s\tgc_share\tgo_gc_pct\tP\tcycles\tcpus_allowed\tvalid\tdigest\tfiles\tstart\tload_start\tload_end\trest_cpus\trest_share\tsteal_s\tquiet\tedge_asked\n' > "$rows"
for j in "${jobs_list[@]}"; do
  tag=run-$variant-$j
  [ -e "$out/$tag.log" ] && tag=$tag-$(date -u +%H%M%S)
  dir=$out/$tag.out
  rm -rf "$dir"
  start=$(date -u +%Y-%m-%dT%H:%M:%SZ)
  echo "== $tag: J2G_JOBS=$j, $start"
  # the system's load: /proc/loadavg, and /proc/stat's busy jiffies (user nice system irq softirq steal) and steal
  load0=$(cut -d' ' -f1-3 /proc/loadavg)
  read -r busy0 steal0 < <(awk '/^cpu / { print $2 + $3 + $4 + $7 + $8 + $9, $9 }' /proc/stat)
  (
    ulimit -v "$vmem"
    cd "$root" || exit 1
    # the run's allowed CPUs, from its own process, at the start and every 10 s (a pin set during the run shows)
    exec env -u ARBACE_HEAVY_CMD J2G_GO_EXE="$exe" J2G_JOBS="$j" J2G_GOMEMLIMIT="$memlimit" GOGC="$gogc" \
      GODEBUG=gctrace=1 ${BENCH_J2G_ENV:-} ${eval_ns:+J2G_SOURCES="$eval_ns"} ARBACE_LOADED_LOG="$out/$tag.loaded" \
      busybox time -v -o "$out/$tag.time" bin/j2g --program ${BENCH_INPUT:+--input "$BENCH_INPUT"} --out "$dir" > "$out/$tag.log" 2> "$out/$tag.gc"
  ) &
  pid=$!
  : > "$out/$tag.cpus"
  while kill -0 "$pid" 2>/dev/null; do
    for p in $(pgrep -P "$pid") "$pid"; do awk -v p="$p" '/^Cpus_allowed_list/ { print p, $2 }' "/proc/$p/status" 2>/dev/null; done >> "$out/$tag.cpus"
    for _ in 1 2 3 4 5 6 7 8 9 10; do kill -0 "$pid" 2>/dev/null || break; sleep 1; done
  done
  wait "$pid"; st=$?
  load1=$(cut -d' ' -f1-3 /proc/loadavg)
  read -r busy1 steal1 < <(awk '/^cpu / { print $2 + $3 + $4 + $7 + $8 + $9, $9 }' /proc/stat)
  t=$out/$tag.time
  field() { awk -F': ' -v k="$1" 'index($0, k) { print $2; exit }' "$t"; }
  wall=$(field 'Elapsed (wall clock)' | awk '{ s = 0; if ($0 ~ /[hms]/) { for (i = 1; i <= NF; i++) { v = $i + 0; if ($i ~ /h$/) s += v * 3600; else if ($i ~ /m$/) s += v * 60; else s += v } } else { n = split($0, a, ":"); for (i = 1; i <= n; i++) s = s * 60 + a[i] } printf "%.1f", s }')
  cpu=$(awk -v u="$(field 'User time')" -v s="$(field 'System time')" 'BEGIN { printf "%.1f", u + s }')
  rss=$(awk -v k="$(field 'Maximum resident set size')" 'BEGIN { printf "%.2f", k / 1048576 }')
  # gctrace: "gc N @Ts P%: a+b+c ms clock, d+e/f/g+h ms cpu, ..., N P": d (sweep termination, STW), e/f/g (mark
  # assist, background, idle), h (mark termination, STW): their sum is the collector's CPU; P% is Go's own figure
  # (the collector's CPU less idle marking over GOMAXPROCS x the time since the start)
  read -r gcs pct ps cycles < <(awk '/^gc [0-9]+ @/ { n++; for (i = 1; i <= NF; i++) if ($i == "cpu,") c = $(i - 2);
      split(c, a, /[+\/]/); for (k in a) ms += a[k]; p = $4; sub(/%:/, "", p); P = $(NF - 1) }
    END { printf "%.1f %s %s %d\n", ms / 1000, (p == "" ? "-" : p), (P == "" ? "-" : P), n }' "$out/$tag.gc")
  # the rest of the system: the busy CPU over the run less the run's own, in CPUs on average and as a share of those online
  hz=$(getconf CLK_TCK)
  read -r rest_cpus rest_share steal_s quiet < <(awk -v b0="$busy0" -v b1="$busy1" -v s0="$steal0" -v s1="$steal1" -v hz="$hz" \
      -v c="$cpu" -v w="$wall" -v n="$ncpu" -v q="${BENCH_QUIET_CPUS:-0.5}" 'BEGIN { r = (b1 - b0) / hz - c; if (r < 0) r = 0
      a = (w > 0) ? r / w : 0; printf "%.2f %.3f %.1f %s\n", a, a / n, (s1 - s0) / hz, (a < q) ? "quiet" : "BUSY" }')
  share=$(awk -v g="$gcs" -v c="$cpu" 'BEGIN { printf "%.3f", (c > 0) ? g / c : 0 }')
  allowed=$(awk '{ print $2 }' "$out/$tag.cpus" | sort -u | tr '\n' ' ' | sed 's/ $//')
  valid=yes
  for a in $allowed; do [ "$a" = "$online" ] || valid="NO (pinned: $a, online $online)"; done
  [ -n "$allowed" ] || valid="unknown (no sample)"
  [ "$st" = 0 ] || valid="NO (j2g's status $st)"
  # the output's digest: every file but report.edn (the run's times) and edge-asked.edn (the questions asked of the edge,
  # kept beside, its own digest the row's edge_asked: its order can differ from run to run), by path and SHA-256
  if [ -d "$dir" ]; then
    cp "$dir/edge-asked.edn" "$out/$tag.edge-asked.edn" 2>/dev/null
    edge=$(sha256sum "$dir/edge-asked.edn" 2>/dev/null | cut -c1-16)
    (cd "$dir" && find . -type f ! -path ./report.edn ! -path ./edge-asked.edn -print0 | LC_ALL=C sort -z | xargs -0 sha256sum) > "$out/$tag.files"
    digest=$(sha256sum < "$out/$tag.files" | cut -c1-16); nfiles=$(wc -l < "$out/$tag.files")
  else digest=-; nfiles=0; edge=-; fi
  grep -E '^j2g: (load \(s\)|steps \(s\)|translated in|reachability|[0-9]+ files, )' "$out/$tag.log" > "$out/$tag.phases"
  [ "${BENCH_KEEP:-}" = 1 ] || rm -rf "$dir"
  printf '%s\t%s\t%s\t%s\t%s\t%s\t%s\t%s\t%s\t%s\t%s\t%s\t%s\t%s\t%s\t%s\t%s\t%s\t%s\t%s\t%s\t%s\t%s\t%s\n' "$variant" "$arch" "$j" "$wall" "$cpu" \
    "$(awk -v c="$cpu" -v w="$wall" 'BEGIN { printf "%.2f", (w > 0) ? c / w : 0 }')" "$rss" "$gcs" "$share" "$pct" "$ps" \
    "$cycles" "$allowed" "$valid" "$digest" "$nfiles" "$start" "$load0" "$load1" "$rest_cpus" "$rest_share" "$steal_s" "$quiet" "${edge:--}" | tee -a "$rows"
  [ -n "$eval_ns" ] && for n in $eval_ns; do
    grep -qx "$(echo "$n" | tr .- /_)" "$out/$tag.loaded" 2>/dev/null && echo "j2g-bench: $n was loaded by a require (compiled), not by J2G_SOURCES" | tee -a "$out/$tag.phases"
  done
  [ "$st" = 0 ] || { tail -20 "$out/$tag.log" >&2; die "$tag failed (status $st): $out/$tag.log"; }
done
echo "j2g-bench: $rows"
```
<!-- j2g-bench.sh end -->
