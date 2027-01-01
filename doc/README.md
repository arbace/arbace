# The pages of doc/

Most of these pages are working notes. They were written while a part was planned and built, for the people and the AI agents who build it, and they keep old plans and decisions on purpose. This page says where a newcomer finds the few that explain.
What Arbace is stands in [../README.md](../README.md).

**How to read them.** A page called SPEC says how a thing works today. LIMITS says what does not work. A page called SURVEY began as a plan: its first part is what we thought before building, and the sections "As built" say what came of it. NOTES are remarks from the work.
"The user" is the person who directs the project and decides; words such as KN-D4 or CRS1 (c) are numbers of such decisions. Paths below `/root` are those of the host where Arbace is developed.

## To begin with

| page | what it explains |
|---|---|
| [TRY.md](TRY.md) | building Arbace and what to do with it, language by language |
| [LANGUAGES.md](LANGUAGES.md) | the eighteen languages with the numbers of their checks |
| [MADE.md](MADE.md) | how Arbace is made: what is there and what is not, its C compiler, its runtime, its seed, and the words we use |
| [core/GUIDE.md](core/GUIDE.md) | the common representation under all languages, with one small C function on its way through it. **The best first page about the inside** |
| [core/LIMITS.md](core/LIMITS.md) | what is refused, or answers differently from a language's own compiler |
| [ARBACE.md](ARBACE.md), [VENDOR-NOTES.md](VENDOR-NOTES.md) | what `arbace/` holds; how Clojure became Arbace, and where the two differ |
| [STANDALONE-NOTES.md](STANDALONE-NOTES.md) | how Arbace builds itself without a JVM, and the seed |
| [REPR-CLOJURE.md](REPR-CLOJURE.md) | Clojure code on Arbace |

## One language

| language | its forms | how it is run and compiled |
|---|---|---|
| Java | [classes/SPEC.md](classes/SPEC.md) | [go/CLASSFORMS-REPL.md](go/CLASSFORMS-REPL.md), [go/J2G-SPEC.md](go/J2G-SPEC.md) |
| Go | [go/SPEC.md](go/SPEC.md) | [go/GOI-SPEC.md](go/GOI-SPEC.md), [go/BUILD.md](go/BUILD.md) |
| C | [c/SPEC.md](c/SPEC.md) | the same page; [core/BACKEND-PILOT.md](core/BACKEND-PILOT.md) for machine code |
| C++ | [cpp/SPEC.md](cpp/SPEC.md) | [cpp/CODEGEN.md](cpp/CODEGEN.md) |
| Scheme | [scheme/SPEC.md](scheme/SPEC.md) | [scheme/SCHEME-SURVEY.md](scheme/SCHEME-SURVEY.md) |
| OCaml | [ocaml/SPEC.md](ocaml/SPEC.md) | [ocaml/TYPER.md](ocaml/TYPER.md), [ocaml/OCAML-SURVEY.md](ocaml/OCAML-SURVEY.md) |
| Python | [python/SPEC.md](python/SPEC.md) | [python/PYI-SPEC.md](python/PYI-SPEC.md) |
| JavaScript | [js/SPEC.md](js/SPEC.md) | the same page |
| Rust | [rust/SPEC.md](rust/SPEC.md) | [rust/EVAL.md](rust/EVAL.md) |
| Haskell | [haskell/SPEC.md](haskell/SPEC.md) | [haskell/HASKELL-EVAL-SURVEY.md](haskell/HASKELL-EVAL-SURVEY.md) |
| LLVM IR | [llvm/SPEC.md](llvm/SPEC.md) | [llvm/LOWER.md](llvm/LOWER.md) |
| MLIR | [mlir/SPEC.md](mlir/SPEC.md) | [mlir/MLIRI.md](mlir/MLIRI.md) |
| WebAssembly | [wasm/SPEC.md](wasm/SPEC.md) | [wasm/WAI.md](wasm/WAI.md) |
| Java class files | [jvm/SPEC.md](jvm/SPEC.md) | [jvm/B2J.md](jvm/B2J.md) |
| Assembly for x86-64, arm64, RISC-V | [asm/SPEC.md](asm/SPEC.md) | [asm/AMD64.md](asm/AMD64.md) |

## The Linux kernel's needs

| page | what it explains |
|---|---|
| [core/KERNEL-NATIVE-SURVEY.md](core/KERNEL-NATIVE-SURVEY.md) | one C file of the kernel compiled to an object by our own compiler |
| [core/KERNEL-LINK-SURVEY.md](core/KERNEL-LINK-SURVEY.md) | the kernel linked by our own linker |
| [core/KERNEL-HOST-SURVEY.md](core/KERNEL-HOST-SURVEY.md) | the programs and makefiles of the kernel's build, read and run by Arbace |
| [core/KERNEL-RUST-RULES.md](core/KERNEL-RUST-RULES.md) | C to Rust: what the kernel's C may do, and what Rust's compiler assumes |
| [asm/KERNEL-EMU-SURVEY.md](asm/KERNEL-EMU-SURVEY.md) | the machines in software that boot a kernel |
| [asm/KERNEL-OBJTOOL-SURVEY.md](asm/KERNEL-OBJTOOL-SURVEY.md) | the kernel's `objtool`, by Arbace |

## How it is checked, and the work itself

| page | what it explains |
|---|---|
| [CROPS-SCORE.md](CROPS-SCORE.md) | how the percentages for each language are counted |
| [LAYOUT.md](LAYOUT.md) | every directory and tool, in detail |
| [AGENDA.md](AGENDA.md) | where the work stands and what comes next |
| [JOURNAL.md](JOURNAL.md) | every important decision and step, by date |
| [MILESTONES.md](MILESTONES.md) | the milestones until 2026-12-08, and the names that things had before |
| [ARBACE-2026.md](ARBACE-2026.md) | what stayed in the older repository |
