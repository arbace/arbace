#!/bin/sh
# Queue 633 track G: Arbace's MLIR oracle run, for macOS (stock tools: sh, perl, tar, shasum; no GNU timeout, no bash needed).
# Runs Homebrew's mlir-opt 23.1.x over every case of this bundle twice, generic and canonical, and packs the results.
#
#   ./run.sh [-j JOBS] [-t SECONDS] [--limit N] [--force]
#     -j JOBS      cases at once (default 4; MLIR_ORACLE_JOBS)
#     -t SECONDS   a run's time limit (default 60; MLIR_ORACLE_TIMEOUT)
#     --limit N    only the first N cases (a trial)
#     --force      run again the cases that have results (default: resume, skip them); accept a version other than 23.1.x
#   MLIR_OPT=/path/to/mlir-opt  (default: $(brew --prefix llvm)/bin/mlir-opt, else mlir-opt on PATH)
#   MLIR_ORACLE_KIND=oracle|selftest  (a stub mlir-opt in a self-test sets selftest; the user never sets it)
set -u
here=$(cd "$(dirname "$0")" && pwd)

if [ "${1:-}" = "--one" ]; then
  # internal: run.sh --one CASEFILE FLAGS : the two runs of one case
  case_file=$2; flags=$3
  base=$(basename "$case_file" .mlir)
  extra=
  if [ "$flags" != "-" ]; then
    oldifs=$IFS; IFS=,
    for f in $flags; do extra="$extra --$f"; done
    IFS=$oldifs
  fi
  limit=${MLIR_ORACLE_TIMEOUT:-60}
  out=$here/mlir-oracle-results
  for mode in g c; do
    if [ -f "$out/$base.$mode.rc" ] && [ -z "${MLIR_ORACLE_FORCE_RERUN:-}" ]; then continue; fi
    if [ $mode = g ]; then pf=--mlir-print-op-generic; else pf=; fi
    if [ -z "${MLIR_ORACLE_SHELL_TIMEOUT:-}" ] && command -v perl >/dev/null 2>&1; then
      # shellcheck disable=SC2086
      perl -e 'alarm shift; exec @ARGV or exit 127' "$limit" "$MLIR_OPT" $extra $pf "$here/$case_file" > "$out/$base.$mode.out" 2> "$out/$base.$mode.err"
      rc=$?
      [ $rc -eq 142 ] && rc=timeout
    else
      # shellcheck disable=SC2086
      "$MLIR_OPT" $extra $pf "$here/$case_file" > "$out/$base.$mode.out" 2> "$out/$base.$mode.err" &
      pid=$!
      ( sleep "$limit"; kill -9 $pid 2>/dev/null ) >/dev/null 2>&1 &
      wd=$!
      { wait $pid; } 2>/dev/null; rc=$?
      kill $wd 2>/dev/null
      [ $rc -eq 137 ] && rc=timeout
    fi
    # the rc file last: a case with an rc is complete
    echo "$rc" > "$out/$base.$mode.rc"
  done
  exit 0
fi

jobs=${MLIR_ORACLE_JOBS:-4}; limit=${MLIR_ORACLE_TIMEOUT:-60}; max=0; force=
while [ $# -gt 0 ]; do
  case $1 in
    -j) jobs=$2; shift 2 ;;
    -t) limit=$2; shift 2 ;;
    --limit) max=$2; shift 2 ;;
    --force) force=1; shift ;;
    *) echo "run.sh: unknown argument $1" >&2; exit 2 ;;
  esac
done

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

if command -v shasum >/dev/null 2>&1; then shacmd="shasum -a 256"; else shacmd=sha256sum; fi
sha() { $shacmd "$@"; }
mkdir -p "$here/mlir-oracle-results"
export MLIR_ORACLE_TIMEOUT=$limit
[ -n "$force" ] && { find "$here/mlir-oracle-results" -type f -exec rm -f {} + ; MLIR_ORACLE_FORCE_RERUN=1; export MLIR_ORACLE_FORCE_RERUN; }
msha=$(sha "$here/manifest.tsv" | cut -d' ' -f1)
rsha=$(sha "$here/run.sh" | cut -d' ' -f1)
total=$(($(wc -l < "$here/manifest.tsv") - 1))
[ "$max" -gt 0 ] && total=$max
start=$(date +%s)
{
  echo "kind: ${MLIR_ORACLE_KIND:-oracle}"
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
} > "$here/mlir-oracle-results/env.txt"

echo "run.sh: $total cases, 2 runs each, $jobs at a time, $limit s limit, $MLIR_OPT ($vline)"
# the case list: CASEFILE FLAGS per line (xargs -P is in macOS's and busybox's xargs)
tail -n +2 "$here/manifest.tsv" | cut -f2,6 | { if [ "$max" -gt 0 ]; then head -n "$max"; else cat; fi; } |
  tr '\t' ' ' | xargs -n 2 -P "$jobs" sh "$here/run.sh" --one
echo "finished-utc: $(date -u +%Y-%m-%dT%H:%M:%SZ)" >> "$here/mlir-oracle-results/env.txt"
echo "elapsed-seconds: $(($(date +%s) - start))" >> "$here/mlir-oracle-results/env.txt"
echo "run.sh: runs done in $(($(date +%s) - start)) s; checksumming and packing"

( cd "$here/mlir-oracle-results" && rm -f SHA256SUMS && find . -type f | sed 's|^\./||' | LC_ALL=C sort | xargs -n 400 $shacmd > ../sums.tmp ) && mv "$here/sums.tmp" "$here/mlir-oracle-results/SHA256SUMS"
rm -f "$here/mlir-oracle-results.tar.xz" "$here/mlir-oracle-results.tar.gz"
if ( cd "$here" && tar -cJf mlir-oracle-results.tar.xz mlir-oracle-results ) 2>/dev/null; then pack=mlir-oracle-results.tar.xz
else ( cd "$here" && tar -czf mlir-oracle-results.tar.gz mlir-oracle-results ); pack=mlir-oracle-results.tar.gz; fi
echo "run.sh: done. Send back: $here/$pack"
sha "$here/$pack"
