Arbace's MLIR oracle run (queue 633, track G; doc/mlir/ORACLE.md in the repository)
==================================================================================

What this is: Arbace reads MLIR's text. To judge its reader against the real thing, each of 7,507 test sections of
mlir/test (LLVM 23.1.5's sources) is given to Homebrew's mlir-opt, which parses it and prints it back, twice: generic
(--mlir-print-op-generic) and canonical. Nothing is changed or installed: mlir-opt only reads each case file.

On the Mac (any macOS; Apple silicon; Homebrew's llvm 23.1.7, `brew install llvm`):

    tar xf mlir-oracle-bundle.tar.xz
    cd mlir-oracle
    ./run.sh

One command. It finds mlir-opt ($MLIR_OPT, else `brew --prefix llvm`/bin/mlir-opt), refuses a version other than 23.1.x,
runs the 7,507 cases twice each (15,014 runs, 4 at once, 60 s limit each), and packs the results. If it is interrupted,
run it again: it resumes. Options: -j JOBS, -t SECONDS, --limit N (a trial of N cases: `./run.sh --limit 20`).

Expected time: unmeasured on a Mac. The script's own overhead was measured with a stub (see doc/mlir/ORACLE.md); mlir-opt's
start is the unknown: at 0.05 to 0.3 s a run and 4 at once, 15 minutes to an hour; use -j 8 on an M2 Max to halve it.

Result: mlir-oracle-results.tar.xz in this directory (and its SHA-256, printed at the end). Send it back (copy it to the
repository's machine, `bin/repr-mlir oracle ingest mlir-oracle-results.tar.xz`). Its size is a few MB.
Cases that mlir-opt rejects (some sections are invalid on purpose) print errors into their own .err files: that is data.
