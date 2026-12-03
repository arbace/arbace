# Stage (c): the split by components (design)

**Built** 2026-12-02 (branch `j2g-scc-1202`): doc/go/J2G-SPEC.md §4.2, "As built: stage (c)", records what was built and
where it departs from this design: a node is a Java forms file rather than a top-level class (j2g writes a file's classes
into one Go file); a package's generated files are explained by their nodes' reach and their lambda adapters' classes';
the forced mode is also `program.edn`'s `:split-pkg-bytes`; the new sample is `test/programs/split-scc`.

Design only, 2026-12-02. It is the third stage of the user's decisions of 2026-12-02 on the Ghidra program's `arbace/lang`
object (doc/JOURNAL.md, "The user's decisions on the Ghidra program's 6.7 GB arbace/lang object"): (a) program builds
without DWARF and one shared DynSub slot map; (b) a program's own classes in `arbace/jp`, with the generated `arbace/jpdyn`
and its shards; (c) before junitg1, the program's classes split over several Go packages along the class graph's strongly
connected components. This note builds on stage (b) as committed on the branch `j2g-split-1202` (fef1773c9, 050c2c7dd,
7fa667895, da4cfcd84; not merged at this writing). Its "As built" will go into J2G-SPEC §4.2 beside stage (b)'s, once both
are merged. The outline is the survey's §4, "Recommended: B2-lite first, B2's grouping as its second step" (the main
checkout's `.tmp/keep/lang-split-1201/NOTE.md`).

**M** = measured, **E** = estimated. The measurements are light probes (Python, under 200 MB, seconds) over the night's
SleighCompile output, read in place: the printed module `.tmp/worktrees/j2g-cut-iface-1201/target/arbace-go/programs/
sleighcompile/work-amd64/mod/lang` (one `J_` file a top-level class), its `j2g/report.edn` and `java-project/forms`. The
script and its outputs are in `.tmp/worktrees/j2g-scc-design-1202/.tmp/scc/` (`pack.py`, `pack-sleighcompile*.txt`).

## 0. Summary

- **The packing rule.** These are the nodes:
  - the program's top-level classes (each with its nested classes, `top-of`);
  - an edge for every class whose Go name the node's Go may write: its supertypes, fields, method descriptors, annotations,
    every class and descriptor named in its reached methods' analyzed nodes, and its cut classes' supertypes.

  Then:
  1. Run Tarjan's algorithm over the nodes in sorted order. Its emission order puts every component after the components
     it depends on.
  2. Pack by first fit with a floor: each component goes into the lowest package that is at or above its dependencies'
     packages and still has room under the budget. The budget is 4 MiB of Java forms per package,
     `J2G_SPLIT_PKG_BYTES`. A component larger than the budget gets a package of its own.
  3. Name the packages in order, `jp_1` … `jp_N`, so that a package imports only lower ones, `lang` and `jrt`. When one
     package holds everything it is named `jp`, and the output is stage (b)'s byte for byte.
- **SleighCompile (M).** The graph has 4,878 nodes, 33,744 edges and 2,871 components. The largest component is 966
  classes, 25.8% of the program's forms (24.7% of its Go with its registrations).
  - At 4 MiB the rule gives **6 packages** of 4.19, 4.19, 4.19, 4.19, 6.96 and 3.18 MB of forms.
  - The largest is that component, at **about 0.49 GB of object without DWARF (E)**, against stage (b)'s single `jp` at
    about 1.9 GB.
  - Splitting duplicates 10% of the literal pool (82 KB of Go) and 10% of the conversions.
- **junitg1 (E).** Its classes are SleighCompile's world plus SoftwareModeling's two test sets, JUnit 4.13.2,
  hamcrest-core 1.3 and the listener. SleighCompile's reach already holds 88% of the ten Ghidra modules' classes (M).
  - The program's forms grow by 7-14%, to 28.8-30.7 MB.
  - That gives **7 or 8 packages**. The largest is still the Ghidra component, at most about 7.4 MB of forms, **about
    0.53 GB**.
  - The whole program is about 2.0-2.2 GB without DWARF. junitg1 would therefore also fit stage (b)'s single `jp` (§6, Q1).
- **Effort (E).** About 650 lines: `arbace/j2g/split.ae` new, `main.ae`, `checks.ae` and the adapters' placement, the
  knobs, and the unit fixture and a programs sample. That is **2-3 agent-days** plus one heavy night's proof on
  SleighCompile.

## 1. The dependency graph

A Go package must import the package of every name it writes qualified (`jp_3.J_..._J`, `jp_3.J_..._J_class`). Calling a
method on a value needs no import. The graph therefore over-approximates the names the translation of a top-level class
writes. A missing edge is caught after the translation (§4). A spurious edge can only merge components or move a class
higher. It never breaks a build.

**Nodes.** The program's own top-level classes, `own` in `split-program!` (the classes `nm/own-class?` puts in `lang`, by
`top-of`). A cut class (outside the world) whose top-level class is an own class is part of that node, because `pkg-of`
puts it in that class's package (`program-packages` is keyed by top-level class). The compiled namespaces' packages
(`aot_*`), `lang` and `jrt` are fixed and are not nodes: an edge to them is dropped (§1.3).

**Where the data comes from.** Everything is in j2g's run after the reach, when `split-program!` runs. The decls are
`a/decl`, `env/info` and `d/class-methods`. The reached methods are `(:reached res)`, with `reach/method-code` giving each
method's analyzed nodes (`<clinit>`'s `:clinit` included). The world's `:source-of` gives the weights. No file is read
again.

### 1.1 The edge kinds

| kind | an edge from the class's node to … | from | needed by |
|---|---|---|---|
| supertypes | `:super`, `:interfaces` (and `:outer`, the same node unless a nested class's outer is another top) | `a/decl` | struct embedding, interface embedding, `jrt.Define`'s `Super`/`Interfaces`, promoted `Impl_` calls |
| field types | every field's descriptor's classes | `a/decl`'s fields | struct fields, statics' Go vars, member tables |
| method descriptors | every declared method's descriptor's classes (the derived ones too: bridges, record methods) | `d/class-methods` | signatures, interface types, the reflection switches (`_invoke`'s casts), member tables' `ParamTypes` |
| code | every class and descriptor named anywhere in the analyzed nodes of each reached method of the class or its nested classes | `reach/method-code` | calls, `new`, field access, casts and `instanceof`, class literals, catches, locals' and temporaries' types, `Up_` conversions, lambdas' interfaces |
| static initializers | the same scan over `<clinit>`'s nodes; `X_Init()` calls are code references | `:clinit` | lazy class initialization (§6.2) |
| cut classes | for a class named in code that is outside T and whose top-level is an own class K: K → the tops of its supertypes in the world (`env/info`) | `env/info` | `j2g_cut.go`'s `Define` of the cut class in K's package names its world supertypes (`out/cut-forms`, `cut-type-expr`) |
| annotations | the annotation types and the class-valued and enum-valued elements of the class's, fields', methods' and parameters' annotations | `a/decl`'s annotations | member tables, AnnotationParser's data |
| FromFn and the conversions | nothing more: FromFn goes in its interface's package (`fromfn/*pkg*`) and names the SAM's descriptor types, which are the interface's or a superinterface's method descriptors (implied below); `Up_From_To` is written in the using package and its two types come from the code scan | | |
| lambdas' markers | not an edge: the adapter of a key `[fi & markers]` is put in the **highest** package among its classes (today `m/pkg` of `fi`; the same package whenever the markers are `lang`/`jrt` classes, so nothing changes below the threshold) | `:markers` | `j2g_lambdas.go` |
| the literal pool | none: each package has its own `Lit_n` (§3) | | |
| registrations | covered by supertypes, field types, method descriptors and annotations (the member tables name the `_class` of those types) | | `j2g_classes.go` |
| Dyn's jpdyn shards | none in the graph: `jpdyn` and `jpdyn_N` come after every `jp_k` and may import any of them; no `jp_k` names them (stage (b)'s order `lang ← jp ← jpdyn ← jpdyn_N`) | | |

**Implied, so left out.**
- A class's inherited method descriptors: the forwarders, default-method calls and promoted `Impl_` it writes. Its
  supertypes are already at or below it, and they reach those types by their own descriptor edges. The edge would add no
  constraint that transitivity does not already give.
- A superinterface's SAM descriptor for FromFn and the adapters, for the same reason.

**The code scan.** This is a generic deep scan, not a per-op one. It visits every map and vector of each node (with an
identity set against shared structure). It includes the keys `reach/walk-nodes` skips (`:b`, `:temp`, `:field`,
`:method`, `:ctor`, `:sam`, `:var`): they hold the locals' and temporaries' types and the members' `:owner`, `:declarer`
and `:desc`, which the Go declarations and selectors name.
- Every string that is a class internal name (in the world, or an own top's nested cut class) or a type or method
  descriptor contributes its classes, mapped by `top-of`.
- A string literal's value (`:const`'s `:value`) is skipped.

The edges reach's `use-st` records are not enough. For example, a local of type `I` assigned a `C` (`Up_C_I`) names
`I`, but reach `use!`s only `C`. And the fast path `use*` skips the record for classes already translated. That is why
the scan is a pass of its own.

**Cost (E).** One parallel walk of the reached methods' nodes, about the work of reach's own scanning of them (reach took
2,825 s for SleighCompile, most of it in resolution and iteration that the walk does not do) spread over `m/jobs`. It is
estimated at under 3 minutes for SleighCompile, with a graph of tens of thousands of edges (33,744 at file level, M). It
runs only when the split is on and there is more than one package's worth of forms, so below the threshold it costs
nothing.

### 1.2 Measured on SleighCompile (M)

SleighCompile's output was not split, so its printed `lang` stands in. A J_ file's edges are the `J_..._J` names its Go
writes, resolved to the defining file by the longest prefix. `j2g_classes.go`'s, `j2g_lambdas.go`'s, `j2g_fromfn.go`'s and
`j2g_cut.go`'s declarations are attributed to their class's file: 38.9 of 40.9 MB of registrations and reflection
switches, the adapters and FromFn whole. This is the graph of what the translation wrote, an under-bound of the designed
over-approximation.

| | |
|---|---|
| nodes (top-level classes, `J_` files) | 4,878 |
| edges | 33,744 |
| components | 2,871 |
| largest | 966 files: 6.96 MB of forms (25.8%), 26.8 MB of Go with its registrations (24.7%); every class `ghidra.*` |
| next | 3 files, 1.91 MB of forms (7.1%: ANTLR's generated `SleighParser`s); 162 files, 1.74 MB (6.5%, `com.*`: Guava's cut); 199 files, 1.28 MB (4.8%) |
| program against the largest | 44.9% of the forms below it (it depends on them), 5.6% above it (they depend on it, in 131 independent groups, the largest 1.8%), 23.7% apart |
| program → `aot_*` imports | none: no `J_` file imports a compiled namespace's package, and no `aot_*` file names a program class |

### 1.3 The compiled namespaces

The packages `aot_*` of a `:main` program may import program packages (stage (b): "the compiled namespaces' packages may
import `jp`"). They are fixed, outside the packing. A program class that names an `aot_*` class while that package imports
a program package at or above it would be a cycle. `checks/import-cycles` reports it, naming the edge. For SleighCompile
there is no such edge in either direction (M). Splitting a program's Java classes around a compiled namespace is not
designed: such a class is an error until a program needs it (§6, Q8).

## 2. Tarjan, the condensation, and packing by size budget

**The weight.** A node weighs the bytes of its top-level class's Java forms file (`(:source-of world)`), the measure
`split-threshold` already uses. For SleighCompile, Go with registrations is 4.0 bytes per forms byte. Object without DWARF
is about 60-71 bytes per forms byte. That figure comes from stage (b)'s estimated `jp` of 1.6-1.9 GB over 26.9 MB of
forms. It is E until tonight's proof measures `jp`'s object.

**Tarjan.** An iterative Tarjan runs over the nodes in sorted order (internal names), each node's successors sorted. Its
emission order is deterministic. It puts every component after every component it reaches, so it is dependencies first,
and it is DFS-local: a component's dependencies are emitted just before it. A component's members are sorted.

**Packing (the rule).** Each component is taken in emission order. Let *floor* be the highest package of its
dependencies, or 0 for none. The component goes into the lowest package at or after *floor* whose weight plus its own
stays within the budget. If no package has room, it goes into a new one after the last (or at *floor*). A component
heavier than the budget gets a new package alone.
- Imports only go from a higher package to a lower one, so the package graph is acyclic by construction.
- Packages are named by index: `jp_1` is the lowest, importing only `lang` and `jrt`.
- One package in all is named `jp`.

**The budget.** `J2G_SPLIT_PKG_BYTES` (`--split-pkg-bytes`) defaults to **4 MiB of forms**: half the split threshold,
about 0.3 GB of object and an estimated 2-4 GiB compile peak per package. The limit is the object's 4 GiB (goobj's uint32
offsets). The budget keeps every package but an oversized component at about 1/14 of that, and makes junitg1's growth
cost packages, not margin.
- A component over the budget is legal, and the report names it.
- An estimated object over 2 GiB (twice SleighCompile's whole program) prints a warning naming the component. Breaking a
  component is not designed (§6, Q4).

| budget (forms) | rule | packages | sizes (MB of forms) | largest object, no DWARF (E) |
|---|---|---:|---|---:|
| 4 MiB | first fit with a floor | 6 | 4.19, 4.19, 4.19, 4.19, 6.96, 3.18 | 0.49 GB |
| 4 MiB | next fit (contiguous) | 7 | 4.19, 4.19, 3.38, 2.46, 6.96, 4.19, 1.56 | 0.49 GB |
| 6 MiB | either | 5 | | 0.49 GB |
| 8 MiB | either | 4 | first fit 8.39, 8.39, 8.39, 1.75 | 0.60 GB |
| 12 MiB | either | 3 | | 0.89 GB |
| (stage (b)) | | 1 | 26.9 | 1.6-1.9 GB |

Measured by the same script with Go bytes (with registrations) as the weight, at 16 MiB of Go: 6 packages, the largest
the big component at 26.8 MB of Go. The rule is not sensitive to which byte measure it packs.

**What the order costs.** With either rule, SleighCompile's packages form a chain: `jp_k` imports almost every lower
one, and the critical path is 100% of the program. They compile one after another, each far smaller than stage (b)'s
`jp`. So the peak falls, but the wall time gains little from parallelism.
- The data shows room for more: 23.7% of the forms is apart from the big component, and 5.6% depends on it in 131
  independent groups.
- A packing for width would put the part below the big component, then the component and the apart part side by side.
  It is left as a refinement (§6, Q5). The `jpdyn_N` shards still compile in parallel after `jpdyn`.

### 2.1 junitg1 (E)

junitg1's java-project is incomplete in the night's worktree (only `antlr-runtime`, `log4j-api` and `log4j-core` were
read before job 4 was stopped), so its classes are counted from the demo repo's records:
- `plan/tests-g1.edn`: the program is `plan/softwaremodeling.edn` plus hamcrest-core 1.3, JUnit 4.13.2, SoftwareModeling's
  `test` and `test.slow` sets and the listener `refjunit`;
- `results/tests-classes-g1.edn` and `ref/classes-jdk26.edn`: the class files by set;
- the store's `work/read-g2-all/forms` for JUnit's and hamcrest's forms.

| | classes (files) | forms |
|---|---:|---:|
| SleighCompile's T, the ten Ghidra modules (M) | 5,263 of 6,009 class files (88%); SoftwareModeling 2,220 of 2,245 | |
| SleighCompile's program forms reached (M) | 4,787 top-level files matched (plus 91 not matched) | 26.6 MB (+ about 0.3) |
| the ten modules' forms not reached (M) | 307 files (Docking 167, Project 52, Graph 40, Gui 21, Generic 14, Help 6, others) | 1.86 MB |
| SoftwareModeling.test and test.slow | 165 class files (130 sources) | 1.09 MB of Java, so about 1.35 MB of forms (1.26 forms per Java byte, M on DB.test) |
| JUnit 4.13.2 | 338 class files | 0.47 MB (M, 251 files) |
| hamcrest-core 1.3, refjunit | 44 + 2 | 0.07 MB (M) |
| **junitg1's program** | | **28.8-30.7 MB (+7% to +14%)** |

- The tests depend on the big component, and nothing in production code depends on them. They do not join it.
- JUnit is a component cluster of its own (about 1.2 MB of Go).
- The unreached rest is mostly `docking.*` and `ghidra.framework.*` of Project. At most 0.4 MB of it is `ghidra.*` that
  could join the big component.

So: **7 or 8 packages** at 4 MiB, the largest **at most about 7.4 MB of forms, about 0.53 GB**, and the whole program
about 2.0-2.2 GB without DWARF. The DynSub shards grow by JUnit's and hamcrest's interfaces' slots (a few percent) and keep
their 600,000-method budget.

## 3. What each package needs of its own

Stage (b) already keeps per-package state for every package in `pkgs`: literal pool, conversions, lambdas, frames, cut
classes and registrations (`main.ae`'s `pkgstates`). The FromFn of its functional interfaces goes in its own package
(`fromfn/*pkg*`, grouped by `m/pkg`). The adapters go in their interface's package, and the entry is qualified by
`nm/pkg-name`. `cmd/arbace/main.go` and `image_types.go` take `@nm/program-pkgs`. All of this is written over a package
list, not over `:jp`. The literal `"jp"` and `#{:jp}` appear only in `split-program!` (and the unit test). So each
`jp_k` gets:

| file | what | across packages |
|---|---|---|
| `J_*.go` | its classes | qualified by `m/class-sym`/`m/go-type` through `pkg-of`, as `lang`'s and `jrt`'s are today |
| `j2g_classes.go` | its classes' `jrt.Define`s, member tables and reflection switches | supers' and member types' `_class` from lower packages; `jrt.Define`'s registry is a map (`go/arbace/jrt/class.ae` :149), so the order of registration across packages is not observable |
| `j2g_strings.go` | its own literal pool (`Lit_n`) | a string used in several packages is interned in each; `jrt.Intern` returns the one `*String`, so Java's literal identity holds; M at 4 MiB: 15,843 literals used, 17,506 summed over the six packages (+1,663, 82 KB of Go) |
| `j2g_up.go` | the `Up_From_To` its code uses | M: 1,159 conversions, 1,271 summed |
| `j2g_lambdas.go` | the adapters of its functional interfaces, and of a `[fi & markers]` key whose highest class is its own (§1.1) | |
| `j2g_fromfn.go` | FromFn of its functional interfaces, set in its `init` | the interface's `_class` is its own |
| `j2g_frames.go` | its functions' frame entries, named `arbace/jp_k.…` (`out/frames-forms` takes `pkg`) | `isEvalInternal` hides `arbace/jpdyn…` only, so a `jp_k` frame is the program's, as stage (b)'s `jp` frames are |
| `j2g_cut.go` | the cut classes whose top-level class is one of its own (`(filter #(= pkg (m/pkg %)) @cuts)`) | their world supertypes are lower (the cut classes' edges, §1.1) |
| no `j2g_start.go`, `j2g_init.go`, `j2g_dyn.go` | start classes and stand-ins are the runtime's (`lang`, `jrt`); Dyn is `lang`'s and `jpdyn`'s | |

**Initialization order across packages.** Go initializes a package's imports first, so every `jp_k`'s registrations,
pools, FromFn and frames are set before any higher package's and before `main`. Only data runs at Go initialization
(§6.3). A class's `jrt.Define` names supertypes in its own or lower packages. Java's statics stay lazy (`X_Init` guards,
§6.2), so no Java code runs at Go initialization in any `jp_k`. No order between packages can be observed beyond what a
single package already has.

**jpdyn.** `jpdyn` imports every `jp_k` that holds a program interface, for `DynCore`'s markers, the interfaces' defaults
and `DynPRegister`'s map. The shards import `jpdyn` and the packages of their proxy classes and slot signatures. These
imports come from `m/class-sym *pkg*` through `pkg-of`, so `dyn.ae` needs no change (`split-ifaces` asks
`nm/program-pkg?`, true of every `jp_k`). The order is `lang ← jp_1 ← … ← jp_N ← jpdyn ← jpdyn_N`, and
`cmd/arbace/main.go` imports them all (the entry's package by name).

**DWARF.** `bin/lib/program.bash`'s `-gcflags=arbace/jp...=-dwarf=false` matches `arbace/jp_k` as it matches `arbace/jp`
and `arbace/jpdyn_N` (Go's `...` matches any string).

## 4. The checks

- **The import-cycle check** (`checks/import-cycles`, stage (b)) runs on every split run, over every file's imports. With
  several packages, a missed edge shows up as a cycle: a lower package naming a class of a higher one, which imports it
  back. The check names the edge and the file.
- **Unexplained imports** (`checks/unexplained-imports`, new, about 30 lines). Every import `jp_i → jp_j` of a file must be
  explained by a graph edge from one of the file's classes to a class of `jp_j`. A file whose import is unexplained names
  the import and the class it names, and so the edge kind the scan missed, before the cycle check fires.
  - In the unit test and with `J2G_SPLIT_CHECK=1` it is an error.
  - In a normal run it is a report line (`report.edn`'s `:split :unexplained`). A forward import that makes no cycle is
    harmless to Go.
- **Byte identity below the threshold.** Under the threshold `split-program!` fills nothing: the shipped, test and gate
  builds, every `test/programs` sample, Java's compiled level's shards and diffcheck's corpora. j2g's output stays byte
  for byte mac/next's, as stage (b) checks today (the dyn, cf and fromfn forms of the fixture). `generated-check`, the
  fixpoint and the seed's verify see no change.
  - Above the threshold, a program whose forms fit in one budget gets one package named `jp`, so its output is stage
    (b)'s byte for byte. The unit test compares it.
- **A forced multi-package mode.** `J2G_SPLIT_PKG_BYTES=1` (or `--split-pkg-bytes 1`) gives every component a package
  of its own. With `--split on` that splits a sample of a few classes.
- **The test plan.**
  1. `bin/j2g-unit` gets `test-split-scc` over a fixture `test/j2g/unit/split-scc/`:
     - `A ↔ B` (one component, so one package);
     - `C` naming `A` (a higher package);
     - an interface `I` with a default method and a lambda target in `C`, with a marker interface `M` in a third package
       (the adapter in the highest of `I` and `M`);
     - a field of a type only named in a local (the code scan's `:b`);
     - a cut nested class of `A`;
     - an annotation with a class-valued element.

     The test checks the graph's edges, Tarjan's components and the names `jp_1…jp_N`, that `import-cycles` and
     `unexplained-imports` are empty, and, at a budget over the fixture, stage (b)'s output. It has a negative control: the
     scan with the field kind turned off must give an unexplained import naming the field's class.
  2. `test/programs/split-proxy` gets a part at `J2G_SPLIT_PKG_BYTES=1` in programs-full. Its interface, its user and its
     main land in different packages: the reify, the deftype, the proxy of `java.io.Writer` and the
     `java.lang.reflect.Proxy` implement `sp.Greeter` from a higher package. A new sample, `split-scc`, adds:
     - `Class.forName` of a class in a higher package;
     - a static initializer chain across packages;
     - an exception's stack trace across packages (frames);
     - a serializable lambda with a marker.

     It runs against its `main.out`.
  3. SleighCompile (heavy, a night: the demo's `bin/run-g1 build` with `--split on` by `:split true`):
     - `report.edn`'s `:split` (the packages, weights and the largest component);
     - `gotimes.txt`'s compile seconds and peak per package;
     - the link;
     - the run judged as job 3's.
  4. Then junitg1 (job 4).

## 5. Code changes by file (E)

| file | change | lines |
|---|---|---:|
| `arbace/j2g/split.ae` (new) | `class-graph` (§1.1: decl edges, the code scan, cut and annotation edges; parallel by class), `tarjan` (iterative, sorted), `pack` (first fit with a floor; the budget; oversized components), `names` (`jp` or `jp_1…jp_N`), the report's map; pure functions over data | 300 |
| `arbace/j2g/main.ae` | `split-program!`: the budget (`--split-pkg-bytes`, `J2G_SPLIT_PKG_BYTES`), the graph and packing when there is more than one budget of forms, `program-packages` and `program-pkgs` filled with every `jp_k`, the report's `:split` (`:packages` with weights and class counts, `:components`, `:largest`, `:oversized`, `:unexplained`); the adapters' loop puts `[fi & markers]` in its highest package; the unexplained-imports pass beside the cycle check | 90 |
| `arbace/j2g/checks.ae` | `unexplained-imports` | 35 |
| `arbace/j2g/names.ae` | docstrings (`program-packages` holding several packages) | 5 |
| `bin/arbace-go`, `bin/lib/program.bash` | `J2G_SPLIT_PKG_BYTES` into the program's key and to j2g; `program.edn`'s `:split-pkg-bytes` | 15 |
| `test/j2g/unit.ae`, `test/j2g/unit/split-scc/` | `test-split-scc` and its fixture, the negative control | 200 |
| `test/programs/split-scc/`, `test/gate/steps.edn` | the sample and programs-full's parts | 60 |
| `doc/go/J2G-SPEC.md`, `doc/go/BUILD.md` | "As built: the split by components" | 40 |
| **total** | | **about 650** |

The effort is **2-3 agent-days** with Opus at high effort. Most of the time goes into the graph's completeness, the unit
fixture and the sample, and every run is light: the fixture and the samples. One heavy night proves it on SleighCompile.
It is built after tonight's proof of stages (a) and (b), on their merged branch.

## 6. Risks and open questions

1. **Does junitg1 need (c) at all?** By §2.1 junitg1's whole program is about 2.0-2.2 GB of object without DWARF, under
   4 GiB in stage (b)'s single `jp`. The survey's 1.5-2x assumed a reach that SleighCompile has in fact mostly taken
   (88% of the ten modules).
   *Recommendation:* keep the order the user decided, but let tonight's measured `jp` object decide whether junitg1
   waits. If `jp` is at most 2.5 GB, run junitg1 on (b) while (c) is built. Stage (c) then buys per-package compile peaks
   (about 3-5 GiB instead of `jp`'s, est. 10-15 GiB) and room for G2 and later programs.
2. **The budget.** 4 MiB (6 packages, the big component the largest) or 8 MiB (4 packages, 0.60 GB).
   *Recommendation:* 4 MiB. Each package stays at a few GiB of compile peak; the cost is two more packages of export
   data and 82 KB of duplicated literals.
3. **The rule: first fit with a floor or next fit.** Next fit keeps the emission order's locality and is the simplest to
   state. First fit gives one package fewer and even sizes.
   *Recommendation:* first fit with a floor, which is deterministic as well.
4. **A component over 4 GiB** cannot be split by this design. Breaking one, for example by extracting interfaces so that
   a cycle goes through an interface package, is a design of its own. SleighCompile's big component is about 0.49 GB, 8x
   below the limit.
   *Recommendation:* warn above an estimated 2 GiB, and design the break only when a program comes near it.
5. **Parallel compile.** The packages form a chain, so they compile serially (§2).
   *Recommendation:* not in (c)'s first build. Measure the chain's wall time on SleighCompile. If it matters, pack the
   part apart from the big component (23.7%) beside it.
6. **Where the graph comes from.** The options are a dedicated scan of the analyzed nodes, or edges recorded by reach's
   `use-st`, which is cheaper but misses locals', temporaries' and conversions' types and the fast path.
   *Recommendation:* the dedicated scan, as an over-approximation, with `unexplained-imports` as its test.
7. **Names.** `jp` for one package, `jp_1…jp_N` (lowest first) for several. The names change when the budget moves
   classes, so Go's cache misses those packages, as it misses every changed package anyway.
   *Recommendation:* as above. Stable boundaries, for example by Java package roots, are not worth the complexity now.
8. **Compiled namespaces naming program classes and back** (§1.3). There is none in SleighCompile.
   *Recommendation:* an error, through the cycle check, until a program needs it.
9. **Lambda adapters with program markers** go in their highest class's package (§1.1), not their interface's. This
   changes the rule only when markers are program interfaces in a higher package. The other choice was an edge from the
   interface to its markers, which can merge components.
   *Recommendation:* the highest package.
