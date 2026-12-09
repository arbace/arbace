# alliin

Three modules, built the way the JDK builds its own. `alliin.decompiler` reads
`.class` files and reconstructs source -- `.java` for javac's output, `.clj` for
Clojure's; `alliin.recompiler` compiles the Java back; `alliin.cloiure` compiles
and runs the Clojure. The first is a reduced derivative of
[Vineflower](https://github.com/Vineflower/vineflower), the second the JDK's own
`jdk.compiler`, the third Clojure 1.13.0 -- all under the project's prefix
rather than the platform's. The runtime image carries them as `bin/javad`,
`bin/javar` and `bin/cloiure`. All three require `java.base` and nothing else.

Alliin is what garlic keeps in its cells and alliinase turns into the smell
when the clove is cut -- an odorless precursor and the enzyme that inverts it,
which is the shape of the thing being built here.

```
make            the three exploded modules in build/modules
make images     and a jlink runtime image with three native launchers
make test       the round-trips
make corpus     the same, plus the four corpus sweeps and the corpus round-trip
make clean
```

```
java -p build/modules -m alliin.decompiler/decompiler.main.decompiler.ConsoleDecompiler -g -s some.jar out
```

## The property this project is built around

The sources under `src/` are the decompiler's own output. A round decompiles the
exploded modules and compiles the result **with the previous round's own
recompiler**, then compares class files and sources bytewise: round N's compiler
builds round N+1. The class files are the ground truth on both sides and the
source between them is not, which is what lets the language drift -- nothing
requires it to stay the platform's Java, only that the two agree.

**All three modules are at that fixpoint.** Every class file the project
produces is reproduced byte for byte from source the decompiler itself emitted:

```
RESULT round 1 alliin.cloiure java half: class=812  differing=0  source=183 differing=0
RESULT round 1 alliin.cloiure clj  half: class=2718 differing=0  source=45  differing=45
RESULT round 1: total=2155 differing_class=0 differing_java=0
```

The 2718 are what Clojure's AOT compiler emits for the 45 `.clj` files of the
standard library -- every one of them reconstructed from bytecode alone and
recompiled to the identical bytes. The 45 sources differ only in the comments
and licence headers, which no class file records.

`alliin.recompiler` is also the same compiler as the `javac` it came from --
compile the same sources with each and every class file is identical, 12829 of
12829 across the three modules here and nine JDK modules including `java.base`.

The stronger question is asked of a corpus of nine JDK modules, 9862 classes:
decompile them, compile the result back, and compare the class files against a
build of the originals. **All 9862 reproduce the same code, and 9499 of them are
byte-identical**, constant pool and all.

## Layout

| | |
| --- | --- |
| `src/alliin.decompiler/share/classes/` | the decompiler, 281 `.java`; `main/cloiure/` is the Clojure emitter |
| `src/alliin.recompiler/share/classes/` | the compiler, javac with its packages renamed `recompiler.*`, 472 `.java` |
| `src/alliin.cloiure/share/classes/` | Clojure, renamed `cloiure.*`: 183 `.java` and the 45 `.clj` of the library |
| `make/` | the build, one `javac` over a module source path, and `conf/` |
| `test/` | the verification harness, the corpora and the analysis tools |
| `doc/` | `NOTES.md`, `RULES.md`, `FRONT.md`, `DEAD-ENDS.md` and the per-cause tables |
| `build/` | exploded modules, image, and round-trip rounds |

`CLAUDE.md` at the root is the working contract: what the invariants are, how to
measure, and what has already been tried and refused. `doc/DEAD-ENDS.md` is the
cheapest file here -- it is the expensive part of every past session.

## Licence

Apache-2.0. See `LICENSE`, whose second half is why the sources carry no per-file
header.
