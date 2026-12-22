# Definition hashes as build keys — survey

Status: survey, 2026-12-18 (06:02-06:23 UTC by `date -u`), at the user's request of 2026-12-13, started before the
reaps-18 tag by the user's ruling of 2026-12-18 ("start now": a reading and writing task on the host's idle capacity). Design
work with measurements, not an implementation: no file under `arbace/`, `go/`, `bin/` or `test/` changed; this file and the two
measurement scripts (`tools/defhash/`) are the branch's. Nothing was adopted by it. The decisions were the user's (ruled 2026-12-18, §10; DH3 built since, off by default), as proposals DHS1-DHS14 (§10); the stages are DH0-DH6
(§8).

Base: branch `definition-hash-survey-1218` from `main` `039f5cc05`. The work was reading, light counting and three small
measurement scripts on stage 0 (`target/seed/amd64/arbace`, linked from the worktree `gg5-fix-1216` by `bin/seed --link`, its pins
main's), each run under `GOMAXPROCS=4 GOMEMLIMIT=2GiB`, at most 1.2 GiB resident and 46 s; no build, no gate, no lock, while GG5's
fourth clean run held the host. The scripts are `tools/defhash/census.ae` and `tools/defhash/analyze.ae`; their outputs (and the shell's) are kept outside git in
the main checkout's `.tmp/keep/dhs-1218/` (the history's trees in its `hist/`):

- `census.ae`: every top-level form of the files named, read by Arbace's reader in its own namespace (aliases from its `ns` form),
  one line each: file, namespace, ordinal, head, name, first and last line, a SHA-256 of the form printed with its metadata but
  without positions and with auto-gensyms renamed by order, the link interface (the name's metadata and the parameter vectors),
  and the symbols it names, resolved syntactically. Outputs `census-base.tsv` (the base) and `hist/census.tsv` (the history).
- `analyze.ae`: the graph (definitions as nodes, resolved symbols as edges), Tarjan's SCCs, the cascades as bitsets, and the
  history's table. Output `analysis.txt`.
- shell over the fourth clean run's build tree (`.tmp/gate-clean/039f5cc05…/target/arbace-go/`, read only): the Go packages'
  sizes and imports (`gosizes.txt`, `goimports.txt`, `gocommits.txt`), and the shipped and test builds' j2g trees compared file by
  file (`prog-ship.sha`, `prog-tests.sha`).

Other sources, read only: the build logs of GG5's third and fourth clean runs (`.tmp/gate-clean/240e8b5ee….logs/gate/go-build.log`,
`.tmp/gate-clean/039f5cc05…/.tmp/gate/go-build.log`), the fourth run's `target/arbace-go/aot/` (c2j's output) and `j2g/`;
go-whim's `doc/GRAPH.md` and `doc/LISP-SANDBOX.md` at `80c49bf53cd6` (the copy `bin/go-whim fetch` pins); the Mac's report
`queue:reports/679-cr6-encoding-unit-keys.md` (CR6); arbace-2026's history in the Mac's bare repository (`/root/arbace-mac.git`,
tag `arbace-2026-final`) for the sampled commits; the pinned Go toolchain's `src/cmd/go/internal/work/buildid.go` and `exec.go`
(`/root/tamago-go`). A fact about prior art read from memory and not confirmed from a fetched page is marked **to verify**; a figure
of ours that is not measured is marked **expected**.

Words used: **a unit** is a top-level form of a namespace's source, the unit c2j already receives (each recorded by the prepare
run as `[kind line column lb cb expr events]`, `arbace.c2j.main/units`); **a definition** is a unit that binds a name (`def`,
`defn`, `defmacro`, `deftype`, ...); **an identity** (a stable id) names a unit across edits; **a key** is a hash of everything a
stage's output for the unit depends on, used only to find a cached output.

## Summary

- **Recommended:** stable ids for identity and content hashes as keys only, go-whim's measured answer (DHS1 (a)); the unit a
  top-level form (DHS2 (a)); c2j's key over the *analyzed* unit, after macroexpansion and resolution, as the prepare run already
  records it (DHS3 (a)); dependencies **late-bound**: macros by the content of their closure, linked callees by their link
  interface, not by their bodies (DHS4 (a)); positions out of the key, applied when a namespace's file is assembled (DHS5 (a)).
- **The measurements say where it pays.** Over 50 commits that touched Arbace's compiled namespaces (2026-12-06 to 12-16), a
  commit changed a median of **2.5** top-level forms (mean 3.9, max 21) of **15,899** units. Under late-bound keys a commit re-keys a
  median of **4** units (mean 6.7, max 47); by namespace, 132 (mean 272); by Unison's content cascade, 118 (mean 127, but up to
  14,257 for one form of `arbace.core`); with absolute lines in the key, 71 (mean 144), because **6,899 forms moved without
  changing, 35 times the 195 that changed**. Today every one of the 50 rebuilds the gate executable whole: 85 min in the fourth
  clean run, 104 min in the third, 3 h 44 min on 2026-12-08.
- **c2j's output is not per-definition today**, by design choices that a per-unit key must undo: one constant pool per namespace
  (SA145: a unit's constants are numbered `const-N` in the order of first use across the namespace), one id space per source
  (`fn__1869000009`, `eval…`: a new inner fn renumbers every later one), absolute `:line` metadata everywhere (which j2g carries
  into Go's layout), and guarded direct linking (F5/F6: 267,627 linked call sites name their callee's code class, arity, variadic
  form, primitive signature and speculation mask). Each has a fix in §4; the first three change the output once (an epoch).
- **The gate build's time is mostly not c2j's.** Fourth clean run, 5,125 s: j2g 44% (three whole-program runs), the print and
  `go build` 37%, c2j 15% (the prepare's load of 246 namespaces and the emission, not split in the logs), the links 3%. Two cheaper
  levers sit beside definition hashes: the **first build** (a program of the checkout's runtime, without compiled namespaces, made
  only to host c2j: 2,018 s of 5,125) depends on the runtime, not on the namespaces, and could be keyed so (DHS11); and the **test
  build's j2g run** re-translates to the same output: 7,787 of the shipped build's 7,794 files identical (DH3).
- **38 of the 50 commits changed j2g's own code.** A per-class cache keyed by j2g's whole code would miss every class on those
  commits; keys of the translator's *definitions*, recorded per translated unit (Shake's verifying traces), are what would make
  them incremental (DHS9). That is where Arbace's self-hosting makes definition hashes pay twice.
- **First scope, as the user set it:** c2j's units for Arbace's namespaces (DH1, DH2), with the proof: a one-definition edit
  re-emits that unit alone (and only the units its key graph names: a macro's users, an interface's callers), the namespace's
  files byte for byte a cold full run's, negative controls for each dependency kind, and the fixpoint after the epoch.

## 1. The question

The user, 2026-12-13: each definition identified by a hash of its macroexpanded, name-resolved, position- and metadata-free form,
mutually recursive groups hashed together as one strongly connected component, Java and Go forms with their class or package
environment in the hash; used as an internal identity of compiled units and as build keys, **not** as the language's naming
model: Clojure's vars stay late-bound and rebindable at the REPL.

Why: the gate's keys hash whole directories (`gate_key`, `bin/arbace-go`: every embedded source, `go/`, `overlay/`, `jdk/`, ...),
so one change to an embedded namespace rebuilds the gate executable whole; per-definition keys would let c2j, j2g and the Go build
redo only what changed and its dependents. Also: the fixpoint's G2/G3 differences localised per definition; equal forms
recognised across crops; fetch by hash in a future sandbox REPL (go-whim's `LISP-SANDBOX.md`). First scope: c2j's output for
Arbace's own namespaces, keyed per definition.

doc/CORE-SURVEY.md's last section ("The program as a graph: what go-whim measured", 2026-12-14) set the starting point: measure
first, on Arbace's own namespaces; judge by the two bounds of the post-milestone challenge (every crop expressible, time and space
bounded). CRS21 (keys per unit at every stage) and CR6 (the binary encoding and keys per unit on the flat path, built on the Mac
2026-12-17) are the core plan's side of the same idea.

## 2. Where things stand (measured)

### 2.1 The gate build and its keys

`bin/arbace-go --gate` builds the shipped executable and the test build from stage 0 and caches them under `gate_key`, a SHA-256
over every embedded source and resource, `go/`, `overlay/`, `jdk/` (less javac's), `x509roots/`, `bin/lib/` (less the crops'),
`tamago/goroot/`, the pins and the build's scripts. Inside, the stages have keys of their own, coarser or finer:

| stage | what it is keyed by today | grain |
|---|---|---|
| the first build (runtime only: a host for c2j) | nothing of its own: part of the gate build | the whole program |
| c2j (prepare and emit, `arbace.c2j.main`) | `aot_key`: the runtime key and every embedded source (`arbace_aot_key`) | all 246 sources |
| j2g (three runs: first, shipped, tests) | nothing: always run | the closed world (48,177 classes) |
| the print (`bin/build-go --print-cache`) | per Go package: the host's identity and the package's forms files | a Go package |
| `go build` | gc's action IDs: per package, its files and each dependency's content ID | a Go package |
| the gate's checks hosted on `:gate` | `gate_key` (`:prog` steps: `units.tsv`, per namespace, GT5) | the executable |

The pinned toolchain's `cmd/go` hashes into a compile's action ID each dependency's **content ID**, the hash of the dependency's
compiled archive (`exec.go` line 434, `fmt.Fprintf(h, "import %s %s\n", p1.ImportPath, contentID(a1.buildID))`;
`buildid.go`'s header): a changed package recompiles itself and its direct importers; an importer whose archive comes out
the same stops the cascade there. That is an early cutoff one level deep, keyed by content.

The two clean runs' build logs (`go-build.log`, the seconds each stage printed):

| stage | GG5's third run (`240e8b5ee`) | GG5's fourth run (`039f5cc05`) |
|---|---:|---:|
| first build: j2g (no compiled namespaces) | 1,603 | 1,134 |
| first build: print and `go build` | 1,158 | 884 |
| c2j: prepare (246 namespaces loaded, units recorded) and emission | 927 | 756 |
| shipped: j2g (with c2j's tree) | 673 | 570 |
| shipped: print and `go build` | 447 | 377 |
| shipped: link of the image | 77 | 79 |
| tests: j2g | 607 | 565 |
| tests: print and `go build` | 646 | 642 |
| tests: link | 94 | 85 |
| **built in** | **6,260** | **5,125** |

By tool (the fourth run): **j2g 2,269 s (44%)**, the print and `go build` 1,903 s (37%), **c2j 756 s (15%)**, the links 164 s
(3%), the rest (goi's table, the images) 33 s. The third run gives 46%, 36%, 15% and 3%. On 2026-12-08 (doc/CORE-SURVEY.md §1.6,
13,434 s, before the bounded build's later tuning) j2g was 63%. The fourth run's j2g log splits a whole-program run: the world
read and analysed 127 s (48,177 classes), reachability 41 s (212,272 methods), the classes translated 329 s on 16 jobs, written
21 s.

c2j's 756 s are the prepare run (every embedded namespace required with `ARBACE_COMPILE=1`, each top-level form recorded) and the
emission; the logs do not split them (the files were written in the last 90 s, 15:20:28-15:21:58 UTC). The split is the first
thing DH1 measures.

### 2.2 c2j's unit and its output

**Input.** c2j compiles the units the prepare run recorded (`Compiler$AST/units`): one per top-level form evaluated, with the
analysed expression tree (`expr`, after macroexpansion and resolution: vars as `Var` objects, locals as bindings) and the events
the evaluation caused (deftypes, interfaces, proxies). So c2j's natural grain already is the top-level form, and its input is the
macroexpanded, name-resolved form the user describes.

**Output.** Per source: a loader class (`aot_arbace_walk__init.ae`, its `load` calling each unit in order) and a holder class
(`aot_arbace_walk.ae`), one `defclass` of the namespace holding every fn's code class as a member (37,538 classes in 246 sources;
2.4 a unit), continued in more files when a form is large (`aot_HOLDER.1.ae ...`, SA220). In the fourth run: 1,331 files, 289 MB.
Read in `aot_arbace_walk.ae`, what makes a unit's output depend on more than the unit:

- **One constant pool per namespace** (SA145, doc/STANDALONE-NOTES.md): `postwalk`'s code reads `const-21`, `const-22`,
  `const-23`, fields of the holder numbered by first use across the namespace (`arbace.c2j.emit/const-field`); the pool's string
  encodes every constant of the namespace. A constant added to an early definition renumbers every later one.
- **One id space per source** (`Compiler/sourceIdBase`: a slot of 1,000,000 ids chosen by the path's hash, collisions probed in
  load order): the code classes of inner fns and evals are `fn__1869000009`, `eval1869000004`, `entry_f__1869000024`; a unit that
  makes one more fn, or whose macroexpansion takes one more gensym, renumbers every later class of its source. The names reach Go
  (`A_arbace_walk_eval1869000004_loading__1927001464__auto____1869000005_A_New` in j2g's output).
- **Absolute lines**: every emitted form carries `^{:line N}` of the source, and j2g lays the Go text out on those lines (J2G-SPEC
  §4.3: the Go files open with blank lines up to the first form's line). An edit that adds a line moves every later unit's output,
  in Java forms and in Go.
- **Temporaries are per class** (`gsym`: `root-91`, `linked-92`, numbered per class being emitted): already local.
- **Guarded direct linking** (F5, F6; doc/FUTAMURA-SURVEY.md): a call of a var whose root is a compiled fn is emitted as a guarded
  direct call naming the callee's code class (`arbace.walk$walk/fn-class`, `(cast arbace.core$partial linked-98)`), its arity's
  shape (fixed or `AOTRestFn`), its primitive signature (`invokePrim`) and its speculation mask (`invokeSpec`, F6 step 2, derived
  from the callee's *body*: which parameters meet long-valued operations). The fourth run's `aot.edn`: **267,627 linked sites**,
  16,942 generic, 12,928 primitive. A caller's output therefore depends on each linked callee's **link interface**, not on its
  body: the late binding stays (the guard falls back to the var's root), but the emitted bytes name the callee.

### 2.3 j2g's and Go's grain

- j2g's output is one Go package per source (`arbace/aot_arbace_walk`, 246 packages, **470 MB of the program's 773 MB of Go
  forms**), beside the runtime's packages (`arbace/jrt`, `arbace/lang`, ...). The packages import each other along the namespaces'
  requires: 885 import edges among them; `aot_arbace_core` is imported by 235, `aot_arbace_string` by 159, the next by 21.
  Package sizes: median 0.56 MB, largest `aot_arbace_cpp_sema` 48 MB, `aot_arbace_repr_cpp_diag` 31 MB.
- Go's unit is the package, so per-definition keys reach `go build` only through j2g's output being byte-identical for the
  packages they spare; below the package, gc gives nothing (§3.8).
- **The shipped and test builds' j2g trees are 7,787 of 7,794 files identical** (the test tree has 13 more, the test fixtures'
  classes, which j2g puts in package `arbace/lang`). The test build's j2g run (565 s) recomputes what the shipped run made, and
  its print and `go build` (642 s against the shipped build's 377 s) recompile `arbace/lang` (67 MB of Go, 24 GiB and about 6 min
  alone, doc/go/BUILD.md) because seven of its files changed. A finding outside the question (DHS14).

### 2.4 The census

The 246 sources c2j compiles (`aot.edn`'s `:compiled` at `039f5cc05`): 15.8 MB, 271,840 lines, 227 namespaces (`arbace.core`
spans `core.ae`, `core_print.ae` and nine more files). Read in 25 s, 0.87 GB resident.

| top-level forms | count |
|---|---:|
| all | **15,899** |
| definitions (a `def…` head binding a name) | **14,373**: `defn-` 6,742, `defn` 5,184, `def` 1,956, `defmacro` 266, `deftype` 56, `defonce` 33, `defl` 32, `defmulti` 19, `defprotocol` 16, `defop` 15, `definline` 14, `definterface` 7, `defnode` 6, `defrecord` 5, `defstruct` 5, others 17 |
| effects (a form that changes another definition or a registry) | **626**: `defmethod` 196, `swap!` 107, `set!` 87, `s/def` 72, `alter-var-root` 26, `extend` 19, `add-doc-and-meta` 19, `use-method` 18, `prefer-method` 18, `extend-protocol` 15, `s/fdef` 9, others |
| the namespace's environment | **900**: `declare` 602, `ns` 226, `load` 23, `in-ns` 22, `import` 11, `alias` 5, `require` 3, `comment` 8 |
| forms per namespace | median 29, mean 70, p90 168, max 991 (`arbace.core`; `arbace.cpp.sema` 970) |

Two figures frame the rest: the unit is small (c2j's output averages 18 KB of Java forms a unit, 2.4 classes), and the effects are
few (626, 3.9%) but real: a `defmethod`, an `extend-protocol` or an `alter-var-root` changes what another definition does at run
time without changing that definition's form.

### 2.5 Dependencies and SCCs

Edges: each symbol a form names, resolved syntactically (its namespace's aliases and referrals, the host's `arbace.core`, else
the form's own namespace), kept when it names a definition of the 246. An **estimate**: locals are not tracked, so a local
called `name` counts as a use of `arbace.core/name`; the macroexpansions are not seen (their references are, through the
macros' syntax-quote).

| | |
|---|---:|
| edges | 201,289 (12.7 a form) |
| SCCs | 13,262; **156 of more than one form, holding 2,793 forms** |
| the largest | 367 (`arbace.cpp.sema`'s constant evaluator, two namespaces), **351 (`arbace.core`: `pr-str`, `assert`, `+`, `reduce-kv`, ..., three namespaces)**, 239 and 228 (the two Python PEG parsers' rules), 102 (`arbace.classes.analyze`), 96 (`arbace.go.build`), 90 (`arbace.repr.cpp.parse`), 87 (`arbace.go.check.code`) |
| sizes of the others | 63 pairs, 28 of three, 11 of four, then single components of 5 to 49 |

The cascades, per form (what a change of that form re-keys):

| cascade | median | mean | p90 | p99 | max | forms over 1,000 |
|---|---:|---:|---:|---:|---:|---:|
| **content** (Unison: the form and every form that reaches it) | 48 | 469.5 | 622 | 14,254 | 14,257 | 597 |
| **late-bound** (the form, and the users of every macro whose closure holds it) | **1** | 288.6 | 11 | 12,738 | 12,739 | 357 |

The macros' direct users: median 3, p90 92, max 7,433 (`let`; then `defn-` 6,747, `and` 4,429, `when` 3,609, `cond` 3,472, `or`
3,389, `fn` 2,688). The tail of both cascades is `arbace.core`: a change to the core's 351-form component, or to a helper any core
macro calls at expansion time, re-keys most of the program under either scheme, as it should (the expansions change).

### 2.6 The history: 50 commits

The sample: every non-merge commit after the cut that changed one of the 246 sources (5: `fe3ceb8ab`, `f6a3d21d3`, `23a2e5f32`,
`471358935`, `056b623e4`; the trim `e45db5107` left out), and the 45 newest such commits of arbace-2026 before it (`675ccd435`,
2026-12-06, to `ed9f51f55`, 2026-12-12). Each changed file read before and after (180 files, 46 s), units paired by identity
(namespace, head, name; an unnamed form by its content) and compared by the census's hash. The cascades use the base's graph (an
approximation for the older commits).

| per commit | median | mean | max | sum over 50 |
|---|---:|---:|---:|---:|
| sources changed | 1 | 1.8 | 7 | 90 |
| forms changed | **2.5** | 3.9 | 21 | 195 |
| forms added / removed | 0 / 0 | 1.2 / 0.1 | 11 / 3 | 62 / 5 |
| forms moved only (same content, another line) | 67 | 138 | 910 | **6,899** |
| link interfaces changed (a changed definition whose parameters or name metadata changed) | 0 | 0.5 | 2 | 25 |
| `ns` forms changed | | | | 1 commit |

Units re-keyed (of 15,899) under each grain:

| key | median | mean | max | share of 50 whole rebuilds |
|---|---:|---:|---:|---:|
| today: the gate key (every unit, and every later stage whole) | 15,899 | 15,899 | 15,899 | 100% |
| per namespace (GDS26's grain) | 132 | 272 | 1,636 | 1.7% |
| per definition, content cascade | 118 | 127 | 781 | 0.8% |
| per definition, late-bound, absolute lines in the key | 71 | 144 | 931 | 0.9% |
| **per definition, late-bound, lines out of the key** | **4** | **6.7** | **47** | **0.04%** |

What the sample is: **38 of the 50 commits changed j2g's own namespaces** (`arbace/j2g/`), 12 the Java front end
(`arbace/classes/`), 5 a bridge, 3 C++'s, 1 C's; none changed `arbace.core`, c2j, the build or the runtime. Ten days of the reaps-18
milestone's closing work, so j2g-heavy; ten days of crop work would weigh otherwise.

In Go (j2g's packages, the fourth run's sizes): a commit touched a median of 1 package (max 7) and, with the direct importers
gc recompiles, 13 (max 23): a median of 33.5 MB of the 470 MB of compiled namespaces' Go, 6.1% over the 50, against 100% if j2g's
output moved everywhere. That holds only if j2g's output for the other packages is byte-identical, which today needs the
namespace's lines and numbering not to leak (§2.2) and j2g's own code not to change (38 of 50 did).

### 2.7 One namespace edit: today and per definition

| stage | today (fourth run, s) | per-definition keys | what it needs |
|---|---:|---|---|
| first build | 2,018 | 0 on a hit (**expected**) | a key by the runtime, not the namespaces (DHS11); no definition hash |
| c2j prepare | part of 756 | unchanged: the load is the namespaces' semantics (DHS13) | |
| c2j emission | part of 756 | about 4-7 units of 15,899 (**expected** from §2.6) | DH1, DH2 |
| j2g, shipped | 570 | the analysis (127 s) and reachability (41 s) whole; translation of the classes whose key moved | DH3; j2g's code unchanged, else traces (DHS9) |
| j2g, tests | 565 | as the shipped run, nearly all hits (7,787 of 7,794 files equal) | DH3 |
| print, `go build` | 377 + 642 | per package already; the changed package and its direct importers | output byte-identical elsewhere |
| links | 164 | unchanged: a link is whole | |

## 3. Prior art

### 3.1 go-whim (measured; github.com/arbace/go-whim at `80c49bf53cd6`, `doc/GRAPH.md`, "Content hashes, measured" and "The snapshots as a store")

One C program (vim's, 2.1-4.8 MB, 239,000-545,000 nodes) through 104 phases as one graph of nodes with sequential, stable ids.
Content hashes were built beside the ids, Unison's way: SHA-256 of a node's form with every reference by its target's hash; cycles
as Tarjan SCCs hashed as one unit, ordered by Weisfeiler-Lehman colour refinement so that nothing depends on file order (a first
version broke ties by containment order, and two mutually pointing structs hashed differently in the two orders); equal nodes one
hash. Measured over the 104 boundaries (the 103 snapshots for the store): 3.5% of 26.1 M nodes distinct; a struct member's change moves **1,149 forms by content, 72 by
name** (the type cascade: struct, typedef, every user); hashing a version 85-210 ms. The store that won was **each top-level
unit's own bytes with the stable ids, 10.3%** of the snapshots, against 21.9% for nodes by content hash: a form naming `buf_T` by
id keeps its bytes when `buf_T` changes. Its recommendation, built: *keep the sequential ids; hash at a phase's end, as a key*,
with two keys (by content; types by name) and each analysis saying which it may use. What it teaches here: identity by stable id;
keys computed after the stage, never maintained edit by edit (its incremental hashing from the editor's log was declined as not
exact); a key that is too fine (content) re-keys a fifth of the program, so the key must follow what the stage really reads.

### 3.2 Unison

Every definition identified by a hash of its syntax tree, names replaced by their referents' hashes; a mutually recursive cycle
hashed as one unit, its members `#h.0`, `#h.1`; names are metadata of the codebase, so renaming is free, nothing is recompiled, and
a dependency update is a refactoring the tool walks through with a todo list of the dependents, the codebase never broken midway (unison-lang.org/docs/the-big-idea/: "Each Unison definition is identified by a hash of its syntax tree", "names are just separately stored metadata that don't affect the function's hash", "512-bit SHA3 hashes", "a tidy todo list"; the page does not describe an update procedure beyond that, and the cycle form `#h.0` is not on it).
Unison has no late binding to keep: an update makes new hashes for every dependent, which is exactly the content cascade of §2.5
(p99 14,254 forms here). It shows identity by hash is coherent when the language is designed for it; Arbace's REPL, with vars
rebound in place, is not.

### 3.3 GHC's recompilation avoidance

A module's interface file records a fingerprint (MD5) per exported declaration, and the module's usages: which names of which
modules it used, at which fingerprints. A module recompiles only when something it used changed its fingerprint, not when its
imports' bodies changed (GHC User's Guide, "Separate compilation", recompilation checking, downloads.haskell.org/ghc/latest/docs/users_guide/separate_compilation.html: "a fingerprint (in fact an MD5 hash) of each interface file" and of each declaration, and the fingerprints of everything used at the last compile; GHC's commentary page, gitlab.haskell.org/ghc/ghc/-/wikis/commentary/compiler/recompilation-avoidance, was unreachable, Anubis "Access Denied"). The closest prior art to DHS4 (a): keys per
definition over the *interface* a user reads, with the usage recorded per user. Unfoldings (inlinable bodies) are part of the
interface, as Arbace's macros and speculation masks are.

### 3.4 rustc's incremental compilation

Definitions named by a `DefPathHash`, a hash of their path (crate, module, name, disambiguator), stable across edits and sessions;
queries' results fingerprinted, a red/green marking over the dependency graph re-runs a query only when an input fingerprint moved,
and a re-run whose result has the old fingerprint stops the propagation (rustc-dev-guide, "Incremental compilation in detail", rustc-dev-guide.rust-lang.org/queries/incremental-compilation-in-detail.html:
a 128-bit fingerprint of each query result, hashed by stable equivalents such as `DefPath`s; the red-green marking `try_mark_green`; a re-evaluated node whose result is
unchanged is green and its dependents are not recomputed; the page does not use the words "early cutoff"). The page says the keys of nodes are fingerprints of their query keys; the `DefPathHash` name is not on it. Both halves of go-whim's answer at industrial scale: stable ids for identity, fingerprints for keys, early cutoff.

### 3.5 Bazel and Nix

- Bazel: an action's key is its command line, environment and its inputs' content digests; outputs go to a content-addressed
  store, so an action whose output did not change leaves its dependents' keys unchanged (early cutoff). For Java, dependents compile
  against header jars (ijar, turbine), so a body change does not recompile them (bazel.build/remote/caching: an action has "inputs, output names, a command line, and environment variables", results in an action cache (`/ac/`) and a content-addressable store (`/cas/`); the page states neither content digests as the key nor early cutoff. bazel.build/docs/bazel-and-java: `ijar` "remove[s] everything except call signatures", the resulting jars are "header jars", "used to improve the compilation incrementality"; the page's sentence on when dependents recompile was read only through a summary, and turbine is not described on it (only a toolchain option and "header compilation" in a feature list). **To verify**: the content-digest key, early cutoff and turbine.) That is the interface key of §2.2's linking, at the class's grain.
- Nix: an input-addressed derivation is keyed by its inputs, transitively, so any change rebuilds every dependent; content-addressed
  derivations (RFC 62, experimental) key a dependent by its inputs' outputs, which gives early cutoff (NixOS RFC 62, github.com/NixOS/rfcs/blob/master/rfcs/0062-content-addressed-paths.md: an output id is `(hashModulo(drv), output)`; a dependent's input derivations are resolved to `Realisation(inDrv).path`, a mapping "intentionally not injective"; the RFC speaks of "substantial build cutoffs", not "early cutoff", and of "experimental support" behind the `ca-derivation` flag).
  The two are Arbace's `gate_key` (input-addressed, whole) and the per-unit store this survey proposes.
- "Build systems à la carte" (Mokhov, Mitchell, Peyton Jones, ICFP 2018) names the parts: early cutoff, verifying traces (a task's
  recorded inputs with their hashes, rerun only when one moved) and constructive traces (outputs fetched by key) (**to verify**: the paper's text was not reachable; only that it appeared at ICFP 2018, as *Proc. ACM Program. Lang.* 2(ICFP), and that the journal version is JFP 30, e11, 2020, DOI 10.1017/S0956796820000088, cambridge.org and microsoft.com/en-us/research/publication/build-systems-a-la-carte/).
  DHS9's traces of the translator's definitions are verifying traces.

### 3.6 Clojure's AOT

`compile` writes a class per fn (`ns$name`, inner fns `ns$name$fn__1234`) and a loader `ns__init` with the namespace's constants
as `const__N` fields; the counter behind `fn__1234` is global to the process, so class names depend on load order; there is no
incremental compile below the namespace. Direct linking (Clojure 1.8, `:direct-linking`) makes callers invoke the callee's class
statically, so a callee redefined alone is not seen by callers compiled with it until they are recompiled; `^:redef` and `^:dynamic` vars are never direct linked (clojure.org/reference/compilation, "Direct Linking": "var redefinitions will not be seen by code that has been compiled with direct linking"; "As of Clojure 1.8, the Clojure core library itself is compiled with direct linking"; flag `-Dclojure.compiler.direct-linking=true`). Arbace's F5 linking is guarded (the var's root is checked), so it stays correct at the REPL; but the
emitted bytes depend on the callee all the same.

### 3.7 Arbace's own

- **CR6** (the Mac, 2026-12-17, branch `cr6-p2-1217`, SPEC §16): units on the flat path keyed two ways, SHA-256 of the unit's
  encoded section (by name) and over the reference graph's SCCs (by content); each unit with its own string table and positions
  (relative to a base line, delta-coded); names resolved to link indices only at the link. Measured: the flat units as they stood
  were all distinct because of program-wide ids, absolute lines and link indices; normalised (ids per unit, `:loc` out, references
  by name) **1,567 distinct of 51,464**, and one edit moves one unit; a one-constant edit re-lowers 1 unit of 1,612, the node text
  byte for byte. The same three normalisations c2j needs (§4.3-4.4), already ruled for CR6 (CR6-D4 (b), D7 (a), D8 (a), D9 (a),
  D10 (a)).
- **GDS26/GDS27** (doc/GATE-DIET-SURVEY.md): the planner keyed by the units a check loads (`units.tsv` per namespace,
  `bin/gate-unit-keys`); GDS27 (a) was provisional and waits for its measurement; CR6-D11 deferred the planner to this survey.
- **SA143** (doc/STANDALONE-NOTES.md): j2g already gives each class's analysis an id space of its own (`RT.ID_SPACE`), so that
  gensyms depend on the class alone. DHS6 (a) is the same move for c2j's units.
- The print cache (SA146) and gc's cache are per-package keys that already work; the per-unit store is their finer sibling.

### 3.8 What the prior art says, together

Every system that is both incremental and fast separates the two notions: a stable name for identity (rustc's DefPathHash,
go-whim's ids, GHC's qualified names, Bazel's labels) and content fingerprints for keys, with early cutoff, and dependents keyed
by the *interface* they read (GHC's fingerprints, Bazel's header jars, Go's content IDs one level deep). Only Unison makes the hash
the identity, and only because its language has no mutable names.

## 4. The normalisation: what is hashed

### 4.1 The unit and its stable id

The unit is the top-level form (c2j's recorded unit). Its stable id: for a definition, `(ns, kind, name)` (`kind` the head's
family: `defn` and `defn-` one family, so that a definition made private keeps its id); for a `defmethod`, `(ns, multimethod,
dispatch value)`; for `extend-type`/`extend-protocol`/`extend`, `(ns, head, protocol or type)`; for any other effect, `(ns,
head, ordinal among the namespace's unnamed forms of that head)`. Redefinitions of one name in a namespace (the core defines some
twice, a bootstrap version then the real one) are `(ns, kind, name, k)`, the k-th. The id is what the store is indexed by and
what a report names ("`arbace.walk/postwalk` re-emitted").

### 4.2 After the analysis, not before

A macro's expansion depends on its environment: the macro's definition and everything it calls at expansion time, `*ns*` and its
aliases, dynamic vars (`*compile-files*`, `*assert*`, `*warn-on-reflection*`), the reader's features, and any state the expansion
reads (an atom a `defnode` table fills, a resource it slurps, the protocols registered so far). Hashing the read form would need all
of that in the key, exactly; hashing the **analysed** unit does not, because the prepare run has already expanded it in the real
environment. The analysed tree (`arbace.c2j.node`'s maps) holds vars by `ns/name`, locals by binding index, constants by value,
classes by name, and the macroexpanded body: the user's "macroexpanded, name-resolved form". Its price: the prepare run still loads
every namespace (DHS13). The other way (key the read form and the closures of the macros it calls, skip the expansion on a hit) is
go-whim's and Unison's world of a closed program; with expansion-time state it is unsound without a trace of what the expansion
read (DHS3 (b)).

### 4.3 Gensyms and ids

Three sources of numbers enter a unit's output: the reader's auto-gensyms (`x__1234__auto__`, made when the macro's *definition*
was read: stable while the macro's source is), the gensyms an expansion makes (`gensym`, `p__N#` of destructuring: `RT/nextID` in
the source's id space at the unit's evaluation), and the classes the compiler names (`fn__N`, `evalN`, `reify__N`, the same
counter). All three must come from an **id space per unit**, seeded by the unit's stable id (SA143's mechanism, `RT.ID_SPACE`),
not per source: then a unit's numbers depend on the unit alone. The key then hashes them as they are (they are deterministic); the
census's renaming by order (§2.6) is a measurement device only. Collisions between seeded spaces (today's 2,000 slots of 1,000,000)
need a larger space or names that are not numbers: an inner fn named by its enclosing definition and a counter local to it
(`walk$postwalk$fn__2`, Clojure's own shape) needs no space at all (DHS6).

### 4.4 Metadata and positions

- **Out of the key, kept in the output:** `:line`, `:column`, `:file` of every form. The output stores lines relative to the
  unit's first line, and the namespace's file is assembled with each unit's base line added back (CR6-D4 (b)'s positions section,
  CR6-P7's base line). Measured cost of keeping absolute lines in the key: 144 units re-keyed per commit instead of 6.7 (§2.6).
- **In the key:** every other metadata the compiler reads: `:tag`, `:arglists`, `:inline`, `:const`, `:dynamic`, `:redef`,
  `:private`, `:macro`, `:once`, type hints on locals and parameters, `:c2j/…`. A docstring is in the key while it is emitted (it
  is a constant of the var's metadata: `walk`'s pool holds the namespace's docstring).
- The analysed tree has no comments or layout, so neither enters.

### 4.5 Reader conditionals

Arbace's reader resolves `#?(...)` and `#?@` at read time for its features (`#{:clj}`, repr/clojure's rules, CDR13): the analysed
unit holds only the chosen branch, so the key needs the feature set only through the code key (the reader is the runtime's). A
`.cljc` read with other features would be another build, keyed apart.

### 4.6 Java forms and Go forms

For j2g the unit is a class (its Java forms) and the environment is the class's: its superclasses and interfaces, the fields and
method signatures it resolves against, the overlays (`overlay/jdk`), the `jdk/edge.edn` answers it asked, and the whole-program
facts the analysis hands it (reached methods, devirtualised sites, which classes exist: §6.2). For Go forms (goi, repr/go) the unit
is a package, environment the imported packages' export data, as gc's. The user's "class/package environment in the hash" is exactly
this: the environment enters as the hashes of what the unit reads from it, not as the environment's whole identity.

## 5. Dependencies: what late binding, macros and the rest do

| kind of reference | does the user's c2j output depend on it? | in the key as |
|---|---|---|
| a call of a var (late-bound) | only through the link (F5/F6) | the callee's **link interface**: code class name, arities and variadic shape, primitive signatures, speculation masks |
| a var read as a value, `#'v` | no: the var object by name | the name (the stable id) |
| a macro used | yes: the expansion | the macro's **content closure**: its key and the keys of everything it reaches (expansion-time code) |
| `definline`, `:inline` metadata | yes: inlined | as a macro |
| `^:const` def | yes: the value is emitted | the value |
| a var's `:tag`, `:arglists` | yes: type inference, reflection | in the link interface |
| a `deftype`/`defrecord`/`definterface` class, a protocol's interface | yes: fields, methods, `instance?`, protocol call sites (`:isProtocol`) | the class's interface: fields, method signatures, interfaces |
| a multimethod's methods (`defmethod`) | no: dispatch at run time | nothing; each `defmethod` is its own unit |
| `extend-protocol`, `extend` | no: registration at run time | nothing; their own units |
| `alter-var-root`, `set!`, `swap!` at top level | no for the users' code; yes for what the prepare run evaluates later (a macro reading the atom) | nothing for c2j (the analysed units already saw it); DHS13 for the load |
| the runtime's classes (reflection, `.method` resolution) | yes | the runtime key, in the code key |
| c2j itself | yes | its code key (DHS9) |

Two properties follow. **Interfaces break cycles**: a caller's key holds its callee's interface, and an interface is computed from
the callee's own form, so a recursive group's keys do not depend on each other; Tarjan's components are needed only inside the
macros' content closures (expansion-time code), where the core's 351-form component sits. And **late binding is what makes the
cascade small**: a typical commit changes 2.5 forms (median); the late-bound cascade re-keys 4 units, the content cascade 118
(§2.6). The semantics is unchanged: a var stays rebindable at the REPL, the guard of F5 falls back to the root, and the key never stands for a
var's value, only for a unit's compiled code.

## 6. The key's uses

### 6.1 c2j

A store `(c2j code key, unit key) → the unit's emitted forms` (its member classes, its constants as values, its relative lines).
The namespace's files are assembled from the units in order: the holder, its pool (per unit, DHS6 (a)), the loader calling each
unit, the parts of SA220 cut after assembly. A miss re-emits the unit from its analysed tree; the prepare run is unchanged.

### 6.2 j2g

Per class: `(j2g code key, the class's Java forms' key, its facts' key) → its Go forms`. The facts are what the whole-program steps
hand one class: its reached methods, its devirtualised sites, its edge answers, the stand-ins (CORE-SURVEY's "per-unit summary").
The analysis (127 s) and reachability (41 s) stay whole; the translation (329 s) and the writing become per class. The test build's
run then hits on 7,787 of 7,794 files (expected), and the first build's run on every class of the runtime it shares with the shipped
build (not measured: the first build's tree is overwritten). With j2g's own code changing in 38 of 50 commits, the code key must be
finer than j2g's whole source, or the cache misses on most days (DHS9).

### 6.3 Go's build

Nothing to add: gc keys packages by content. What per-definition keys give it is quieter input: a package whose units did not move
prints the same bytes (lines relative, ids per unit) and gc skips it. Below the package (jrt and lang at 24 GiB each) only a split
of the packages helps (BC1 (c)).

### 6.4 The fixpoint

`bin/arbace-go --fixpoint` requires G2 = G3. With per-unit keys of c2j's output, a G2/G3 difference is reported as the units whose
emitted forms differ (a gensym that differs, as in the fixpoint difference `056b623e4` fixed, would name its unit), not as a
namespace file; the per-unit store makes G3's c2j run a run of hits when G2 = G3 already holds, which is the claim itself, checked.

### 6.5 The gate's planner

GDS27's `:gate` host keyed by the units a step loads: with unit keys inside the build, the host's identity could be the units of
the namespaces the step loaded (`NAME.loaded`) plus `-core`. CR6-D11 (a) kept the planner out of the first stage; so does this
survey (DHS12).

### 6.6 CR6, cross-crop identity and the sandbox

- CR6's `.aeb` sections are self-contained per unit with their own string tables and keys; a c2j unit's store entry can be one
  (DHS7).
- **Cross-crop identity of equal forms**: two crops' readers that produce the same core forms for a definition (a C function read
  directly and through LLVM IR, a Java class from source and from its `.class`) would give the same content key: a way to *find*
  equal definitions, never a reason to merge their ids (go-whim: equal nodes share a hash, keep their ids).
- **Fetch by hash in the sandbox REPL** (LISP-SANDBOX.md: the graph in a content-addressed store, synced by exchanging the hashes
  the other side lacks): the store of units by key is that store's first content. A sandbox REPL that fetches a compiled unit by
  its key needs the key to cover everything the unit's code depends on, which is what §5 lists.

## 7. Identity and keys

Following go-whim's measured answer (§3.1) and the prior art (§3.8):

- **Identity is the stable id** (§4.1). It survives edits of the definition's body and of every other definition; it is what
  the REPL's var already is (`ns/name`), what a report names, what the store indexes, what provenance (CRS13) points back to.
- **Keys are hashes**, computed at a stage's end over exactly what the stage read, two kinds as go-whim found: a **content key**
  (the unit's analysed form with the content closures of its macros) and an **interface key** (what a user of the unit reads: its
  link interface, its class's shape). Each stage declares which key of each dependency it reads (§5's table for c2j).
- A hash is never the identity: a body change does not re-identify the definition, a rename does (a new var, as at the REPL), and
  equal definitions in two namespaces are two units with one key, stored once.

## 8. A staged plan

Each stage small, each with its proof in the project's style. Sizes **estimates** (S: days, M: one to two weeks).

| stage | what | proof | size |
|---|---|---|---|
| **DH0** | This survey's measurements | done: §2 | — |
| **DH1** | c2j's output per unit: an id space per unit (SA143's `RT.ID_SPACE`, seeded by the stable id) or names per definition (DHS6); constants per unit (DHS6); lines relative with a base line applied at assembly (DHS5); the prepare/emission split logged | the fixpoint G2 = G3 after the epoch; the essential gate's c2j consumers (diffcheck, suite-aot-essential, java-compiled, programs) per test unchanged; **one definition edited (body only; with a line added above; with an inner fn added), c2j's output differs in that unit's part alone** | M |
| **DH2** | The unit store and keys for c2j: key = SHA-256 of (c2j code key, the analysed unit, the link interfaces it links to, the content closures of its macros, its constants' values); store in the main checkout's `.tmp/c2j-units/`; assembly of the namespace's files | (1) cold and warm runs, the tree byte for byte; (2) **a one-definition edit re-emits exactly the units an oracle computes from the key graph** (the edited unit; for an interface change its linked callers; for a macro change its users), the tree byte for byte a cold full run's at the edited commit; (3) negative controls, each failing with its own message: a macro edge left out of the key (its users stale: the output differs from the cold run), an interface edge left out, a corrupted store entry (refused by its digest), a line shift (the output's lines right, no unit re-emitted); (4) the time: emission's share of 756 s, hits and misses | M |
| **DH3** | j2g per class: the per-class facts as data, the translation keyed by (code, class, facts); the three runs of one build and javac's tool build share the store | the program tree byte for byte the whole run's (the contract of doc/go/BUILD.md); the test build's run measured; a one-class edit re-translates the classes an oracle names | M |
| **DH4** | The build's stage keys: the first build (c2j's host) keyed by the runtime and the build's scripts, not the namespaces; reused across namespace-only changes | the gate executable byte for byte a cold build's (it is G1); a namespace-only commit skips the first build (2,018 s in the fourth run) | S |
| **DH5** | Traces of the translators' definitions (DHS9 (b)): per unit, the keys of the c2j/j2g definitions its translation ran | a j2g commit of one function re-translates the classes whose trace names it, the tree byte for byte; tracing's cost measured | M |
| **DH6** | The planner: `:gate` keyed by the loaded units (GDS27 (a)/(c)) | `bin/gate-unit-keys measure` on a night; the skipped checks' passes valid by the audit | S |

DH1 changes c2j's output once (every unit's key and the executable move: an epoch, as GD3's was); the order DH1 → DH2 is forced.
DH4 is independent and the cheapest (DHS11).

## 9. Risks

- **Hidden dependencies of the emission.** A part of c2j that reads more than the unit: the namespace's other units (the holder's
  pool, `*var-fns*`: "the fn each var's last def defines", read for F6's linked calls), the whole recording (`events`), the
  runtime's classes by reflection, IdentityHashMap orders. Each must become an explicit input of the key or be shown not to change
  the output; DH2's oracle test catches the misses it exercises, not all. Mitigation: the cold-run comparison in every DH2 proof,
  and a periodic cold run (the clean run is one).
- **Expansion-time state.** A macro that reads an atom, a dynamic var or a file gives an expansion the content closure does not
  predict. Keying the *analysed* unit (DHS3 (a)) removes the risk for c2j; it remains for any later attempt to skip the prepare
  (DHS13 (b), (c)).
- **The speculation mask is the body's.** F6's mask is derived from the callee's body; it belongs in the interface, so an edit
  that changes it re-keys the callers. Computed from the analysis, it is exact; computed from the text (as this survey's census
  did) it is not.
- **Id collisions** between per-unit spaces seeded by hashes (DHS6 (a)); names per definition avoid them.
- **The epoch.** DH1 moves every key and the executable; it must land before a milestone's clean run, not during one, and the
  fixpoint and the records of every compiled level must hold again.
- **Store growth and pruning.** 289 MB of c2j output today; a store of units across commits grows by what changes (a few units a
  commit, expected), pruned by age as the print cache is (six hours unused, `bin/lib/gocache.bash`). A pruned entry is a miss,
  never an error.
- **Approximations in this survey.** The edges are syntactic (locals not tracked: an over-estimate of the content cascade), the
  history's cascades use the base's graph, the interface is read from the text (parameters and name metadata, not the masks), and
  the sample is j2g-heavy (§2.6). None of the conclusions rests on a figure within a factor of two.

## 10. Decisions for the user (DHS1-DHS14), ruled as recommended (the user, 2026-12-18)

**Ruled (the user, 2026-12-18, about 13:55 UTC):** DHS1 to DHS14 all as recommended below: every (a); DHS7 (b) until CR6's
encoder covers c2j's units; DH1 after the tag.

- **DHS1 Identity and keys.** (a) **Stable ids for identity** (`ns/name` and §4.1), **content and interface hashes as keys only**,
  computed at a stage's end; (b) Unison's identity by hash, SCCs ordered by Weisfeiler-Lehman (go-whim built it and kept it as a
  measurement); (c) keys only, no ids (the store by hash alone: reports and provenance cannot name a unit across edits).
  *Recommended: (a).* go-whim measured (b) moving 1,149 forms for one struct member and kept the ids; the late-bound cascade here is
  4 units a commit against the content cascade's 118 (medians); the REPL's vars are named, not hashed.
- **DHS2 The unit.** (a) **The top-level form**, c2j's recorded unit (15,899), ids as §4.1; (b) the var (a `defmethod`, an
  `extend` and the other effects have none); (c) the namespace (today's per-namespace grain, GDS26): 132 units a commit.
  *Recommended: (a).*
- **DHS3 What c2j's key hashes.** (a) **The analysed unit** (macroexpanded and resolved by the prepare run, as c2j reads it), plus
  the keys of §5's table; (b) the read form plus the content closures of the macros it reaches, so that a hit skips the expansion
  too: unsound without a trace of the expansion's reads; (c) the source text. *Recommended: (a).* It is exact by construction and
  needs no model of macroexpansion's environment.
- **DHS4 Dependencies.** (a) **Late-bound**: macros and inlines by content closure, linked callees by link interface, `^:const`
  values, classes and protocols by interface, nothing for multimethods' methods and extensions; (b) Unison's content cascade (every
  dependency by content): 127 units a commit on average, up to 14,257 for one form; (c) names only (unsound: a macro's change would
  leave its users' output stale). *Recommended: (a).*
- **DHS5 Positions.** (a) **Out of the key**: the output keeps lines relative to the unit's base line, and the assembly adds the
  base line back (CR6-D4 (b), CR6-P7); (b) absolute lines in the key: 144 units re-keyed a commit instead of 6.7 (6,899 forms moved
  only); (c) no lines in c2j's output: Go's `//line`, the stack traces and J2G-SPEC §4.3's layout lose them. *Recommended: (a).*
- **DHS6 c2j's namespace-wide numbering.** (a) **Per unit**: constants pooled per unit (SA145's sharing kept within a unit; the
  holder's pool the concatenation), inner classes named per definition (`walk$postwalk$fn__2`) or ids from a space per unit seeded
  by its stable id (SA143's mechanism); an epoch; (b) renumbered at assembly from symbolic references in the stored unit, the output
  bytes as today's: the ids are already fixed in the analysed tree by the prepare run, so (b) would need the compiler's id
  allocation changed anyway; (c) unchanged: per-definition keys give nothing below the namespace. *Recommended: (a)*, names per
  definition where the compiler allows, seeded spaces elsewhere.
- **DHS7 The hash and the encoding hashed.** (a) **SHA-256 over CR6's canonical unit encoding** (`.aeb`'s unit section: one
  string table per unit, maps and sets in the printer's order; CR6-D2 (b), D5, D9 (a)): one canonical form for every stage's keys;
  (b) SHA-256 over the unit's printed text with metadata (this survey's census): simple, but a second canonical form; (c) another
  hash (BLAKE3: a vendored dependency). *Recommended: (a)*, (b) until CR6's encoder covers c2j's analysed trees.
- **DHS8 Cycles.** (a) **Tarjan's components only where content closures need them** (macros' expansion-time code), members keyed
  together, ordered by stable id (no colour refinement: the identity is the id, not the hash); (b) go-whim's Weisfeiler-Lehman
  ordering, needed only if keys must not depend on names; (c) none (a macro calling a function of a recursive group would have no
  well-founded key). *Recommended: (a).* Interfaces break the call graph's cycles (§5).
- **DHS9 The translators' own code in the key.** (a) **The whole code key now** (c2j's sources and the runtime key for c2j; j2g's
  sources for j2g): every change to the translator misses everything; (b) **later, traces**: each unit's translation records the
  keys of the translator's definitions it ran, and a unit re-runs when one of those moved (Shake's verifying traces; DH5): 38 of
  50 sampled commits changed j2g's code; (c) a hand-kept version per translator, raised on a change that matters (unsafe).
  *Recommended: (a) for DH2 and DH3, (b) measured as DH5.* This is where per-definition hashes pay a self-hosted toolchain twice.
- **DHS10 The store.** (a) **The main checkout's `.tmp/c2j-units/`** (and `.tmp/j2g-classes/`), shared by worktrees and the clean
  run's clones as the print cache is, entries keyed `(stage, code key, unit key)` and verified by their digest on read, pruned by
  age; (b) per worktree: no sharing across the trains; (c) in the gate's store of passes: mixes outputs with verdicts.
  *Recommended: (a)*, CR6-P8 (b)'s rule.
- **DHS11 The order.** (a) **c2j per unit first, the user's scope (DH1, DH2), with DH4 (the first build keyed by the runtime)
  beside it as a small change of its own**, then j2g per class (DH3), then traces (DH5) and the planner (DH6); (b) DH4 alone now,
  definition hashes later: the largest single saving (2,018 of 5,125 s on a namespace-only change), none of the survey's machinery;
  (c) j2g per class first: the largest tool share (44%), but most sampled commits changed j2g itself (DHS9). *Recommended: (a).*
  c2j's proof is the smallest that exercises every part (ids, positions, interfaces, macros, the store), and DH4 is independent.
- **DHS12 The gate's planner.** (a) **Not in these stages**: keys live in the tools, the planner keys steps by declared inputs as
  now (CR6-D11 (a)); (b) the `:gate` host by the loaded units (GDS27 (a)/(c)) once DH2 makes the units' keys exist; (c) per-step
  traces of the units a check ran. *Recommended: (a) now, (b) as DH6.*
- **DHS13 The prepare run (the load).** (a) **Whole, as now**: loading the namespaces is their semantics (effects, registrations,
  macros' state), and it produces the analysed units the keys hash; (b) cached per namespace as an image (the build already writes
  one, `Compiler$Image`), keyed by the namespace's source and its requires' keys: skips the load of unchanged namespaces when no
  effect crosses them (to measure); (c) skipped per definition by pre-expansion keys (DHS3 (b)): unsound as §4.2 says.
  *Recommended: (a)*; measure the prepare's share in DH1 before considering (b).
- **DHS14 The test fixtures in package `arbace/lang`** (outside the question, §2.3). (a) **A queue task**: the fixtures' classes in
  a package of their own, so that the test build does not recompile `arbace/lang` (67 MB, 24 GiB alone); its effect measured on the
  test build's 642 s; (b) leave it. *Recommended: (a)*, after the tag.

## 11. Not measured

- The prepare run's share of c2j's 756 s (no log line splits it): DH1's first measurement.
- Whether c2j's emission of one unit reads other units beyond the pool and `*var-fns*` (DH2's oracle and cold comparison).
- j2g's per-class facts: how many classes' facts move when one namespace changes (reached methods are global).
- The first build's j2g tree against the shipped one (overwritten in the build directory) and javac's tool build's overlap.
- Exact edges after macroexpansion (this survey's are syntactic), and exact link interfaces (the masks come from the analysis).
- A crop-work month's history (the sample is the milestone's j2g-heavy ten days).
- The cost of computing keys: CR6 measured 120.7 s for 51,464 flat units evaluated (the canonical print), 0.19 s from the
  `.aeb` index; c2j's units are fewer (15,899) but larger.

## 12. Sources

- go-whim, github.com/arbace/go-whim at `80c49bf53cd6340487ac623f3d6d135b77ac1db6`: `doc/GRAPH.md` ("Content hashes, measured",
  "Recommendation: keep the sequential ids; hash at a phase's end, as a key", "The snapshots as a store; what a phase changed"),
  `doc/LISP-SANDBOX.md` (the store), read in the main checkout's `.tmp/go-whim/80c49bf5…/`.
- doc/CORE-SURVEY.md (§1.6, CRS20, CRS21, CR6, "Values immutable, places explicit", "The program as a graph: what go-whim
  measured"); doc/GATE-DIET-SURVEY.md ("The cover and unit keys", GDS26, GDS27); doc/GATE-SURVEY.md (GT5, GTS4); doc/go/BUILD.md
  ("The print cache", "The build in bounded steps", BC1); doc/STANDALONE-NOTES.md (SA143, SA145, SA146, SA220);
  doc/FUTAMURA-SURVEY.md (F5, F6).
- The Mac's queue, `queue:reports/679-cr6-encoding-unit-keys.md` (CR6 phases 1 and 2, CR6-D1 to D13, P1 to P12).
- Code at `039f5cc05`: `bin/arbace-go` (`build`, `prepare`, `gate_key`, `gate_rest_key`, `aot_reusable`), `bin/lib/program.bash`
  (`host_compile`), `bin/lib/version.bash` (`arbace_aot_key`, `arbace_runtime_key`), `bin/lib/prog-units.bash`,
  `arbace/c2j/main.ae` (`units`, `run`), `arbace/c2j/emit.ae` (`const-field`, `gsym`, `link-key`, `link-form`, `psig`,
  `spec-mask`, `var-fns`), `arbace/lang/Compiler.ae` (`sourceIdBase`), `arbace/lang/RT.ae` (`nextID`).
- The pinned Go toolchain, `/root/tamago-go/src/cmd/go/internal/work/buildid.go` (the build ID's header) and `exec.go` (line 434).
- GG5's clean runs: `.tmp/gate-clean/240e8b5ee8607c327638e4eeb049e73d1b2013f4.logs/gate/go-build.log`;
  `.tmp/gate-clean/039f5cc0565889c9b26362fb02d9bd095f507684/.tmp/gate/go-build.log` and its `target/arbace-go/` (`aot/`,
  `aot/aot.edn`, `aot/packages.edn`, `j2g.log`, `j2g/prog/`, `j2g-tests/prog/`).
- arbace-2026's history, tag `arbace-2026-final`, read in `/root/arbace-mac.git`: the 45 sampled commits from `675ccd435` to
  `ed9f51f55` (the list in `.tmp/keep/dhs-1218/hist/commits.txt`), and this repository's `fe3ceb8ab`, `f6a3d21d3`,
  `23a2e5f32`, `471358935`, `056b623e4`.
- Prior art, fetched 2026-12-18 (§3 cites each): unison-lang.org/docs/the-big-idea/; GHC User's Guide, separate_compilation.html;
  rustc-dev-guide.rust-lang.org/queries/incremental-compilation-in-detail.html; bazel.build/remote/caching and
  bazel.build/docs/bazel-and-java; github.com/NixOS/rfcs, rfcs/0062-content-addressed-paths.md; clojure.org/reference/compilation.
  Unreachable: gitlab.haskell.org/ghc/ghc/-/wikis/commentary/compiler/recompilation-avoidance (Anubis "Access Denied", also with
  `.md`); the text of "Build systems à la carte" (the PDF at microsoft.com/en-us/research/uploads/prod/2018/03/build-systems.pdf
  came as an unreadable stream, dl.acm.org/doi/10.1145/3236774 answered 403, the journal pages do not carry the terms): still
  **to verify**, with Bazel's turbine, content-digest keys and early cutoff.

## 13. DH2 as built, and what it teaches (2026-12-22, branch `dh2-1222`)

c2j's units are kept by their keys on branch `dh2-1222`, not on main yet (arbace.c2j.units; doc/go/BUILD.md, "c2j's units kept by their keys", with its numbers, limits
and the decisions DH2-D1 to D4, ruled as built, the user, 2026-12-22 09:09 UTC). Off by default until the whole tree's proof. For the next stage:

- **Holes instead of quieter names.** An entry leaves out what does not matter (ids, constants' numbers, base lines) and is
  filled from the live unit, so the tree is today's byte for byte and no numbering had to change first (DHS6 (a) wanted an epoch).
- **The key costs what it asks.** The first version cost three times the emission: it read each class, member and jrt's files
  anew. Asked once a run, and the texts made in parallel before the emission, it is a small part of it.
- **An edge is lost silently.** The keys, moved out of the emission, were read where `*link*` was not bound, and every call's
  interface left them; the cold and warm trees stayed equal, and only the interface edit of the fixture showed it. c2j has one kind of
  outside fact; j2g calls 58 functions of its model alone. DH3 cannot rest on a list kept by hand.

## 14. DH3's design: j2g per class (2026-12-22; a design, no code)

It starts from doc/go/J2G-CACHE-SURVEY.md, whose J2C4 to J2C10 the user decided on 2026-12-10 (every (a), in that order): the unit is a
class's `apart` result (J2C5), the key holds the facts its translation read, recorded per class (J2C6), a rotating sixteenth
of the hits is translated afresh (J2C7), the store is the main checkout's (J2C8). This section says how the facts become data, what
DH2 changes in that plan, and in what steps to build it. Read at `1f0d9db09`.

### 14.1 What a translation reads

`translate-classes` runs each class alone already: `apart` records its literals, conversions, adapters, cuts and races, and
`merge-apart!` replays them in class order. A translation (`d/class-forms`, `d/reflected-forms`) reads:

1. **its class**: its declaration, its analysed bodies and state (`a/decl` of itself, 40 places with the next);
2. **other classes, always by one field**: `:outer`, `:super`, `:members`, whether its analysis failed; never another's bodies but
   through `m/trivial-init?` and `m/benign-init?`;
3. **the model**: 58 functions of arbace.j2g.model in 396 places (`code`, `decls`, `vh`, `access`), of three sorts: pure on
   their arguments (`iface-desc?`, `prim-go`, `static?`: no fact); a fact of a class or a member (`leaf?`, `translated?`, `interface?`,
   `go-name`, `impl-of`, `vmethods`, `find-method`, `trivial-init?`); a fact of the run (`*w*` read directly in 18 places: jrt's
   scan, `:vh`, `:alloc?`);
4. **the environment**: 9 functions of arbace.classes.env (`info`, `assignable?`, `superclass-chain`), `find-sam`, `ctor-real-desc`;
5. **the reached set** (`*reached*`), of its own members in the code read; **names** (17 functions, pure but for the split's packages);
   **the edge**, whose questions are recorded today (`edge-asked.edn`).

### 14.2 The facts as data: questions and answers

- **One door.** `(ask KIND ARGS)` answers from the world, and during a class's translation appends `[KIND ARGS DIGEST-OF-ANSWER]`
  to the class's list, each question once. The kinds are a table, `{kind fn}`: the functions of 2 to 5 that are facts. The
  accessors keep their names and signatures and go through it; the pure ones do not.
- **No window beside it.** While a class is translated, `m/*w*`, `env/*compile-set*` and `d/*reached*` are bound to a value that
  answers nothing: a read of the world that does not go through `ask` fails by name, at once, in every run, hit or not. This is what
  DH2 lacked. The accessors' own caches (`vmethods-cache`, `trivial-cache`, the subclass index) stay behind the door.
- **As fine as the code asks.** The answer recorded is `leaf?`'s boolean, not the subclass index; `:super` of a class, not its
  declaration. A class added elsewhere then moves only those whose answer it changes. A question of a class that is gone answers
  "none"; it does not throw.
- **The lookup** is a verifying trace (Shake's; ccache's manifest): under the class's local key, the entries' lists; each question is
  asked in the new world and its digest compared; the first difference is a miss. The questions' order does not matter: if all
  answers are equal, the translation would have asked the same ones.

### 14.3 The local key, and what is left out of it

The SHA-256 of the code key (the sources of j2g's closure with arbace.classes and arbace.core, the runtime, the flags `--program`, `--split`)
and the class's text: its declaration and analysed bodies in one walk, by a `keyed-fields` of the analyser's node kinds, controlled as
c2j's is (the translation given no other field). Left out as holes, filled from the live class:

| hole | today | why |
|---|---|---|
| I | the analysis' temporaries (`arr_100417`), numbered after every earlier class's in the first round; c2j's ids in class names (`fn__1869000009`) | 1,901 of the 2,084 files that differed between two windows differed by such numbers alone |
| L | the class's literals, `Lit?i_k` | the merge names them |
| C | a namespace's constants, `const-21` of its holder | numbered by first use over the namespace: a constant added above renames every later one; its type is a question |
| B | the base line: the class's first line | c2j's tree is assembled on absolute lines (DHS5) |

The class's own name holds an id, so the name is in the text with its hole, not beside it. With the holes the cache needs neither
J2C4's quieter names nor an epoch of c2j's (DHS6 (a)). J2C4 stays worth its day for what follows j2g: the printer and gc see
the numbers, and a package whose bytes move is printed and compiled again.

### 14.4 The entry, the store, the merge

- The entry: the questions with their answers' digests, then `apart`'s result as text (forms with their metadata, literals in
  their order, `ups`, `lambdas`, `cuts`, `races`, `frames`, what it printed). A class whose translation failed is never kept, by name.
- The store is DH2's: the file layout, the digest, the rename, the bound. What arbace.c2j.units holds of it (`with-holes`, `fill`,
  `read-entry`, `write-entry`, `parallel`) moves to a namespace both use; the directory is `.tmp/j2g-classes/` (DHS10), with a row of its own.
- Under one local key a few lists (the shipped and the test world may answer differently): at most four, the last used kept.
- The merge, the generated files (`j2g_classes.go`, `j2g_dyn.go`, the adapters, the pools) and the checks run whole on kept and new
  results alike, so what the cache can get wrong is one class's result. The registrations (`out/class-registration`, run by `apart`
  too) are a second kind of entry of the same class, after the first is proved.
- Streaming (`J2G_WINDOW`) stays: a window's hits are read as its misses are translated.

### 14.5 What it saves

The load, the analysis and the reach stay whole: 127 s and 41 s of the fourth run's 570 s; the classes' translation, 329 s, is what
a hit skips, less the entry's reading. **Expected**, not measured: the test build's run hits on nearly every class (7,787 of
7,794 files equal), the shipped run after a one-namespace edit on all but that edit's classes. The most two runs can save is then twice 329 s, less the
reading; a commit that changes j2g saves only the second run's, since the code key moved for both alike (38 of 50 sampled
commits: DH5). Unknown, to be measured before the store is built:

- the questions a class asks and what asking them again costs (48,177 classes; an order of magnitude decides: at 200 questions a
  class, ten million a run);
- the entries' size and the cost of reading the forms back (733 MB of printed forms on the host's 16 jobs): if reading is not well under
  translating, the entry should hold the file's text for the writer (J2C5 (b)) and the forms only for the checks that read them.

### 14.6 The steps, each with its proof

| step | what | proof | size |
|---|---|---|---|
| DH3a | the door: `ask`, its table, the world closed during a translation; `J2G_ASKED=FILE` counts the questions a class | the program tree byte for byte; a mutant that reads the world beside the door fails by name; the counts of 14.5 | S |
| DH3b | the local key and the holes, the entry, the store, for the classes | a slice (`--slice`): cold and warm trees equal; the oracle and the mutants below | M |
| DH3c | the whole program, by night: cold, warm, the test build's run after the shipped one; then the default on | the trees byte for byte; the times against 14.5 | S |
| DH3d | the registrations; the files' texts | as DH3b | S |

**The oracle** (DH3b): a fixture of a dozen small classes, and one edit for each kind of the table, that changes that kind's answer
for a known class and nothing else: a subclass added (`leaf?`), a method overridden below (`vmethods`, `impl-of`), a static initializer made
non-trivial, a member's descriptor, an outer class, a root added (`reached`), a class turned hand-written. The classes translated again
are those a reading of the fixture names. **The mutants** come from the table: for each kind, a run whose lookup skips that kind's answers must leave a
stale class in the fixture. A kind no edit reaches is reported, so the table cannot grow past its proof. Beside them the
controls of J2C7 (the class's own forms, j2g's sources, a byte of an entry), and its rotating sixteenth in each build.

### 14.7 Decisions (not ruled)

- **DH3-D1 How the facts are known.** (a) Recorded at one door, the world closed beside it; (b) recorded at the accessors (J2C6 (a) as
  written), a missed one found by the sampled comparison; (c) computed ahead from the class's text, as c2j's link interfaces are.
  *Recommended: (a)*: it is J2C6 (a) with the missed accessor made an error; (c) would repeat the model's rules in a second place.
- **DH3-D2 Holes or quiet names first.** (a) Holes now, J2C4 on its own schedule; (b) J2C4 first, as its survey orders. *Recommended:
  (a)*: no epoch before the cache is proved, and a hole costs nothing when the name is quiet. It departs from the decided order
  (J2C4, then the cache), so it is the user's to rule.
- **DH3-D3 The entry holds** (a) the forms; (b) the file's text; (c) both. *Recommended: (a)*, unless DH3a's and DH3b's measurements say
  reading them costs near what translating does.
- **DH3-D4 j2g's code in the key.** (a) The whole closure, as DHS9 (a) rules for DH2 and DH3; (b) with DH5's traces: the door of 14.2 can record the
  translator's definitions as it records the world's facts. *Recommended: (a)*, (b) as DH5.
- **DH3-D5 When.** (a) DH3a first and alone, for its counts; the store only if they show a run saved of a minute or more;
  (b) all of it as one slice. *Recommended: (a).*

### 14.8 DH3a as built: the door and the count (2026-12-22, branch `dh3a-1222`)

`arbace.j2g.door`. `behind-door` (arbace.j2g.main) binds, for each class's translation, `m/*w*`, `env/*compile-set*`, `env/*declared*`,
`d/*reached*` and `m/*metadata-fields*` to gates. Closed, a gate answers the class's own declaration and nothing else; any other read stops the
class with "read beside the door: TABLE KEY, asked by no question, translating CLASS". `door/defask` is `defn` for a function that is a
question: it opens the gates for its answer. A question asked inside another is part of that one's answer, so the class's list holds the
outermost alone. The gates are there in every run, not only when counting. The registrations are outside the door (DH3d).

**The questions.** Slice counts are 14.9's.

| what | questions: file:line (distinct / asked in the slice; none: not asked there) |
|---|---|
| the world: in it, how, under what name | `translated?` model.ae:106 (5,424 / 54,678), `hand-written?` model.ae:181 (6,020 / 129,434), `in-world?` model.ae:186 (13,746 / 402,299), `reflected?` model.ae:212 (1,388 / 1,388), `interface?` model.ae:218 (14,678 / 112,272), `erased-desc?` model.ae:240 (1,451 / 10,305), `declared-from` model.ae:255 (489 / 2,586), `declared-interface?` model.ae:1624 (1 / 1), `go-name` model.ae:292 (13,473 / 96,126), `start-class?` model.ae:1289 (267 / 2,362), `analysis-failure` model.ae:1619 (3 / 4) |
| a class's place | `class-facts` model.ae:1593 (2,519 / 18,790), `superclass-of` model.ae:1599, `outer-instance-of` model.ae:1601 (1,522 / 2,500), `this0-name` model.ae:1631 (197 / 2,125), `captures` model.ae:1611 (2,195 / 3,347), `superclass-chain` model.ae:777 (971 / 17,158), `all-supertypes` model.ae:674 (2,101 / 2,835), `subclass?` model.ae:1630 (266 / 3,348), `assignable?` model.ae:1629 (3,038 / 5,361), `leaf?` model.ae:562 (6,386 / 71,041), `capture-field-names` decls.ae:85 (19 / 77) |
| a member | `fields-of` model.ae:651 (288 / 2,115), `methods-of` model.ae:650, `find-method` model.ae:653 (32 / 42), `find-sam` model.ae:1638 (114 / 256), `hw-method?` model.ae:683 (639 / 4,545), `j2g-static?` model.ae:149 (121 / 411), `ctor-real-desc` model.ae:1633 (3,717 / 8,893), `go-mname` model.ae:1059 (12,727 / 25,268), `vbase` model.ae:1077 (6,373 / 12,565), `derived-accessor?` model.ae:1647, `enum-ordinal` model.ae:1653 (24 / 35), `declared-below-object?` model.ae:1640, `throwable-print-helper` model.ae:1562 (7,621 / 21,968), `accessor-of` access.ae:16, `find-field` access.ae:29, `accessed-method` access.ae:38, `finalizable?` decls.ae:385 (1,000 / 1,396) |
| dispatch | `impl-of` model.ae:782 (22,459 / 24,469), `vmethods` model.ae:741 (1,005 / 1,005) |
| initialization, allocation, kind | `trivial-init?` model.ae:1254 (1,754 / 9,335), `benign-init?` model.ae:1359 (145 / 1,655), `init-superinterfaces` model.ae:1235 (358 / 358), `alloc-new?` model.ae:1158 (1,197 / 1,197), `serial-super` model.ae:1136 (1,197 / 1,197), `code-class?` model.ae:1205 (1,938 / 7,073) |
| jrt's Go | `jrt-func?` model.ae:1663 (1,010 / 3,943), `jrt-var?` model.ae:1664 (74 / 268), `jrt-const?` model.ae:1665 (7 / 19), `jrt-type?` model.ae:1666 (11 / 11), `struct-method?` model.ae:1668 (59 / 61), `hw-markers` model.ae:1673 (57 / 57) |
| VarHandles | `vh-handle` model.ae:1680 (31 / 892), `vh-field-named?` model.ae:1685 (4,775 / 20,471), `runtime-var-handles?` reach.ae:728 (13 / 411) |
| the reach | `reached-method?` decls.ae:188 (14,718 / 14,718) |
| a run-time VarHandle's call | `vh-runtime-access` code.ae:599 (`door/ask`: the one question whose function needs a node) |
| asked by no class's forms outermost in the slice: parts of other answers, or the registrations' (DH3d) | `translatable?` model.ae:189, `reflectable-interface?` model.ae:194, `abstract?` model.ae:325, `final?` model.ae:326, `subclasses` model.ae:328, `supertypes` model.ae:666, `world-supertypes` model.ae:669, `j2g-method?` model.ae:708, `serialization?` model.ae:825, `serializable?` model.ae:832, `reflection-root-field?` model.ae:891, `find-vmethod` model.ae:1067, `serial-uid` model.ae:1179, `foreign-super-accessible?` model.ae:1197, `gen-class?` model.ae:1215, `class-loader-resource-ready?` model.ae:1415 |

**What 14.1 and 14.2 missed**, found by closing the world:

1. **Other classes are read by more than one field**: the captured locals of an outer or super class (analysis state, not declaration), its declared
   fields (a captured local's field name avoids them, a nearer class's field hides one), the accessors javac would add, a record's derived accessors, an enum's constants,
   whether `finalize` has a body.
2. **Some answers hold numbers of the run.** `captures` gives bindings with the analyzer's ids. The translation needs them to match its own nodes; an
   entry must not hold them. The recorded answer says instead which binding each is (D8, corrected), and 14.3's holes need the same ids in the
   class's own text.
3. **Memos that outlive a class hide questions.** `names/go-class-name` and `method-base` are memoized for the run over five tables (compiled, program and
   qualified packages): the second class to ask would record nothing. The tables are therefore facts of the run (D6).
4. **An argument that is a declaration is not a question.** `member-in-world?` and `hw-method-exists?` took a method's map; the questions now take
   its name, descriptor and flags. One is left, `vh-runtime-access`, whose function converts the call's own operands: DH3b asks it again with
   placeholders of their types. The slice never asks it.
5. **An answer that is a declaration says too much.** A method's map held its body. Answers keep name, descriptor, flags, owner and declarer, and the translation is
   given that and no more (D7).
6. **Order is part of an answer.** `=` on maps ignores it, and `vmethods`' order is the order of the Go methods: recorded as a list.
7. **A hit asks the edge nothing.** The questions `env/info` puts to jdk/edge.edn are recorded for bin/j2g-edge while the classes are translated.
   An entry must hold them too, or edge-asked.edn shrinks with the hits. Not built.
8. **`pr` does not print every form so that it reads back**: a `:tag` alone is written `^TAG`, unreadable when the tag is a list (Go's `(* T)`). An entry needs its own
   printer (`main/entry-text`).

Read by the translation and not gated: the five name tables, `out/*absent-members*`, the environment. The first belong in the local key; of the others I found
no read under `class-forms` by search, which is not a proof as a gate is.

### 14.9 The count, and D5's question

`J2G_ASKED=FILE bin/j2g ...` writes one map a class: questions asked, distinct, by kind, the time to answer them and to answer them again, those whose
second answer differs, the entry's size, the time to read it back. **The slice**: java.util and what it reaches (nine roots), 1,388 classes, 8,514 methods, stage 0,
4 jobs, the host shared, one run each. The tree is byte for byte the base's but for report.edn's times (718 Go files). No second answer differed, every
entry read back the same, no lazy part of a class's forms was left uncomputed at the door's closing.

| | a class | the slice |
|---|---:|---:|
| questions asked | 794 | 1,102,671 |
| distinct (median 79, nine in ten under 225, most 1,318) | 115 | 159,618 |
| the questions with their answers, printed | 15.8 kB | 21.9 MB |
| the forms, printed with their metadata | 8.2 kB | 11.3 MB |

Times are seconds of one thread. The changed j2g runs evaluated on stage 0, so the first two rows are the **base's compiled code**, on the
same classes and on the questions the count listed:

| | seconds | of the translation |
|---|---:|---:|
| translating the 1,388 classes | 43.1 | 100% |
| asking the 159,618 again (more than half of it `impl-of`) | 3.9 to 4.3 | 10% |
| reading the forms back | 7.4 | 17% |
| reading the questions back | 7.6 | 18% |
| the local key (**not measured**: DH2's keys were 10% of c2j's emission) | about 4.3 | 10% |
| **a hit** | **about 23.5** | **about 55%** |
| printing a class's file (a miss also prints its entry; that not measured, taken as the same) | 9.9 | 23% |

**Extrapolated** to the program's 329 s of translation on 16 jobs. By the ratio alone a run that hits everywhere saves 45% of it, 150 s. The parts scaled apart by
class count, by file text (733 MB against 8.8 MB) and by thread time give 5.5, 13 and 20 million distinct questions, and a hit cost of 95 to 180 s: **150 to 230 s saved**. The spread is the
three scalings', not a bound: java.util is not Arbace's compiled namespaces, whose classes are most of the program's, and whether reading scales over 16 jobs under the collector as
translating does is not known.

**The verdict by D5's rule: yes, a run that finds its entries gets more than a minute shorter, by about two and a half minutes; the store is worth building.** Not every run does:

- the first run after a change of j2g's code (38 of 50 sampled commits) finds nothing and prints its entries: about 75 s **longer**. The build's second run then saves its 150;
- between the two, a run needs about 60% of its translation time in hits to end a minute shorter. The shipped run's hit rate after an edit is not measured.

**What would change it**: the whole program's count above some 25 million distinct questions; a local key costing as much as reading the forms; a
translation already under about 130 s (then 45% is no minute). **What would better it**: `impl-of` and `vmethods` are 41% of the questions' text and half the asking. One question of a
class's whole dispatch, its answer a digest, replaces 22,459 by about a thousand.

### 14.10 Decisions of DH3a (not ruled; built as recommended)

- **DH3-D6 The names' tables.** (a) Facts of the run, their digest in every local key; (b) `pkg-of` and the names made of it questions. *Built: (a)*: (b) must give up
  the run's memos or record through them. Its cost: a namespace added or removed misses every class.
- **DH3-D7 What an answer shows of another class's member.** (a) Its name, descriptor, flags, owner and declarer, the rest absent to the translation too; (b) the whole
  map, its digest leaving the body out. *Built: (a)*: with (b) a translation could read what no digest covers. A field missing from (a)'s list reads as nil: the slice's bytes are the evidence that none is.
- **DH3-D8 Captured locals' ids.** (a) Left out of the recorded answer, which keeps their order, names and types; (b) numbered per class by the analyzer; (c) each
  written as the binding it is: its place in the class's own text, else its order of first appearance over the entry's answers. DH3a built (a), **which was
  wrong** (its review): two captured locals of one name and type, captured in the other order, leave the answers equal and the forms different. *Built since
  DH3b: (c)*. One mark for every id the text does not hold is wrong too, for a class that names neither local and hands one on; both programs are in
  test/j2g/unit/store (`Twice`, `Shadow`), each with its mutant.
- **DH3-D9 Answers or digests in the entry.** 14.2 says digests. (a) A short answer as it is, a long one its digest; (b) digests alone. *Recommended: (a)*: most
  answers are a boolean, shorter than a digest; the count prints them whole. Not built.
- **DH3-D10 When the world is closed.** (a) In every run; (b) only when counting or keeping. *Built: (a)*: a read beside the door then fails in the
  change that adds it. Its cost on compiled code is not measured.

### 14.11 DH3b as built: the store of translated classes (2026-12-22, branch `dh3b-1222`, off by default)

`arbace.j2g.store`; used by `translate-classes` when `ARBACE_J2G_CLASSES` names a place (its use, bounds and variables: doc/go/J2G-SPEC.md §4.1, "The classes kept").

**The key** is a digest of the format, the host's runtime, the sources of `arbace.j2g.main`'s closure and arbace.core's files, the run's facts (D6: the five name
tables; and `out/*absent-members*`, `J2G_DEFAULT_SUID`), and the class's own text: its declaration and analyzed code in one walk of every field but those
of `left-out`. In the text:

- an analyzer's id is its order of first appearance; so is a number in a name (`arr_100417`), and a string that is data keeps its digits beside it, so that a wrong guess costs a hit, not a wrong one;
- a line is less the first one met, absolute in a class that holds Java lines, which the translation compares with them;
- a member called is what a translation reads of it (D7), since its line and form are another class's text.

**The entry** holds the questions with their answers (short ones whole, from 72 characters their digest: D9), and the result as atoms and tokens, read back without the reader. A hit asks
the questions in their order and stops at the first that differs. The answers of the present world are kept for the run, one question being many classes'
(159,618 a class at a time, 86,898 different ones in the slice). Asking them again also records the edge's questions, 14.8's item 7.

**Two wrong hits the review of DH3a foresaw**, both now programs of the fixture, each stale under the old rule (its mutant): D8, corrected in 14.10.

**The proof** (its round after the review: 14.13). `test/j2g/store.ae` (in `bin/j2g-unit`), on fourteen small sources: after each of its edits the texts are those of a run without the store, and
exactly the classes named are translated again. Mutants, each caught: with the answers that moved taken as right, every edit leaves a class stale (five kinds of question are caught each alone, twelve only
with others that move in the same edit: `alone` and `moved-with-others` name them); a question not recorded; captured locals without their ids; one mark for every absent id. Controls: an entry of other sources or facts, cut, changed, empty; a whole entry that is wrong, which the check refuses; two writers at once; no translation reads
what `left-out` leaves out (each class translated with those fields taken away), and with a field that is read (`:type`) taken away the texts differ.
**Not covered by an edit of their own**: 20 kinds the fixture asks and no edit moves, listed there by name (`unmoved`), and the kinds it never asks. For them stands only the one rule all kinds share, and the sixteenth checked in every run.

**The slice** (14.9's 1,388 classes, 4 jobs, the host shared, one run each; every tree byte for byte the one without the store, 2,824 files with edge-asked.edn, but for report.edn's times):

| | kept | translated again | classes' phase, without and with the store |
|---|---:|---:|---:|
| cold | 0 | 1,386 | 20.9 s, 72.7 s |
| warm | 1,386 (99.9%) | 0 | 20.9 s, 26.4 s |
| a body changed, a line more (`ArrayList.indexOfRange`) | 1,385 (99.8%) | 1, itself | 14.3 s, 27.9 s |
| a default method on `Collection` | 1,281 (92.3%) | 105: it and what implements it | 14.7 s, 30.0 s |
| a class added, a root (`java/util/DayList`; 1,389 classes) | 1,385 (99.7%) | 2: it and `Objects`, of which it reaches another method | 19.1 s, 23.2 s |

These trees are the restored ones: the check was off, since a checked class gives its new translation. A further warm run checked every kept class
(`ARBACE_J2G_CLASSES_CHECK=16`): 1,386 of 1,386 restores equal to the new translation, value for value, and none refused wrongly.

Two classes are never kept (`java/util/BitSet`, `java/util/RegularEnumSet`: a BigInt among their forms' atoms, a kind the store refuses by name). The 1,386 entries are 19 MB on disk.

**D5's minute is not established.** These runs evaluate j2g and the store from source. Evaluated, a warm run spends 67.8 s of threads on keys and 35.2 s on lookups, more than the 75.0 s the translation takes, and a cold
one 85.0 s on keys and 107.1 s on entries. Compiled, the same translation takes 43.1 s (14.9), so by D5's rule on the program's 329 s a hit may cost at most 82% of a translation, 35 s of the slice's: the store must run about
2.9 times faster compiled than evaluated. One pure text loop timed both ways (`print-text/go-string` over 1.9 million characters) ran 4.7 times faster, with a control that moved by 0.6 on noise alone: an
indication, not a measurement of the store. The gate's build with the store on decides it; until then the store stays off.

### 14.12 Decisions of DH3b (not ruled; built as recommended)

- **DH3-D11 The files' code.** (a) The store's own, beside arbace.c2j.units' of the same layout; (b) one namespace for both. *Built: (a)* while both move; the shell's bound is shared already (`c2j_units_trim`).
- **DH3-D12 Entries a key.** (a) At most four, each with its own answers; (b) one, the last. *Built: (a)*: the shipped and the tests' world answer differently for one text, and with (b) each would push out the other's.
- **DH3-D13 The check in ordinary runs.** (a) One kept class of sixteen translated again, another sixteenth each day; (b) none; (c) all, on demand alone. *Built: (a)*, with (b) and (c) by
  `ARBACE_J2G_CLASSES_CHECK`. It compares what the restore makes, value for value with its metadata, and the entry. Its cost: a sixteenth of the translation.
- **DH3-D14 The place and the bound.** (a) The main checkout's `.tmp/j2g-classes`, 3 GiB by last use; (b) one a worktree. *Built: (a)*, as c2j's units. The bound is a guess from the slice's 19 MB; the whole program's entries are not measured.
- **DH3-D15 The run's facts.** (a) In the key; (b) each a question. *Built: (a)*, D6's price: a namespace added or removed misses every class.

### 14.13 The review's round (2026-12-22; the review of `c6a7e2626`)

- **H1, a wrong hit.** The sources were read for the key when the store opened, after the load: an edit in between filed what the old code made under the new code's key. *Cure:* **the key names
  the code that runs.** `bin/j2g` takes a stamp before the program starts (`bin/lib/code-stamp.bash`: each source's ctime and inode); `arbace.build.running` reads the sources when the store opens and
  gives them only if none has moved since the stamp, and is asked again before the writes. No stamp, or a source that moved: no store, or nothing more written, said in one line. The ctime and not a
  digest, because a digest does not show an edit that was loaded and then put back. **What it does not see**: a file whose ctime is set by hand (root, moving the clock).
  c2j's store had the same fault and takes the same two files (branch `dh-line-1222`; doc/go/BUILD.md).
- **M1, a wrong hit.** A quotation mark was not escaped in the key's text, so one string could write what lies between two. It is escaped now, in the questions' text too; symbols, keywords and vars, whose names
  code may make of any characters, are written between marks, namespace and name apart.
- **M2.** An entry the check found wrong stayed, taken by the next runs. It is removed and named, and the run stops as before. The others of that store may be wrong too: the message says to remove it.
- **Low.** A store that cannot be written is a miss, counted. The real key has tests: its sources, and the seven facts of the run, each moving it. The seven kinds of question the reviewer's edits moved are moved by the fixture's
  now. The core the executable embeds is among the sources where it differs from the checkout's.
- **The fixture itself was weaker than 14.11 said.** Its world had no scan of jrt, so a method with a String in its descriptor was dropped, and its edit changed nothing; one edit ("a static initializer that does something") did not analyze at all. The world has the
  scan now, and its initializers count as reached. The store gave the right texts in the repaired world without a change of its own.
