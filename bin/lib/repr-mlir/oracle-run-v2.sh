#!/bin/sh
# Queue 633 tracks G and L (L6): Arbace's MLIR oracle run, bundle v2, for macOS (stock tools: sh, perl, tar, shasum; no GNU
# timeout, no bash needed). Runs Homebrew's mlir-opt 23.1.x over every case of this bundle: v1's two prints, generic and
# canonical; then, for each case mlir-opt parses, its bytecode at the default version and at versions 5 and 0, each file read
# back by mlir-opt to its generic print. Then it packs the results.
#
#   ./run.sh [-j JOBS] [-t SECONDS] [--limit N] [--cases FILE] [--force] [--text-only]
#     -j JOBS      cases at once (default 4; MLIR_ORACLE_JOBS)
#     -t SECONDS   a run's time limit (default 60; MLIR_ORACLE_TIMEOUT)
#     --limit N    only the first N cases (a trial)
#     --cases FILE only the cases FILE lists, a manifest id a line (the self-test's: a record of those cases; not with --force)
#     --force      run again the cases that have results (default: resume, skip them); accept a version other than 23.1.x
#     --text-only  v1's runs alone (generic and canonical), no bytecode
#   MLIR_OPT=/path/to/mlir-opt  (default: $(brew --prefix llvm)/bin/mlir-opt, else mlir-opt on PATH)
#   MLIR_ORACLE_KIND=oracle|selftest  (a stub mlir-opt in a self-test sets selftest; the user never sets it)
#
# Each run's stdout, stderr and exit status go to mlir-oracle-results/cNNNNN.MODE.{out,err,rc}, the .rc last (a run with one is
# complete: a rerun resumes). MODE g: --mlir-print-op-generic; c: the canonical print (v1's two, as v1 runs them); bd, b5, b0:
# --emit-bytecode at the default version, at 5 and at 0 (the .out is the bytecode), run from this directory on the relative
# path cases/cNNNNN.mlir, which is the name the bytecode's locations carry; rd, r5, r0: mlir-opt reading that bytecode back,
# --mlir-print-op-generic. A bytecode run of a case whose generic run failed, and a read-back of a bytecode run that failed,
# record the exit status `skipped` (no run).
set -u
here=$(cd "$(dirname "$0")" && pwd)
out=$here/mlir-oracle-results

# one run: run1 MODE ARGS... (from the current directory), its files in $out/$base.MODE.*, the .rc last
run1() {
  mode=$1; shift
  if [ -f "$out/$base.$mode.rc" ] && [ -z "${MLIR_ORACLE_FORCE_RERUN:-}" ]; then return 0; fi
  limit=${MLIR_ORACLE_TIMEOUT:-60}
  if [ -z "${MLIR_ORACLE_SHELL_TIMEOUT:-}" ] && command -v perl >/dev/null 2>&1; then
    perl -e 'alarm shift; exec @ARGV or exit 127' "$limit" "$MLIR_OPT" "$@" > "$out/$base.$mode.out" 2> "$out/$base.$mode.err"
    rc=$?
    [ $rc -eq 142 ] && rc=timeout
  else
    "$MLIR_OPT" "$@" > "$out/$base.$mode.out" 2> "$out/$base.$mode.err" &
    pid=$!
    ( sleep "$limit"; kill -9 $pid 2>/dev/null ) >/dev/null 2>&1 &
    wd=$!
    { wait $pid; } 2>/dev/null; rc=$?
    kill $wd 2>/dev/null
    [ $rc -eq 137 ] && rc=timeout
  fi
  echo "$rc" > "$out/$base.$mode.rc"
}

# a run not made: skip1 MODE WHY
skip1() {
  if [ -f "$out/$base.$1.rc" ] && [ -z "${MLIR_ORACLE_FORCE_RERUN:-}" ]; then return 0; fi
  : > "$out/$base.$1.out"; echo "$2" > "$out/$base.$1.err"; echo skipped > "$out/$base.$1.rc"
}

if [ "${1:-}" = "--one" ]; then
  # internal: run.sh --one CASEFILE FLAGS : the runs of one case
  case_file=$2; flags=$3
  base=$(basename "$case_file" .mlir)
  extra=
  if [ "$flags" != "-" ]; then
    oldifs=$IFS; IFS=,
    for f in $flags; do extra="$extra --$f"; done
    IFS=$oldifs
  fi
  # shellcheck disable=SC2086
  run1 g $extra --mlir-print-op-generic "$here/$case_file"
  # shellcheck disable=SC2086
  run1 c $extra "$here/$case_file"
  if [ -n "${MLIR_ORACLE_BC_VERSIONS:-}" ]; then
    grc=$(cat "$out/$base.g.rc")
    cd "$here" || exit 1
    for v in $MLIR_ORACLE_BC_VERSIONS; do
      if [ "$grc" != 0 ]; then
        skip1 "b$v" "skipped: the generic run (g) exited $grc"
        skip1 "r$v" "skipped: the generic run (g) exited $grc"
        continue
      fi
      if [ "$v" = d ]; then vf=; else vf=--emit-bytecode-version=$v; fi
      # shellcheck disable=SC2086
      run1 "b$v" $extra --emit-bytecode $vf "$case_file"
      brc=$(cat "$out/$base.b$v.rc")
      if [ "$brc" = 0 ]; then
        # shellcheck disable=SC2086
        run1 "r$v" $extra --mlir-print-op-generic "$out/$base.b$v.out"
      else
        skip1 "r$v" "skipped: the bytecode run (b$v) exited $brc"
      fi
    done
  fi
  case $base in *000|*500) echo "run.sh: $base done" ;; esac
  exit 0
fi

jobs=${MLIR_ORACLE_JOBS:-4}; limit=${MLIR_ORACLE_TIMEOUT:-60}; max=0; force=; textonly=; only=
while [ $# -gt 0 ]; do
  case $1 in
    -j) jobs=$2; shift 2 ;;
    -t) limit=$2; shift 2 ;;
    --limit) max=$2; shift 2 ;;
    --cases) only=$(cd "$(dirname "$2")" && pwd)/$(basename "$2"); [ -f "$only" ] || { echo "run.sh: no file $2" >&2; exit 2; }; shift 2 ;;
    --force) force=1; shift ;;
    --text-only) textonly=1; shift ;;
    *) echo "run.sh: unknown argument $1" >&2; exit 2 ;;
  esac
done

[ -n "$only" ] && [ -n "$force" ] && { echo "run.sh: --cases with --force would remove the other cases' results; run in a fresh copy" >&2; exit 2; }
if [ -z "${MLIR_OPT:-}" ]; then
  if command -v brew >/dev/null 2>&1 && [ -x "$(brew --prefix llvm 2>/dev/null)/bin/mlir-opt" ]; then
    MLIR_OPT=$(brew --prefix llvm)/bin/mlir-opt
  else
    MLIR_OPT=$(command -v mlir-opt || true)
  fi
fi
[ -n "$MLIR_OPT" ] && [ -x "$MLIR_OPT" ] || { echo "run.sh: no mlir-opt: set MLIR_OPT, or brew install llvm" >&2; exit 1; }
export MLIR_OPT
version=$("$MLIR_OPT" --version 2>&1) || true
vline=$(printf '%s\n' "$version" | grep -i 'version' | head -1 | sed 's/^ *//')
case $vline in
  *"version 23.1."*) ;;
  *) if [ -z "$force" ]; then echo "run.sh: mlir-opt's version is '$vline', not 23.1.x (the pin is 23.1.5, this run is meant for 23.1.7); --force to run anyway" >&2; exit 1; fi ;;
esac

if [ -n "$textonly" ]; then MLIR_ORACLE_BC_VERSIONS=; runs="g c"; else MLIR_ORACLE_BC_VERSIONS="d 5 0"; runs="g c bd rd b5 r5 b0 r0"; fi
export MLIR_ORACLE_BC_VERSIONS
if command -v shasum >/dev/null 2>&1; then shacmd="shasum -a 256"; else shacmd=sha256sum; fi
sha() { $shacmd "$@"; }
mkdir -p "$out"
export MLIR_ORACLE_TIMEOUT=$limit
[ -n "$force" ] && { find "$out" -type f -exec rm -f {} + ; MLIR_ORACLE_FORCE_RERUN=1; export MLIR_ORACLE_FORCE_RERUN; }
rm -f "$out/SHA256SUMS"
msha=$(sha "$here/manifest.tsv" | cut -d' ' -f1)
rsha=$(sha "$here/run.sh" | cut -d' ' -f1)
# the case list: CASEFILE FLAGS per line, the manifest's order
caselist() {
  if [ -n "$only" ]; then awk -F'\t' 'NR == FNR { want[$0] = 1; next } FNR > 1 && ($1 in want) { print $2 " " $6 }' "$only" "$here/manifest.tsv"
  else tail -n +2 "$here/manifest.tsv" | cut -f2,6 | tr '\t' ' '; fi | { if [ "$max" -gt 0 ]; then head -n "$max"; else cat; fi; }
}
total=$(caselist | wc -l | tr -d ' ')
start=$(date +%s)
{
  echo "kind: ${MLIR_ORACLE_KIND:-oracle}"
  echo "bundle: v2"
  echo "runs: $runs"
  echo "mlir-opt-version: $vline"
  echo "mlir-opt-path: $MLIR_OPT"
  echo "bundle-manifest-sha256: $msha"
  echo "run-sh-sha256: $rsha"
  echo "cases: $total"
  echo "jobs: $jobs"
  echo "timeout-seconds: $limit"
  echo "host: $(uname -srm)"
  echo "started-utc: $(date -u +%Y-%m-%dT%H:%M:%SZ)"
  echo "--- mlir-opt --version"
  printf '%s\n' "$version"
} > "$out/env.txt"

echo "run.sh: $total cases, runs $runs ($jobs at a time, $limit s limit), $MLIR_OPT ($vline)"
# xargs -P is in macOS's and busybox's xargs
caselist | xargs -n 2 -P "$jobs" sh "$here/run.sh" --one
echo "finished-utc: $(date -u +%Y-%m-%dT%H:%M:%SZ)" >> "$out/env.txt"
echo "elapsed-seconds: $(($(date +%s) - start))" >> "$out/env.txt"
echo "run.sh: runs done in $(($(date +%s) - start)) s; checksumming and packing"

( cd "$out" && find . -type f | sed 's|^\./||' | LC_ALL=C sort | xargs -n 400 $shacmd > ../sums.tmp ) && mv "$here/sums.tmp" "$out/SHA256SUMS"
rm -f "$here/mlir-oracle-results.tar.xz" "$here/mlir-oracle-results.tar.gz"
if ( cd "$here" && tar -cJf mlir-oracle-results.tar.xz mlir-oracle-results ) 2>/dev/null; then pack=mlir-oracle-results.tar.xz
else ( cd "$here" && tar -czf mlir-oracle-results.tar.gz mlir-oracle-results ); pack=mlir-oracle-results.tar.gz; fi
echo "run.sh: done. Send back: $here/$pack"
sha "$here/$pack"
