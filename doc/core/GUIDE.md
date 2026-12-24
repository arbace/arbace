# A reader's guide to the core

For a person or an AI agent who opens the core for the first time. It points; [SPEC.md](SPEC.md) and
[BACKEND-PILOT.md](BACKEND-PILOT.md) say. Where this guide and the code differ, the code is right.

## 1. What the core is

Arbace holds eighteen languages ("crops", `test/crops/crops.edn`), each read into forms, run and printed back. The core is
one representation under them: a program of any of those languages as operations of one shape, with one set of rules for
identity, effects and control. So one evaluator, one set of passes, one back end and one encoding can serve many languages.

The shape is MLIR's, written as Clojure data (CRS1 (c), CRS2 (b)). A **unit** is a text of **operations**. An operation has
a name `dialect.op`, operands, results, attributes, and **regions** of **blocks** that hold further operations. Every
operation and block has a stable id (§6). An operation is a **value** operation (no effect) or a **place** operation (it
declares what it reads and writes) (§7). The reader checks shape and identity; what an operation means is its definition,
a table in `test/core/*.edn`.

A program goes this way. The words for the two directions differ by crop (see the end).

1. **Text to forms.** The crop's reader (`arbace/repr/LANG.ae`, `bin/repr-LANG read`), or its front end's IR.
2. **Forms to a unit.** A namespace of `arbace/kernel/` (`c.ae`, `wasm.ae`, `python.ae`, ...) turns them into operations.
3. **The unit is run** by an evaluator in Go forms: `go/arbace/coreflat` for flat memory; `go/arbace/coremanaged` and the
   other `go/arbace/core*` for managed languages, mostly over that crop's own interpreter.
4. **Or compiled**: to native code (`arbace/kernel/native.ae` and `native/`), to Go forms (`flatc.ae`, `cgo.ae`,
   `managedc.ae`), to Rust (`c2r.ae`) or to Java forms (`cljemit.ae`, `javaemit.ae`).
5. **And back to text.** The unit is turned back into the crop's representation and printed. The usual judge of a crop's
   path is that this gives the same bytes.

The common form is not one vocabulary for everything at once. C keeps a **flat** dialect (memory as bytes) and a
**structured** one (C's forms and types). The managed languages share the **managed** and **control** dialects (objects,
closures, exceptions, continuations). Two managed worlds, or a managed one and C, meet at the **boundary** dialect.

### One unit

`test/core/kernel/c-sample.c` has this function:

```c
static int twice(int v) { return v * 2; }
```

The C crop's node program for it, two lines of `test/core/kernel/c-sample.nodes`:

```clojure
(fn 0 "twice")
(code 0 1 0 0 0 0 [(pi 0)] (do [(ret (reti (bin "mul" "i32" (il 0) (i 2))))]))
```

And the unit's two operations for them, from `test/core/kernel/c-sample.core`:

```clojure
(op [] core.func [] :attrs {:fn 0 :sym_name "twice"} :loc (file-loc "c-sample.nodes" 6 1) :id 6)
(op [] core.code [] :regions [
  (region
    (block nil [[%a0 i64]] :id 8
      (op [] scf.scope [] :regions [
        (region
          (block nil [] :id 10
            (op [%0] place.get [] :attrs {:slot 0} :type (fn [] [i64]) :id 11)
            (op [%1] core.const [] :attrs {:value 2} :type (fn [] [i64]) :id 12)
            (op [%2] num.int [%0 %1] :attrs {:op "mul" :ty "i32"} :type (fn [i64 i64] [i64]) :id 13)
            (op [] core.return [%2] :type (fn [i64] []) :id 14)
          )
        )
      ] :id 9)
    )
  )
] :attrs {:fn 0 :frame 0 :nf 0 :ni 1 :params [[:slot 0]] :ret-f32 0 :variadic 0} :loc (file-loc "c-sample.nodes" 7 1) :id 7)
```

Read it so: one operation per node; `(op [RESULTS] NAME [OPERANDS] ...)`; the parameter is the block's argument `%a0`, bound
to slot 0; the multiply wraps as `i32`; `:loc` leads back to the node's line. `bin/core-kernel c-sample` raises the nodes
into exactly this text and lowers it back byte for byte.

## 2. A map of SPEC.md

What a program meets that the core refuses, answers otherwise or does not check, a table a language: [LIMITS.md](LIMITS.md).

**The kernel dialect and its text**

- §1-§9: principles, the unit, operations, names, types, identity, the two families, the checks.
- §16: the binary encoding `.aeb`, dialect versions, keys per unit.
- §17: a crop's reader and printer over a pipe (`attach`).

**The flat and structured dialects (C and what lowers to C)**

- §10: C's node program as flat units. §11: C's forms and checker results as structured units.
- §12: the flat evaluator, the compiler to Go forms (`flatc`), C's AOT from the unit, volatile.
- §13: LLVM IR, C++ and Rust on the core, composed through C or emitted directly.

**Each language's raising**

- §19.6: Scheme. §21: Clojure. §22: Wasm. §23: OCaml. §24: Java.
- §25 and §28: Go. §26 and §31: Python. §27: Haskell. §29: JavaScript.
- §35: MLIR's dialects. §43 and §49: class files. §18, §19: the managed and control dialects themselves.

**Machine code**

- §40-§42: the machine dialect, amd64 and arm64 instructions as operations.
- §44-§47: what an instruction does, RISC-V, amd64, arm64. §48: the native emitter's templates judged as units.
- BACKEND-PILOT.md: §1-§13 the first pilot; §14-§23 arm64 and amd64 natively; §24-§26 the wide class and LLVM's units;
  §27, §29 the executable Arbace compiles alone; §28 emission; §30, §32 registers; §31 atomics; §33 call depth;
  §34 C++'s and Rust's runtimes; §35 loading images.

**Printing and compiling out**

- §14: C as idiomatic Go (`cgo`). §15: C as Rust (`c2r`), and the kernel demo's needs.
- §32: the managed languages compiled to Go. §33: the emitter from the core to Java forms.

**Passes, stores, the boundary**

- §34: passes over the flat dialect. §38: provenance, from an address back to the source. §39: stores of units.
- §20: the boundary dialect (bzip2 from Python). §36: several managed worlds in one program.

**Checks**

- §8: the kernel's own. §30: coverage accounting. §37: the verbs as gate steps. §50: random C programs over the roads. §51: C++. §52: class files against
  HotSpot. §53: random programs over CR8's boundary. §54: the flat dialect. §55: exception tables that do not nest. §56: LLVM IR.
  §57: real programs as LLVM IR. §58: the native floor. §59: real programs' IR through the direct emission. §60: calls
  between native functions that are still steps. §61: real C programs.

Inside a chapter, "As built" subsections are history: each says what was true at its branch. A "(Since ...)" note marks
what has moved. DECISION blocks say whether the user ruled them.

## 3. Where the code lies

| what | where |
|---|---|
| the kernel: reader, printer, identity | `arbace/kernel.ae` |
| raisings, lowerings, compilers, printers | `arbace/kernel/*.ae`, subdirectories `asm/`, `native/`, `llvm/`, `managedc/`, `c2r/`, `cgo/` |
| evaluators and runtime support, in Go forms | `go/arbace/core*` |
| the dialects' definitions | `test/core/{flat,cstruct,managed,control,bound,cr11,mach}.edn` |
| dialect versions | `test/core/dialects.edn` |
| samples, fixtures, records | `test/core/kernel/`, `test/core/` |
| the command | `bin/core-kernel`, its drivers `bin/lib/core/` (the header of `bin/core-kernel` documents the verbs) |
| some of the evaluators' Go programs | `tools/flatrun`, `tools/managedrun`, `tools/boundrun` |
| gate steps | `test/gate/steps.edn`, names `core-*` |
| plan, inventory, open design | `doc/core/PLAN.md`, `INVENTORY.md`, the other files of `doc/core/` |

## 4. Ten things to run by hand

From the checkout's root. The host is stage 0 (`bin/seed` builds it); in a worktree without one, set
`ARBACE_HOST_EXE` to another checkout's `target/seed/<arch>/arbace`. Each was run on 2026-12-23 on a loaded amd64 host
with `GOMEMLIMIT=2GiB`; the time is that run's. `.tmp/` is gitignored; `mkdir -p .tmp` first.

| # | command | what it shows | it prints | time |
|---|---|---|---|---|
| 1 | `bin/core-kernel` | the verbs | `core-kernel: no verb given (all, check, ...)`, status 2 | 0.1 s |
| 2 | `bin/core-kernel print test/core/kernel/flat.core` | the canonical text | the file again, byte for byte (24 lines) | 1.4 s |
| 3 | `sed 's/:next-id 30/:next-id 5/' test/core/kernel/flat.core > .tmp/bad.core && bin/core-kernel read .tmp/bad.core` | the identity check | 23 lines, the first `... id 13 is not below :next-id 5`, status 1 | 1.6 s |
| 4 | `bin/core-kernel succession test/core/kernel/flat-0.core test/core/kernel/flat.core` | one version judged against an earlier | nothing, status 0 | 1 s |
| 5 | `bin/core-kernel enc encode test/core/kernel/flat.core .tmp/flat.aeb && bin/core-kernel enc print .tmp/flat.aeb` | the binary encoding and back | the same text; the `.aeb` is 1,484 bytes, the text 2,020 | 5 s |
| 6 | `bin/core-kernel c-sample` | the example of §1, and its controls | `core.kernel c sample: 20 judged, 0 failed` | 12 s |
| 7 | `bin/core-kernel control` | what may move across what | `core.control: 13 judged, 0 failed` | 2 s |
| 8 | `bin/core-kernel scheme-sample` | a managed crop's round trip | `core.scheme sample: 11 judged, 0 failed` | 4 s |
| 9 | `bin/core-kernel wasm-sample` | Wasm as units and back | `core.wasm sample: 22 judged, 0 failed` | 6 s |
| 10 | `bin/core-kernel flat-compile-sample` | a unit compiled to Go forms, equal to the recorded text | `core.kernel flat-compile sample: 8 judged, 0 failed` | 6 s |

Note that flat.core (2 to 5) is written by hand to exercise the kernel; its dialect names are not the flat dialect's as
built. Read `c-sample.core` for the real ones.

Longer ones, when you have minutes: `bin/core-kernel cstruct-sample` (40 s), `units` (30 s), `flat-sample` (builds the
evaluator and runs the sample on it, about a minute; not tried for this guide), `native-sample` (about 5 minutes, §37.1).
Anything that runs a whole corpus belongs under `bin/heavy-lock`.

## 5. Words with a special meaning

- **crop**: a language held by read and print interfaces on Arbace's one runtime.
- **core**, **kernel**: the common representation; the kernel is its shape and identity rules (CR1).
- **unit**: a text of operations with a header; also the piece a key or store holds (§16.8).
- **dialect**: a family of operation names with one prefix or one purpose (`flat`, `scf`, `dc`, `bound`).
- **raise / lower** (C): a node program into the core, and back.
- **lower / lift** (most other crops): the crop's representation into the core, and back.
- **judge**: the check that decides, from evidence, whether a result is right.
- **control**: a planted fault that the judge must refuse, by name.
- **mutant**: a deliberate change to a rule in the code, which some check must catch.
- **record**: a committed file of expected results that a run is held to.
- **refused**: not handled, and said so by name and class; never a silent fallback.
- **machine**: a crop's own interpreter or runtime; in "machine code", the processor's.
- **twin**: the core's evaluator for a crop, built over that crop's machine in Go forms.
- **world**: one language's side of a program that mixes languages; the **boundary** is where they meet.
- **plain / machine function** (`cgo`): printed as ordinary Go, or left as the C crop's compiler makes it.
- **rung**, **ladder** (`cgo`, `c2r`): the steps by which printed code gets closer to hand-written code.
- **census**: a count of constructs or refusal causes over a corpus, kept to steer the work.
- **DECISION**, **ruled**: a choice written with its options; "ruled" means the user decided it.
- **CRn**, **CRSn**: PLAN.md's stages; the core survey's questions (doc/CORE-SURVEY.md).
- **queue N**: the number of the task that did the work.
- **stage 0**: Arbace built from the seed by Go alone; it hosts the tools.
