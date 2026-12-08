Arbace's MLIR oracle run, bundle v2 (queue 633, tracks G and L; doc/mlir/ORACLE.md in the repository)
=====================================================================================================

What this is: Arbace reads and writes MLIR, as text and as bytecode. To judge it against the real thing, each of 7,507 test
sections of mlir/test (LLVM 23.1.5's sources), and 16 of Arbace's own samples, is given to Homebrew's mlir-opt, which parses it
and prints it back twice, generic (--mlir-print-op-generic) and canonical (as bundle v1 does); then, for each section it parses,
writes it as bytecode at the default version and at versions 5 and 0 (--emit-bytecode, --emit-bytecode-version=N), and reads
each bytecode file back to its generic print. Nothing is changed or installed: mlir-opt only reads the case files and writes
into mlir-oracle-results/.

On the Mac (any macOS; Apple silicon; Homebrew's llvm 23.1.7, `brew install llvm`):

    tar xf mlir-oracle-bundle-v2.tar.xz
    cd mlir-oracle
    ./run.sh -j 8

One command. It finds mlir-opt ($MLIR_OPT, else `brew --prefix llvm`/bin/mlir-opt), refuses a version other than 23.1.x,
runs 2 text runs for each of the 7,523 cases (15,046, bundle v1's) and 6 bytecode runs for each case mlir-opt parses (about
5,100 to 7,100 of them: 30,500 to 42,600 more; 45,600 to 57,700 runs in all, 60 s limit each), and packs the results. If it is
interrupted, run it again: it resumes. Options: -j JOBS (default 4), -t SECONDS, --limit N (a trial of N cases:
`./run.sh --limit 20`), --text-only (bundle v1's runs alone).

Expected time: unmeasured on a Mac, about three and a half times bundle v1's. The script's own overhead was measured with a
stub (doc/mlir/ORACLE.md); mlir-opt's start is the unknown: at 0.05 to 0.3 s a run, 10 minutes to an hour at the default -j 4,
5 to 30 minutes at -j 8 on an M2 Max. `./run.sh --limit 20` first gives the measure (it prints its time); `./run.sh -j 8` then
resumes from those 20.

Result: mlir-oracle-results.tar.xz in this directory (and its SHA-256, printed at the end). Send it back (copy it to the
repository's machine, `bin/repr-mlir oracle ingest mlir-oracle-results.tar.xz`). Its size is about 10 MB (9.5 MB in the
self-test, Arbace's own text and bytes in mlir-opt's place; about 500 MB unpacked in this directory while it runs).
Cases that mlir-opt rejects (some sections are invalid on purpose) print errors into their own .err files: that is data; their
bytecode runs are skipped.
