# The eighteen languages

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
because they ask for something that Arbace doesn't mean to have, such as the messages of one compiler, or because they take too long. The numbers are from the records of 2026-12-31 ([test/reap/matrix.edn](../test/reap/matrix.edn)); `bin/reap` prints them, with the reasons.
**A full row does not mean that every program of the language works.** It means that these tests do.

How the forms of each language look, and how it is run and compiled: the table "One language" in [README.md](README.md).
