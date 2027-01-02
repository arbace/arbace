# Arbace

**Arbace is a Lisp that reads programs of other languages into its own data, runs them, compiles them, and prints them back as source text.**

It comes from Clojure. A C file, a Python module or a Java class becomes nested lists, which we call **forms**. The same tools then read, change and check them, whatever language they were written in.

The purpose: while an AI agent can already take any piece of software and make sense of it, Arbace intends to be a more formal representation of the ideas that the software culture has evolved over the last decades. Sooner or later it may
serve as a framework for tools that make sense of any software at scale, with precision and with reproducibility, for the benefit of humans and AI agents alike.

This C function

```c
int sum(const struct list *l) {
	int s = 0;
	for (; l; l = l->next)
		s += l->value;
	return s;
}
```

is this in Arbace, and prints back as C, as Rust, or as machine code:

```clojure
(c/defn sum ^int [^{:tag (* (const (struct list)))} l]
  (let [^int s 0]
    ^:c/bare (for [] l (set! l (-> l next))
      (set! s + (-> l value)))
    (return s)))
```

## What is there

- **Eighteen languages**, each checked against its own test suites: Clojure, Java, Go, C, C++, Scheme, OCaml, Python, JavaScript with TypeScript, Rust, Haskell, LLVM IR, MLIR, WebAssembly, Java class files, and the assembly of x86-64, arm64 and RISC-V. How far each goes, in numbers: [doc/LANGUAGES.md](doc/LANGUAGES.md).
- **A C compiler, an assembler and a linker of its own.** They build a Linux kernel that boots.
- **C to Rust**, close to the C and `unsafe`: 2,229 files of Alpine Linux's kernel, booted.
- **It builds itself**, and the second and the third build are the same, byte for byte.

Two repositories are built on it: [kernel-demo](https://github.com/arbace/kernel-demo), the Linux kernel's C translated to Rust, and [lisp-machine](https://github.com/arbace/lisp-machine), a machine where Arbace is the only program on a Linux kernel.

## What is not

- Not every program of these languages works. What is refused, or answers differently, is listed in [doc/core/LIMITS.md](doc/core/LIMITS.md).
- Names and options still change. There are no numbered releases and there is no manual.
- It runs on Linux, x86-64 and arm64. macOS and Windows are not supported.

## Try it

Download the [ready-built program](https://github.com/arbace/arbace/releases/tag/build-3895645e) for Linux on x86-64, or build it from a clone. That takes 10 to 15 minutes on a machine with 64 threads, **33 GB of free memory** and 20 GB of disk:

```sh
git clone --depth 1 https://github.com/arbace/arbace && cd arbace
export ARBACE_GOROOT=/path/to/tamago-go    # Go 1.27.1 of the TamaGo project
bin/seed --build
target/seed/amd64/arbace -e '(+ 1 2)'      # 3
```

What to do with it, language by language, and what the build needs: [doc/TRY.md](doc/TRY.md).

## Read on

- [doc/README.md](doc/README.md): the way into the pages of `doc/`, working notes for those who build Arbace.
- [doc/MADE.md](doc/MADE.md): how Arbace is made: its runtime, its seed, what comes from outside, and the words we use.
- [doc/JOURNAL.md](doc/JOURNAL.md): every decision, in order.
- [CLAUDE.md](CLAUDE.md): the rules for work on Arbace, by people and by AI agents.

## License

The Eclipse Public License 1.0, like Clojure. The parts that come from other projects keep their own licenses: [LICENSE.md](LICENSE.md).
