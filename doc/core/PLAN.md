# The core: the plan (CR0-CR12)

Status: plan, 2026-12-15, at the user's request ("read through the core survey thoroughly and let's make an executable plan out of
it"). Its material is doc/CORE-SURVEY.md (2026-12-08, with the sections added on 2026-12-12, 12-13 and 12-14), read whole for this
plan; the stages are its §5's, the questions its §4's.

Decided so far:

- **CRS1 (c) and CRS2 (b)** (the user, 2026-12-08): a multi-level core whose kernel borrows MLIR's shape of operations and regions,
  written as Clojure data, without being identical to MLIR.
- **CRS22 (a)** (the user, 2026-12-15): the semantic inventory now, as data, beside GG5's clean run: CR0 below.

Every other question stays open. Each stage below names the decisions it needs before it starts, with the survey's
recommendation; they are brought to the user in four batches (§4), each when its first stage is near. CRS24 (the two new crops built
for the core or as today's) was overtaken: MLIR and JavaScript were built as today's crops, with their own evaluators, so it is not
asked again. What it leaves is a fact for CR1: mliri already evaluates MLIR's standard dialects.

## 1. The rules every stage keeps

1. **No crop's record changes while it moves.** A move is a refactoring, judged by the records the crop already has (the survey's
   §5 invariant).
2. **Every intermediate form prints back**: the core's text and the crop's forms, so a reviewer can read any stage's output.
3. **One proof per stage, at its merged head**, on records that exist, with a negative control for every new check. No redundant
   runs (the user, 2026-12-14).
4. **Each stage records its bounds.** The user's challenge (2026-12-13) is every crop expressible within bounded time and space.
   So each stage puts in its journal entry the new path's time and peak memory against the crop's present machine on the same
   corpus. The baselines are GG5's clean record (`test/gate/clean-arbace-reaps-18-crops-v1.edn`: each step's seconds and peak). A
   stage over its bound says so; the number is not left out.
5. **Measure before designing** where the survey says "not measured" (§8): §3's measurements come before the stages that depend on
   them.
6. **Core work stays on branches (`mac`) until the tag `arbace-reaps-18-crops-v1`.** Nothing of it lands on main before then, so
   GG5's fix rounds stay on a main that holds only the milestone.
7. **Light work runs any time** (reading, data, a check of seconds under the light cap). Builds and corpus runs go in the night shift
   or on a free host, never beside the clean run's builds. GG5's fixes come before core work whenever both need the session.

## 2. Now: CR0, the semantic inventory

**What.** Each crop's form heads, its lowered representation's operations and the primitives its machine provides, classified by
the survey's ten axes (§2.1-§2.10) and an eleventh, value or place (the 2026-12-13 section), and mapped to candidate core
operations, as data the Clojure reader reads, checked complete against the crop's own sources. The primitives belong to the
inventory because a crop's semantics often sit there and not in its forms: Scheme's core forms are nine kinds, and call/cc,
dynamic-wind and the condition system are primitives of si (`go/arbace/scm/prim_control.ae`).

**Why first.**

- It needs no build and no lock.
- It is the evidence for every open question: CRS3-CRS12 each ask how the crops do one thing, and the inventory answers with data
  instead of the survey's tables.
- It replaces §1.1's estimated head counts (±15%) with measured ones (§8's first item).
- It is where the "deep understanding of programming paradigms" (§0, 3) becomes a reviewable artifact.

### 2.1 The files

| file | holds |
|---|---|
| `test/core/axes.edn` | the ten axes and the values each takes, from §2's tables (evaluation strategy, control, memory, typing, dispatch, modules and linking, numerics, strings, concurrency, undefined behaviour) |
| `test/core/candidates.edn` | the candidate core operations, by dialect: a name, one line, the axis, and the MLIR operation it corresponds to where one exists. Candidates only: what the kernel holds is CR1's, after D1 |
| `test/core/inventory/CROP.edn` | one per crop: its levels (the crop forms; each lowered representation of §1.3), each with its universe and its entries |
| `test/core/inventory.ae` | the check, and its negative controls |
| `doc/core/INVENTORY.md` | the report, generated from the files (CR0.5) |

**An entry** classifies one head, or a family of heads by a pattern where a table has hundreds (the assembly crops' mnemonics, MLIR's
operations, Wasm's instructions). It has one of four dispositions:

- `:core [OPS]`: the head lowers to these candidate operations;
- `:front`: the crop's front resolves it before the core (macro expansion, name and overload resolution, inference); where a
  printer needs it back, it is kept as a source-type attribute (CRS8 (b));
- `:syntax`: the printer's alone (layout, grouping, a literal's spelling), kept by the crop forms (CRS13 (b));
- `:library`: a call into a runtime library, not an operation (Go's `println`, Python's built-in functions).

It also holds the head's values on the axes it touches, and a note where the choice is not obvious.

**The universe.** Each level names where its heads come from, so completeness is checked against the crop's own source, not against
what the inventory happens to list. The pilot found that a consumer's dispatch is the most exact source: the heads a printer, a
loader or an evaluator can take (C's forms from `print.ae`'s `case` forms, its node program from ci's loader's switches). Next come
the tables, then the SPEC tables, whose prose cells add noise (C's §5.1 named `bool`, `n` and `<stddef.h>`). The check reads eleven
shapes (its docstring): `:def`, `:edn` (a data file, as MLIR's `mlir/ods.edn`), `:calls`, `:fields`, `:case`, `:switch`, `:consts`
(a Go forms' `const` block, as wai's internal opcodes), `:spec-table`, `:spec-spans`, `:lines` and `:list`; a generated table
kept as one string is taken by each line's first word (`:take :first-words`, LLVM's 16,423 intrinsics). The order of preference,
as planned:

1. a table in the tree, read with the Clojure reader: a `def`'s value (`arbace/repr/wasm/ops.ae`'s `rows`, `arbace/repr/jvm/ops.ae`'s
   `table`), or the first argument of every registration call in a file (si's `Def` and `DefCtl` in `go/arbace/scm/prim*.ae`);
   others to place in the pilot: `mlir/ods.edn`, `go/arbace/py/ops.ae`, `go/arbace/wai/optab.ae`, `go/arbace/goi/ops.ae`, Clojure
   compiler's `specials`;
2. else the code spans of a named SPEC section (doc/go/SPEC.md §13.5, for one);
3. else a list generated from the code that consumes the level and kept current by a check, as `bin/generated-check` keeps
   `CompilerNodes.ae`: for a lowered representation built by code rather than declared in a table (C's node program has ten
   top-level commands, but its `code` holds expression kinds of its own: `fneg`, `fnref`, `ecall`, `seq`, ...);
4. else an explicit list in the file, with the reason no source exists. This is the weakest kind, and the report counts it.

### 2.2 The check

`test/core/inventory.ae`, run on stage 0:

- every head of every universe has exactly one entry, by name or by a pattern that matches it;
- every operation named in `:core` is in `candidates.edn`, and every axis value is in `axes.edn`;
- an entry that matches no head fails (a stale entry);
- its negative controls, in the check's own test: a head removed from an inventory fails and is named; an unknown candidate fails;
  a duplicate fails; and the report's own (D4, 2026-12-17): on an exclusive axis an entry's stated value replaces its candidates'
  defaults, an entry that states none keeps them, and a combining axis joins both.

The gate step `core-inventory` is on the full tier: light, its inputs `test/core/` and every universe's file. It joins main with the
rest of the branch after the tag.

### 2.3 The steps

| step | what | who | size |
|---|---|---|---|
| CR0.1 | `axes.edn` (eleven axes, 83 values) and `candidates.edn` (133 candidates in 17 dialects; done 2026-12-15). The sources: §2's "the core needs" paragraphs, the sections on the memory worlds and on values and places, and MLIR's standard dialects (`func`, `cf`, `scf`, `arith`, `memref`, `llvm`) for the flat side | the main session | half a day |
| CR0.2 | the format, the check, its negative controls, the gate step. Done 2026-12-15: `test/core/inventory.ae`, `bin/core-inventory`, the full tier's step `core-inventory` (`make core-inventory`); eight controls an inventory | the main session | half a day |
| CR0.3 | the pilot, on three crops that span the space. Done 2026-12-15, the measured counts below. The vocabulary gained seven candidates: 140 | the main session | one day |
| CR0.4 | the other fifteen crops, each crop's forms and lowered representations together, in worktrees, three or four agents at a time (below). Done 2026-12-15 in one day, ten agents, up to six at once: 115 levels, 40,365 heads, 32 candidates proposed | agents; the Mac if it is free | two to four days elapsed |
| CR0.5 | the report: for each candidate, the crops that need it; for each axis, each crop's position; the measured head counts; the gaps both ways (heads no candidate covers, candidates no crop needs). Written 2026-12-15: doc/core/INVENTORY.md, its tables generated (`bin/core-inventory report`); the exit waits for the user's reading | the main session | half a day |

**The pilot (2026-12-15).** Measured, against §1.1's estimates:

| crop | level | universe | heads | core | front | syntax | library |
|---|---|---|---|---|---|---|---|
| Scheme | core forms | SPEC §5's table | 10 | 10 | | | |
| Scheme | primitives | si's registrations in five shapes (`Def`... `DefCtl`, `Alias`, `reg`'s literals, one `aset`) | 472 | 245 | 5 | | 222 |
| Wasm | items | SPEC §2's table | 23 | 20 | | 3 | |
| Wasm | structured | `text.ae`'s `label-kws` | 4 | 4 | | | |
| Wasm | instructions | `ops.ae`'s `rows` (the estimate was 493) | 567 | 562 | 4 | 1 | |
| C | expressions | `print.ae`'s `expr`, and its four fallbacks | 56 | 48 | 7 | 1 | |
| C | statements | `print.ae`'s `stmt!` | 20 | 19 | | 1 | |
| C | declarations | `print.ae`'s `decl-str`, `directive-str` | 18 | 8 | 9 | 1 | |
| C | types | `print.ae`'s `base-spec`, `quals`; `check.ae`'s `base-syms` | 53 | 47 | 6 | | |
| C | node program | ci's loader's switches | 114 | 101 | 4 | 8 | 1 |

What it showed, beyond the counts:

- **The vocabulary was short by seven:** `core/params` (arity dispatch, defaults, rest and keywords), `num/generic` (arithmetic on
  a dynamic numeric tower), `obj/array-copy`, `obj/bytes-get` and `obj/bytes-set` (a managed byte array read at a byte offset),
  `flat/memory` (an address space declared), `type/decimal` (C23's decimal floats). The axes held.
- **Scheme's conditions are effects, not unwinding:** `with-exception-handler` installs a handler that runs in the raiser's context
  (`dc/prompt`), `raise` and `raise-continuable` are `dc/perform`, and only `guard` unwinds, through a continuation. This is
  evidence for CRS7: delimited control as the one mechanism.
- **C's `setjmp` is a prompt** (`sj`, `sjbody`: `dc/prompt` with `dc/abort`), and its node program is typed by value class
  (integer, float, wide), which the core's representation types subsume.
- **Wasm maps one to one:** GC's structs and arrays onto `obj/`, the linear memory onto `flat/`, its tables onto managed arrays.
- **The disposition `:syntax` widened** to a lowered representation's wrappers (C's `ei`, `ef`, `ew`: an expression for its effect),
  which have no semantics of their own. No fifth disposition was needed.
- **The node program's two consumers agree:** cf2g takes the same 102 expression and statement kinds as ci's loader. The 12 it
  lacks are the top-level commands, which it hands to the loader as data.
- **Two findings for the crops' owners:** ci's `iBuiltins` and `fBuiltins` are consulted but filled nowhere in the tree, and
  `doc/c/CI.md`, which `go/arbace/ci/load.ae` names as the kinds' reference, is not in the tree (nor in doc/ARBACE-2026.md's list).

The agents' batches, with the effort each crop's judgment needs. The user's rules apply: Sonnet for mechanical work, never below
medium, never xhigh.

| batch | crops | model |
|---|---|---|
| 1 | Go (about 107 heads; goi's operations), LLVM IR (about 85), the JVM's class files (the opcodes of `ops.ae`), MLIR (by dialect, from `ods.edn`) | Sonnet, medium |
| 2 | the three assembly crops together (by the semantic families of x86i, a64i and rv64i, not by mnemonic), Python (112 ASDL nodes, about 80 IR operations) | Sonnet, medium |
| 3 | Clojure with Java (special forms, `Code` and `CF` nodes), C++ (C's plus about 70), Rust (items, MIR forms), OCaml (Parsetree, Lambda), Haskell (`hs/` heads, STG), JavaScript (ESTree-like nodes, its IR) | Opus, medium |

**Exit.** The check passes on all eighteen crops, its controls fail as they must, the report is committed on the branch, and the user
has read the report. **Cost.** No build and no lock; the check runs in seconds. The agents' batches are paced by the shared allowance
(on 2026-12-15 about 144% until 2026-12-19 21:00 UTC over two subscriptions, shared with the Mac, the user's word).

## 3. The measurements the survey left open, after the clean run

| id | what | feeds | cost |
|---|---|---|---|
| M1 | the lowered representations' sizes per test (node programs, Lambda, STG, pyi's IR, JavaScript's IR) over each crop's essential corpus (§8, third item) | CRS20 | an evening |
| M2 | CRS17 (b)'s one-day experiment: goi runs cf2g's output of C's essential corpus; the verdicts and time against ci (§8, second item) | CRS17 | one day, its run at night |
| M3 | go-whim's suggestion (the survey's last section): Arbace's own namespaces, or one jdk26u module's Java forms, imported as a graph. It gives the import's time, the memory per node, the read's time, and the units one commit changes under each of the two keys; `bin/gate-unit-keys` already measures the last per namespace | CRS21; the definition-hash survey | two days |
| M4 | the baselines of rule 4: GG5's clean record, each crop's steps' seconds and peaks, tabled per crop. Each machine's speed against its reference toolchain (§8, fourth item) stays optional | every stage's bounds ([BOUNDS.md](BOUNDS.md)) | an hour, after the record |

## 4. The decisions, in the order the stages need them

Each batch is brought to the user in one message: the options, the survey's recommendation, and the inventory's evidence. Nothing in
a batch counts as decided until the user rules on it.

| batch | when | questions | the survey recommends |
|---|---|---|---|
| D1 | after CR0's report, before CR1 | CRS13 (provenance: locations, and go-whim's stable ids with the record of superseded ids); CRS8 (types); CRS9 (numerics and undefined behaviour); CRS3 (the memory worlds); the kernel's two families of operations, values and places, with declared effects (the 2026-12-13 section) | (b); (b); (b); (b), with lifetime as an attribute of allocation; two families |
| D2 | before CR2-CR4, and before the kernel-demo's K2 | CRS23 (the order: the flat hub first); CRS17 (one evaluator); CRS18 (one compiler); CRS14 with CRS15 (how transpilation is built; the first pairs) | (a); (c), each machine kept as its crop's oracle; (a) now, (c) as the horizon; (c) now with (b) the aim, C → Rust then C → Go |
| D3 | before CR6 and CR10 | CRS20 (the encoding); CRS21 (keys per unit, with the definition-hash survey's findings); CRS19 (attachment) | (b); (b), then (c); (c) for readers and printers |
| D4 | before CR7-CR9 | CRS7 (control); CRS4, CRS5 and CRS6 (the boundary); CRS10 (strings); CRS11 (concurrency); CRS12 (laziness) | (b); (b), (b), and (a) with pinned byte arrays as the zero-copy case; (b); (a); (a), late |

**D1, ruled 2026-12-15** (doc/CORE-SURVEY.md, "Decided (the user, 2026-12-15)"): every recommendation of D1's row, and the
inventory's own (INVENTORY.md §3-§5): the 32 proposals adopted with the two merges, the axes' values added, `num/transcendental`.

**D2, ruled 2026-12-15** (doc/CORE-SURVEY.md, "Decided (the user, 2026-12-15)"): every recommendation of D2's row, and the choice
§5 left to it: the structured flat dialect is raised right after CR2 (CR4a below), and K2's c2r is written over it as core passes
from its first line, beside CR3; nothing of c2r is written over C forms to be ported later.

**D3, ruled 2026-12-17** (doc/CORE-SURVEY.md, "Decided (the user, 2026-12-17)"): every recommendation of D3's row. CRS20 (b), an
own binary encoding after MLIR's bytecode, the text canonical and text ↔ binary byte for byte; CRS21 (b) now, a content key per
unit at every stage with per-unit summaries in place of whole-program analyses, then (c), structural sharing in memory (stable ids
the identity, hashes the keys only, as go-whim measured); CRS19 (c), readers and printers as separately compiled crop programs
speaking encoded forms over a pipe, (a) kept for development, (b) for the core and its evaluator, (d) research after the own back
end. CR6 and CR10 build them.

**D4, ruled 2026-12-17** (doc/CORE-SURVEY.md, "Decided (the user, 2026-12-17)"; the decision brief, kept in the queue as
reports/d4/d4-brief-1217.md): every recommendation of the brief, which differs from D4's row above in four places. CRS7 (b),
delimited control the core's one control primitive, plus a `:control` mark on the operations' definitions (terminator, may unwind,
may suspend, may capture) and one-shot or multi-shot an attribute of `dc/capture`, one-shot compiled on Go's public `iter.Pull`
(as go/arbace/js/rt/coro.ae), no runtime patch. CRS12 (a), split: `lazy/thunk` and `lazy/force` defined now (a thunk a write-once
place) for CR7 and CR9, blackholing and STG's update frames at CR11. CRS11 (a), Go's memory model, plus boundary operations that
declare the locks they hold and release (oicapi's rule made general), and a place shared by two crops under Go's model, any
difference a recorded class. CRS4 (b), interface types at boundaries, values CR6's encoding carries (CR8's boundary and CR10's
pipe one vocabulary). CRS5 (b), adapters generated per signature, keyed by the declaration's unit. CRS10 (b), each side's encoding
explicit, the boundary's string type WTF-8 with a separate bytes type, and a defined trap when a crop that requires scalar values
receives a lone surrogate. CRS6 (a), handles in a boundary table of two kinds, `own` (freed explicitly) and `borrow` (released when
the call returns), pinned byte arrays the zero-copy case. The brief's data corrections are made in the inventory (INVENTORY.md
§9's tables: on an exclusive axis, `:concurrency`, `:evaluation` and `:control`'s shots, an entry's own value replaces its
candidates' defaults, by the user's ruling (b); asm-amd64's `monitor`/`mwait` under `:x86-tso`).

## 5. The stages after CR0

The survey's §5, with what each needs first. Sizes are the survey's estimates (S: days; M: one to two weeks; L: more).

| stage | what | needs | proof | size |
|---|---|---|---|---|
| CR1 | the kernel: `doc/core/SPEC.md` (operations, regions, blocks, attributes, types, locations and ids, as Clojure data), its reader and printer. **Built 2026-12-15 on the branch** (SPEC.md §9): three samples and 21 controls; 9,573 MLIR sections as units and back byte for byte, every read-level pass among them; MLIR's 3,460 definitions and the corpus's 91,389 operations by the two families; the step `core-kernel`, its proof at the merged head | D1 | core forms print back byte for byte; MLIR's generic-form corpus read and printed as core forms byte for byte | M |
| CR2 | the flat dialect by raising: C's node program as core forms, one operation per command. **Built 2026-12-15 on the branch** (SPEC.md §10): 60 operations in 9 dialects, every kind of ci's loader; one unit a program (no split before D3); the sample and 8 programs byte for byte, 5 run by ci after the round trip; 13 controls (11 a program, 2 for the one-unit rule), the Mac's review fixed; the step `core-kernel-c`, its first proof (`--record`) at the merged head | D2 (CRS23) | the node program printed back from core forms byte for byte over C's corpora and musl; ci runs the printed programs with per-test verdicts equal to `test/c/check*.edn` | M |
| CR3 | the core's evaluator and compiler for the flat dialect, from staged definitions (`defnode` extended to a table of core operations) | D2 (CRS17, CRS18), D1 (CRS9) | per test equal to ci; the compiler's Go forms byte for byte cf2g's, then free to differ once the records hold; rule 4's bounds against ci and cf2g | M-L |
| CR4a | the structured flat dialect: C forms raised into core forms, loops, branches and scopes kept (moved after CR2 by D2) | CR2, D2 | C forms printed from the core equal to the reader's over C's corpora and musl; the structured dialect lowered to the flat one and on to the node program, which ci runs with per-test verdicts equal to `test/c/check*.edn` | M |
| K2 | the kernel-demo's c2r (C → Rust) written as core passes over CR4a from its first line, beside CR3: its types, layout, integers, pointers, unions, bit-fields, statics, symbols, calls, goto's tiers 1-2 and varargs (doc/KERNEL-DEMO-SURVEY.md §8) | CR4a, D2 (CRS14, CRS15) | the survey's K2 proof: GCC's torture `execute` through c2r on the hosted target, each test by its own verdict, every non-pass classed; determinism; the idiom counted (the share of `unsafe` and raw pointers) | M-L |
| CR4b | C → Go printed idiomatically through repr/go from the structured dialect; K3 onwards on c2r's core passes (the kernel's boot transcript) | CR3, CR4a | goi's checker accepts the Go, gc builds it, C's records hold per test, `gofmt` and `vet` counted; the kernel's boot transcript for c2r | L |
| CR5 | LLVM IR, C++ and Rust onto the core: `arbace.cpp.lower` emits the flat dialect instead of C forms | CR3 | llvmi's, cppi's and rsi's records per test unchanged | M |
| CR6 | the binary encoding and keys per unit, on the flat path | D3 | text ↔ binary byte for byte over every committed forms tree (`jdk/`, `tamago/`, musl's forms); a unit's change rebuilds that unit alone, measured | M |
| CR7 | the managed and control dialects, with Scheme: its core forms lowered into them; delimited control | D4 | si's records per test (check, R7RS, SRFI, ecraven); its AOT against `arbace.scheme.aot`'s records | L |
| CR8 | the boundary: interface types and handles; one library bridge (pyi's bzip2 through `clib`, or hsi's `cprog`) rewritten as a core boundary | D4 | the library's tests byte for byte; one mixed C + Scheme (or C + Clojure) program as one core program; two managed worlds calling each other, Scheme and OCaml with C the third (SPEC §36, `duo`) | M |
| CR9 | Clojure and Java forms on the core: `Compiler`'s `Expr` trees lowered to core forms (c2j's successor) | CR7, CR8 | diffcheck per form; Clojure's suite per test; Java's essential records | L |
| CR10 | attachment: a reader as a compiled crop program speaking encoded forms over a pipe, `(attach :CROP)` at the REPL | D3, CR6 | the attached reader's forms byte for byte the evaluated reader's, over the crop's read corpora; its speed measured | M |
| CR11 | OCaml (Lambda), Python (its IR), Go, Wasm and Haskell (STG, laziness) onto the core, one at a time, each machine kept as its oracle | CR7-CR9 | each crop's records per test | L each |
| CR12 | the own back end for the flat dialect: machine code from the assembly crops' encoders and linker, loaded in process (wazero's method) | CR3 | the flat dialect's records per test | L, research |

### 5.1 The tracks beside the stages

- **The definition-hash survey** (the user, 2026-12-13: after the tag). It starts from M3 and from go-whim's measured answer: names
  (stable ids) for identity, hashes as cache keys only. Its first scope is c2j's output for Arbace's own namespaces keyed per
  definition. That shortens today's gate build without waiting for the core, and it becomes CR6's keys (CRS21).
- **The kernel-demo's K2** (c2r). Its rulings KDS20-KDS24 are to be read against CRS14 before it starts. If c2r is written as core
  passes (CRS14 (c)), K2 either waits for CR2's flat dialect or writes its passes over C forms first and ports them in CR4. That
  choice is part of D2. **Ruled with D2 (2026-12-15)**: neither; the structured flat dialect comes right after CR2 (CR4a), and K2
  is written over it as core passes beside CR3.
- **The own native-ISA back end**, the long-term goal (the user, 2026-12-11), is CR12. With staged definitions it is a third template
  set over the same operations, not a third implementation (the survey's "Futamura's lessons").

## 6. On the calendar (an estimate)

- **The week of 2026-12-15**: CR0.1-CR0.3 in the main session, beside the clean run; CR0.4's first batch as the allowance allows.
- **After the tag**: CR0.4 and CR0.5; M1-M4 in the nights; D1 brought to the user.
- **Then, in order**: CR1 (one to two weeks); D2; CR2 (one to two weeks); CR3 (two to four weeks); CR4 with K2; CR5. CR0-CR5 is two
  to three months by these estimates. **Since D2 (2026-12-15)**: CR1 (built); D2 (ruled); CR2; CR4a (one to two weeks); CR3 and K2
  side by side; CR4b; CR5. The definition-hash survey runs beside them from the tag.

## 7. The risks the plan watches

These are the survey's §7, each with what this plan does about it.

- **A second system.** One hub moves first (the flat hub, four crops), and each move is proved on records that exist (rules 1 and
  3).
- **Speed.** Each stage's bounds (rule 4), against GG5's baselines; for the value-and-place principle, the measure the survey asks for:
  a crop lowered through the core reaching its present machine's speed.
- **The gate's cost while two evaluators run per crop.** The differential runs go to the night's tier (the survey's §7); the
  essential gate keeps one evaluator per crop.
- **Coupling to MLIR.** The kernel's SPEC is Arbace's; MLIR's forms stay faithful to MLIR, an instance of the shape, not its source
  (CRS2 (b) as the user ruled it).
- **Undefined behaviour as policy** (CRS9 (b)) rules out an optimiser that exploits it. D1 asks it as a choice in favour of the
  judges, stated as such.
