# How Arbace is made

What there is today, what there is not, and how the parts stand under each other. The short version is [../README.md](../README.md).

## What is there, and what is not

| there today | not there |
|---|---|
| Eighteen languages, each read, run, compiled and printed ([LANGUAGES.md](LANGUAGES.md)) | Every program of these languages. What is refused, or answers differently, is listed: [doc/core/LIMITS.md](core/LIMITS.md) |
| One program for Linux, on x86-64 and arm64, that builds itself again from its own sources. For x86-64 it can be [downloaded ready built](https://github.com/arbace/arbace/releases/tag/build-aa89b045) | A download for arm64. There you build it, and that takes much memory ([TRY.md](TRY.md)) |
| A C compiler, an assembler and a linker of our own for x86-64, arm64 and 32-bit x86. On x86-64 they make a Linux kernel that boots | A replacement for gcc: the code is larger and slower, and only what the kernel and our tests need has been tried |
| Checks for each language against its own test suites, with every failure in a list with its reason | A stable language or a stable command line. Names and options still change, and there are no numbered releases |
| Clojure's own test suite, run on Arbace | Java's class files in the main program: Arbace's executable has no JVM. Clojure libraries are used from their sources |
| The full record of how it was made: [doc/JOURNAL.md](JOURNAL.md), since 2026-12-22, and the earlier journals that its head names | A manual. The pages of `doc/` are working notes, written for those who build Arbace; [doc/README.md](README.md) says where to begin |

It is developed on one host with Alpine Linux, and arm64 on a second one. Other systems have not been tried. macOS and Windows are not supported.

## C, machine code and the Linux kernel

Most of the newest work is about C, because the Linux kernel is written in it. Arbace has for this, all in its own forms:

- **A C compiler of its own.** It goes from C forms directly to machine code. No gcc and no LLVM is used. It is furthest on x86-64, where it compiles a whole kernel. For arm64 only some of a kernel's files have been compiled so far, and 32-bit x86 is used for the code that runs before the kernel proper.
- **An assembler and a linker of its own**, for the same machines, with the parts of GNU's tools that a kernel build needs: linker scripts, archives, `objcopy`, and the kernel's own `objtool`.
- **C to Rust.** It prints Rust that is meant to do the same as the C. This Rust is `unsafe` and stays close to the C. It is not safer or nicer than the C, and rustc must compile it.
- **Machines in software.** Programs that act as an x86-64 or an arm64 computer, precise enough to boot Linux without `/dev/kvm`. Two kernels can be run side by side there and compared call by call. These machines are slow, and they are less strict than real hardware.

What was made with it stands, with its records and its gaps, in two repositories of their own, [kernel-demo](https://github.com/arbace/kernel-demo) and [lisp-machine](https://github.com/arbace/lisp-machine):

- A Linux kernel compiled, assembled and linked by these tools alone boots and runs Arbace's prompt (lisp-machine).
- Alpine Linux's kernel for x86-64 boots with the 2,229 C files of its main part translated to Rust. The code that starts and unpacks it, and a small part that programs use (the vDSO), stay in C and assembler. There rustc, gcc and GNU's linker are used, not Arbace's own tools (kernel-demo).

No source of the Linux kernel is in this repository: it is under the GPL, and each of the two fetches it.

Where to read: [doc/core/GUIDE.md](core/GUIDE.md), the common representation under all languages; [KERNEL-NATIVE-SURVEY.md](core/KERNEL-NATIVE-SURVEY.md), the C compiler for kernel files;
[KERNEL-LINK-SURVEY.md](core/KERNEL-LINK-SURVEY.md), the linker; [KERNEL-RUST-RULES.md](core/KERNEL-RUST-RULES.md), what the kernel's C may do that Rust may not; [KERNEL-EMU-SURVEY.md](asm/KERNEL-EMU-SURVEY.md), the machines.

## The parts

- **The language.** Arbace started from Clojure's sources. Clojure's Java half was turned into forms too, so all of `arbace/` is one language, in files that end in `.ae`.
- **The runtime.** Arbace no longer runs on the JVM. Its own runtime and the needed part of the JDK's classes are held as Java forms and translated to Go; Go's toolchain compiles them. So Go's compiler and Go's runtime are still under everything.
- **The bootstrap.** Stage 0 builds Arbace from this checkout; the result builds it again, and again. The second and the third build must be the same, byte for byte (`bin/arbace-go --fixpoint`). `bin/seed --verify` prints the seed again from its commit and compares.
- **How much is held in forms.** 95 % of the code in this repository, by bytes; 90 % when code converted from other projects is left out. But of the commands in `bin/` only 2 % are forms: they are shell scripts
  ([the record](../test/homogeneity/arbace.edn), measured on 2026-12-29).
- **What comes from outside** is fixed by a digest: the Go toolchain, the JDK's sources, every test suite. `bin/` fetches it when it is needed, except the Go toolchain, which you build. Most of it stays outside git; some tests are in `test/`.

An earlier Arbace on the JVM (Java 26) and an earlier one for Go are kept as they were in [arbace-2026](https://github.com/arbace/arbace-2026), on the branches `arbace-for-java-26` and `arbace-for-golang`. That repository also has the history before
2026-12-14, when this one began. A commit named in an older page is a commit of arbace-2026. The milestones until 2026-12-08, with their numbers: [doc/MILESTONES.md](MILESTONES.md).

## Words

- **Form**: a piece of a program as Arbace's data, mostly a nested list.
- **Crop**: one of the eighteen languages, with its reader, printer, interpreter, compiler and checks.
- **REAP**: read, eval, AOT, print, the four things a crop does. *Eval* is to run a program directly; *AOT*, ahead of time, is to compile it first.
- **Seed, stage 0**: Arbace printed as Go source, and the first executable made from it.
- **Gate**: the checks that each change to the main branch must pass (`bin/gate`). It needs a large machine and is not needed to use Arbace.
- **Record**: a file with the results of a check, written by a program. The numbers on these pages come from records.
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
| `doc/` | the pages: [doc/README.md](README.md). [CLAUDE.md](../CLAUDE.md) has the rules for work on Arbace, by people and by AI agents |
