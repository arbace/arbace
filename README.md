# Arbace

**Arbace is a Lisp that reads programs of other languages into its own data, runs them, compiles them, and prints them back as source text.**

It comes from Clojure. A C file, a Python module or a Java class becomes nested lists, which we call **forms**. A program can be read, changed and checked as forms by the same tools, whatever language it was written in.

The purpose: while an AI agent can already take any piece of software and make sense of it, Arbace intends to be a more formal representation of the ideas that the software culture has evolved over the last decades. Sooner or later it may
serve as a framework for tools that make sense of any software at scale, with precision and with reproducibility, for the benefit of humans and AI agents alike.

Two other repositories are built on it:

- [kernel-demo](https://github.com/arbace/kernel-demo): the Linux kernel's C files translated to Rust, and the kernel booted.
- [lisp-machine](https://github.com/arbace/lisp-machine): a machine where Arbace is the only program on a Linux kernel.

## What is there, and what is not

| there today | not there |
|---|---|
| Eighteen languages, each read, run, compiled and printed (the table below) | Every program of these languages. What is refused, or answers differently, is listed: [doc/core/LIMITS.md](doc/core/LIMITS.md) |
| One program for Linux, on x86-64 and arm64, that builds itself again from its own sources. For x86-64 it can be [downloaded ready built](https://github.com/arbace/arbace/releases/tag/build-aa89b045) | A download for arm64. There you build it, and that takes much memory ("Try it") |
| A C compiler, an assembler and a linker of our own for x86-64, arm64 and 32-bit x86. On x86-64 they make a Linux kernel that boots | A replacement for gcc: the code is larger and slower, and only what the kernel and our tests need has been tried |
| Checks for each language against its own test suites, with every failure in a list with its reason | A stable language or a stable command line. Names and options still change, and there are no numbered releases |
| Clojure's own test suite, run on Arbace | Java's class files in the main program: Arbace's executable has no JVM. Clojure libraries are used from their sources |
| The full record of how it was made: [doc/JOURNAL.md](doc/JOURNAL.md), since 2026-12-22, and the earlier journals that its head names | A manual. The pages of `doc/` are working notes, written for those who build Arbace; [doc/README.md](doc/README.md) says where to begin |

It is developed on one host with Alpine Linux, and arm64 on a second one. Other systems have not been tried. macOS and Windows are not supported.

## The languages

"Read" means source text to forms, "print" means forms to source text. Most readers can also keep the layout and the comments; then the printed text is the same file, byte for byte.

| language | checked against | read | run | compiled | printed |
|---|---|---|---|---|---|
| Clojure 1.13 | Clojure's own test suite, and the answers of an older Arbace on the JVM | 909 | 21,124 (5 left out) | 834 (4 left out) | 1,031 |
| Java 26 | the JDK's tests | 7,906 | 3,291 (65 left out) | 3,306 (50 left out) | 3,356 |
| Go 1.27.1 | the tests of Go's distribution | 12,295 (67 left out) | 1,818 (20 left out) | 1,697 (141 left out) | 2,593 (129 left out) |
| C (C23) | gcc 15.2's tests and the C library musl | 5,507, **11 not** (8 left out) | 2,652, **18 not** (4 left out) | 2,655, **18 not** (1 left out) | 4,851, **3 not** (2 left out) |
| C++ (C++23) | g++ 15.2's tests; of the programs that run, every 25th | 6,266 (265 left out) | 81 (1 left out) | 81 (1 left out) | 3,883, **7 not** |
| Scheme (R6RS, R7RS) | the tests of Chez and Chibi | 1,371 | 2,878 (5 left out) | 2,556 (3 left out) | 1,364 |
| OCaml 5.5.0 | OCaml's tests | 3,162 | 607 (69 left out) | 607 (69 left out) | 3,082 |
| Python 3.14.10 | CPython's tests of its library; compiled: programs of our own | 3,735, **1 not** | 43,883 (4,407 left out) | 151 | 2,796 (4 left out) |
| JavaScript, with TypeScript | test262 and TypeScript's tests | 113,462 (71 left out) | 114,562 (6,459 left out) | 114,559 (6,457 left out) | 119,117 (137 left out) |
| Rust 1.99.1 | rustc's tests; only 6 programs are held to rustc's runs on every level | 33,346 | 6 | 6 | 33,346 |
| Haskell (GHC 9.14.1) | GHC's libraries and tests, and programs of our own | 2,690 | 952 (18 left out) | 139 | 1,345 |
| LLVM IR 23.1.5 | LLVM's tests | 4,269 | 561, **1 not** | 561, **1 not** | 564 |
| MLIR | MLIR's tests | 16,541 (1,027 left out) | 1,244 (12 left out) | 1,211 (10 left out) | 17,132 (676 left out) |
| WebAssembly | the tests of its specification | 8,453, **1 not** | 63,060 (64 left out) | 63,063 (61 left out) | 2,949 |
| Java class files | the JDK's classes | 135,034 | 5,624, **20 not** (76 left out) | 463 | 88,528 |
| x86-64 assembly | LLVM's tests; run: programs of our own, against the processor | 25,255 | 198 | 111 | 195,791 (723 left out) |
| arm64 assembly | LLVM's tests; run: Go's tests and programs of our own | 6,656 | 1,784 (5 left out) | 3,189 | 12,671 |
| RISC-V assembly | LLVM's tests | 18,626 (4 left out) | 1,306 (5 left out) | 29,611 (806 left out) | 21,845 (2 left out) |

The numbers are test cases that passed; what a case is differs from language to language (a file, a function, a program), so they can't be compared with each other. "Not": known failures, each in a list with its reason. "Left out": cases that we decided not to count,
because they ask for something that Arbace doesn't mean to have, such as the messages of one compiler, or because they take too long. The numbers are from the records of 2026-12-31 ([test/reap/matrix.edn](test/reap/matrix.edn)); `bin/reap` prints them, with the reasons.
**A full row does not mean that every program of the language works.** It means that these tests do.

## Try it

To look at it without building anything, take the [ready-built program](https://github.com/arbace/arbace/releases/tag/build-aa89b045) for Linux on x86-64; that page says what it can do alone. What follows builds it from the sources.

**What you need**

- Linux on x86-64 or arm64, with `bash`, `git`, `curl`, `wget`, `xz`, `tar` and the GNU tools (`coreutils`, `findutils`, `grep`, `sed`, `awk`, `util-linux`).
- **About 33 GB of free memory for the build.** Go compiles very large files here. With less, the system may stop the build.
- 10 to 15 minutes on a machine with 64 threads; the build used 44 minutes of processor time in all. A small machine needs correspondingly longer.
- About 20 GB of free disk while it builds. About 11 GB stay afterwards: 0.9 GB for the checkout, the rest for the build and Go's cache.
- Go 1.27.1 in the version of the TamaGo project, built from its sources: https://github.com/usbarmory/tamago-go. Another Go is refused: `bin/seed` compares the sources with [seed/goroot.sha256](seed/goroot.sha256).

**Build it**

```sh
git clone --depth 1 https://github.com/arbace/arbace
cd arbace
export ARBACE_GOROOT=/path/to/tamago-go    # without it, /root/tamago-go
bin/seed --build                           # fetches the seed (49 MB) and builds it
```

The **seed** is Arbace's own program, printed as Go source. Go's compiler makes the first executable from it, `target/seed/amd64/arbace` (`arm64` on arm64). We call it **stage 0**. It is a complete Arbace, and every other command here uses it.

**Use it**

```sh
arb=$PWD/target/seed/amd64/arbace          # arm64: target/seed/arm64/arbace
$arb                                       # the prompt; Ctrl-D ends it
$arb -e '(+ 1 2)'                          # 3
```

A C file as forms, as C again, as Rust, and as machine code. Save this as `.tmp/try/sum.c` (`.tmp` is not under git):

```c
struct list { int value; struct list *next; };

int sum(const struct list *l) {
	int s = 0;
	for (; l; l = l->next)
		s += l->value;
	return s;
}
```

```sh
bin/repr-c read .tmp/try/sum.c > .tmp/try/sum.c.ae         # C to forms
bin/repr-c print .tmp/try/sum.c.ae                         # forms to C, in one fixed layout
printf 'sum\t.tmp/try/sum.c\t\n' > .tmp/try/list.tsv       # a list of files: name, path, options
bin/core-kernel c2r-objects .tmp/try/list.tsv .tmp/try/rust   # .tmp/try/rust/sum.rs
bin/core-kernel native-obj .tmp/try/list.tsv .tmp/try/obj     # .tmp/try/obj/sum.o, and sum.s beside it
```

The function as forms:

```clojure
(c/defn sum ^int [^{:tag (* (const (struct list)))} l]
  (let [^int s 0]
    ^:c/bare (for [] l (set! l (-> l next))
      (set! s + (-> l value)))
    (return s)))
```

and as Rust:

```rust
pub unsafe extern "C" fn sum(mut l: *mut list) -> i32 {
    let mut s: i32 = 0;
    while !l.is_null() {
        s = s.wrapping_add(unsafe {
            (*l).value
        });
        l = unsafe {
            (*l).next
        }
    }
    s
}
```

Each of these commands takes 5 to 40 seconds and up to 2 GB of memory, most of it to load the tools. They print many lines that begin with `Reflection warning`; these are harmless. The first use of C fetches musl's sources.

Python the same way: `bin/repr-python read -o .tmp/try FILE.py`, then `bin/repr-python print -o .tmp/try/back .tmp/try/FILE.py.ae`. The other languages have a `bin/repr-NAME` too; each says at its head what it takes.

Go at Arbace's prompt:

```clojure
(ns go.demo (:require [arbace.go :as go]))
(go/import [strings "strings"])
(go/func Greet ^string [^string name] (+ "hello, " (strings/ToUpper name)))
(Greet "go")                               ; "hello, GO"
```

A Clojure library, from its sources (`.clj`, `.cljc`):

```sh
bin/repr-clojure read -o .tmp/try/lib path/to/library/src
ARBACE_PATH=.tmp/try/lib $arb -e "(require 'my.lib)"
```

`bin/arbace-go` and `make repl` start another executable, built from the sources of the checkout and not from the seed. **When it is missing they build it first. That takes about 40 GB of memory and can take hours.** To try Arbace you don't need it.

## C, machine code and the Linux kernel

Most of the newest work is about C, because the Linux kernel is written in it. Arbace has for this, all in its own forms:

- **A C compiler of its own.** It goes from C forms directly to machine code. No gcc and no LLVM is used. It is furthest on x86-64, where it compiles a whole kernel. For arm64 only some of a kernel's files have been compiled so far, and 32-bit x86 is used for the code that runs before the kernel proper.
- **An assembler and a linker of its own**, for the same machines, with the parts of GNU's tools that a kernel build needs: linker scripts, archives, `objcopy`, and the kernel's own `objtool`.
- **C to Rust.** It prints Rust that is meant to do the same as the C. This Rust is `unsafe` and stays close to the C. It is not safer or nicer than the C, and rustc must compile it.
- **Machines in software.** Programs that act as an x86-64 or an arm64 computer, precise enough to boot Linux without `/dev/kvm`. Two kernels can be run side by side there and compared call by call. These machines are slow, and they are less strict than real hardware.

What was made with it stands, with its records and its gaps, in the two repositories above:

- A Linux kernel compiled, assembled and linked by these tools alone boots and runs Arbace's prompt (lisp-machine).
- Alpine Linux's kernel for x86-64 boots with the 2,229 C files of its main part translated to Rust. The code that starts and unpacks it, and a small part that programs use (the vDSO), stay in C and assembler. There rustc, gcc and GNU's linker are used, not Arbace's own tools (kernel-demo).

No source of the Linux kernel is in this repository: it is under the GPL, and each of the two fetches it.

Where to read: [doc/core/GUIDE.md](doc/core/GUIDE.md), the common representation under all languages; [KERNEL-NATIVE-SURVEY.md](doc/core/KERNEL-NATIVE-SURVEY.md), the C compiler for kernel files;
[KERNEL-LINK-SURVEY.md](doc/core/KERNEL-LINK-SURVEY.md), the linker; [KERNEL-RUST-RULES.md](doc/core/KERNEL-RUST-RULES.md), what the kernel's C may do that Rust may not; [KERNEL-EMU-SURVEY.md](doc/asm/KERNEL-EMU-SURVEY.md), the machines.

## How Arbace is made

- **The language.** Arbace started from Clojure's sources. Clojure's Java half was turned into forms too, so all of `arbace/` is one language, in files that end in `.ae`.
- **The runtime.** Arbace no longer runs on the JVM. Its own runtime and the needed part of the JDK's classes are held as Java forms and translated to Go; Go's toolchain compiles them. So Go's compiler and Go's runtime are still under everything.
- **The bootstrap.** Stage 0 builds Arbace from this checkout; the result builds it again, and again. The second and the third build must be the same, byte for byte (`bin/arbace-go --fixpoint`). `bin/seed --verify` prints the seed again from its commit and compares.
- **How much is held in forms.** 95 % of the code in this repository, by bytes; 90 % when code converted from other projects is left out. But of the commands in `bin/` only 2 % are forms: they are shell scripts
  ([the record](test/homogeneity/arbace.edn), measured on 2026-12-29).
- **What comes from outside** is fixed by a digest: the Go toolchain, the JDK's sources, every test suite. `bin/` fetches it when it is needed, except the Go toolchain, which you build. Most of it stays outside git; some tests are in `test/`.

An earlier Arbace on the JVM (Java 26) and an earlier one for Go are kept as they were in [arbace-2026](https://github.com/arbace/arbace-2026), on the branches `arbace-for-java-26` and `arbace-for-golang`. That repository also has the history before
2026-12-14, when this one began. A commit named in an older page is a commit of arbace-2026. The milestones until 2026-12-08, with their numbers: [doc/MILESTONES.md](doc/MILESTONES.md).

## Words

- **Form**: a piece of a program as Arbace's data, mostly a nested list.
- **Crop**: one of the eighteen languages, with its reader, printer, interpreter, compiler and checks.
- **REAP**: read, eval, AOT, print, the four things a crop does. *Eval* is to run a program directly; *AOT*, ahead of time, is to compile it first.
- **Seed, stage 0**: Arbace printed as Go source, and the first executable made from it.
- **Gate**: the checks that each change to the main branch must pass (`bin/gate`). It needs a large machine and is not needed to use Arbace.
- **Record**: a file with the results of a check, written by a program. The numbers on this page come from records.
- **The box**: an earlier experiment, Arbace on a small virtual machine without Linux. It is not part of this repository any more, except some parts that the rest still uses (`tamago/`, `arbace/box/`).

## Where things are

| | |
|---|---|
| `arbace/` | the language, its compiler, and the readers, printers and compilers of the other languages |
| `go/`, `jdk/`, `overlay/` | the runtime: Go forms, the JDK's classes as Java forms, and what we changed in Go's and the JDK's own |
| `bin/` | every command; each file says at its head what it does. `make help` lists about 800 targets, most of them checks |
| `test/` | the checks and their records |
| `asm/`, `c/`, `cpp/`, `js/`, `jvm/`, `mlir/`, `scheme/`, `wasm/` | data of single languages |
| `seed/` | the digests of the seed and of Go's toolchain |
| `doc/` | the pages: [doc/README.md](doc/README.md). [CLAUDE.md](CLAUDE.md) has the rules for work on Arbace, by people and by AI agents |

## License

The Eclipse Public License 1.0, like Clojure. The parts that come from other projects keep their own licenses; [LICENSE.md](LICENSE.md) names each part and has all the texts.
