# Trying Arbace

To look at it without building anything, take the [ready-built program](https://github.com/arbace/arbace/releases/tag/build-aa89b045) for Linux on x86-64; that page says what it can do alone. What follows builds it from the sources.

**What you need**

- Linux on x86-64 or arm64, with `bash`, `git`, `curl`, `wget`, `xz`, `tar` and the GNU tools (`coreutils`, `findutils`, `grep`, `sed`, `awk`, `util-linux`).
- **About 33 GB of free memory for the build.** Go compiles very large files here. With less, the system may stop the build.
- 10 to 15 minutes on a machine with 64 threads; the build used 44 minutes of processor time in all. A small machine needs correspondingly longer.
- About 20 GB of free disk while it builds. About 11 GB stay afterwards: 0.9 GB for the checkout, the rest for the build and Go's cache.
- Go 1.27.1 in the version of the TamaGo project, built from its sources: https://github.com/usbarmory/tamago-go. Another Go is refused: `bin/seed` compares the sources with [seed/goroot.sha256](../seed/goroot.sha256).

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
