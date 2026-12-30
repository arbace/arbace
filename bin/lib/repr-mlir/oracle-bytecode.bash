# bin/repr-mlir oracle judge --bytecode, and the self-test's part on the bundle v2 (queue 633, L6; doc/mlir/ORACLE.md, "The bundle
# v2: bytecode"; doc/mlir/BYTECODE.md §13), sourced by bin/lib/repr-mlir/oracle.bash with its variables (root, oracle_work,
# oracle_stage) and functions. Nothing here runs an mlir-opt but the self-test's stub.
#
#   oracle judge --bytecode [--record] [--self-test] [--only RE]   the record's bytecode runs (bd, b5, b0, read back as rd, r5, r0) judged by
#       arbace.mlir.oracle-bytecode in a process a thousand cases of the record (at most ORACLE_BC_SHARDS, default 8, one after
#       another; REPR_MLIR_THREADS threads each, default 4): rows into
#       .tmp/mlir-oracle/judge-bytecode/, then the judgment against test/mlir/oracle-bytecode-results.edn (--record writes it),
#       classes test/mlir/divergences-oracle-bytecode.edn, controls test/mlir/controls-oracle-bytecode.edn; exit 3 when no
#       record with bytecode runs is unpacked (the user's run is pending); --only: the cases whose manifest id RE finds, held to
#       their rows of the record alone (no --record)
#   oracle_selftest_bytecode [--full]   the self-test's bytecode part (oracle selftest calls it after its run.sh part): run.sh of
#       the bundle v2 under busybox sh with a stub mlir-opt that emits our own writer's bytes (the manifest's first 200 cases,
#       Arbace's 16 samples and the controls' cases, run.sh's --cases; all 7,523 with --full), the 23.0 version refused, a timeout, the resume,
#       --text-only, ingest and judge --bytecode --record with its controls, a changed byte caught, a changed row of the record
#       reported by the plain judge (L9: rows held to the record byte for byte). SELF-TEST everywhere. Then,
#       when the pinned record is unpacked (.tmp/mlir-oracle/results), the real record's path (not --self-test: the pin's check,
#       the work directory, the rows, the judgment against test/mlir/oracle-bytecode-results.edn) on Arbace's samples, --only
#       '^samples/' (L9: line 37's `[ -n "$self" ] && ...` had exited this path under set -e; the coordinator's fix).
. "${BASH_SOURCE[0]%/*}/../root-guard.bash" && arbace_root_guard || return 1 # queue 638: refuses a $root that is not the checkout
oracle_bc_shards=${ORACLE_BC_SHARDS:-8}
oracle_bc_tool() { ARBACE_ROOT=$root arbace_tool -m arbace.mlir.oracle-bytecode "$@"; }

oracle_judge_bytecode() {
  local self= rec= only= a dir out work k rows=()
  while [ $# -gt 0 ]; do
    case $1 in --bytecode) ;; --self-test) self=1 ;; --record) rec=1 ;; --only) only=${2:?--only RE}; shift ;; *) oracle_usage ;; esac
    shift
  done
  if [ -n "$only" ] && [ -n "$rec" ]; then
    echo "repr-mlir oracle judge --bytecode: --record with --only would write a part of the record" >&2; return 1
  fi
  if [ -n "$self" ]; then
    dir=$oracle_work/selftest-bytecode/results; out=$oracle_work/selftest-bytecode/oracle-bytecode-results.edn
  else
    dir=$oracle_work/results; out=$root/test/mlir/oracle-bytecode-results.edn
  fi
  if [ ! -f "$dir/env.txt" ]; then
    echo "repr-mlir oracle judge --bytecode: no oracle record yet ($dir): the user's run is pending; nothing to judge (exit 3)" >&2; return 3
  fi
  if ! grep -Eq '^runs: (.* )?bd( |$)' "$dir/env.txt"; then
    echo "repr-mlir oracle judge --bytecode: the record has no bytecode runs (a bundle v1 or a --text-only run); nothing to judge (exit 3)" >&2; return 3
  fi
  if [ -z "$self" ]; then
    [ -f "$root/test/mlir/oracle-pin.edn" ] || { echo "repr-mlir oracle judge --bytecode: no test/mlir/oracle-pin.edn" >&2; return 1; }
    grep -q "\"$(cat "$dir/.pin-sha")\"" "$root/test/mlir/oracle-pin.edn" || { echo "repr-mlir oracle judge --bytecode: the unpacked results are not the pinned ones" >&2; return 1; }
  fi
  [ -f "$oracle_stage/manifest.tsv" ] || { echo "repr-mlir oracle judge --bytecode: no staged bundle (oracle pack first)" >&2; return 1; }
  work=$oracle_work/judge-bytecode${self:+-selftest}
  rm -rf "${work:?}"; mkdir -p "$work"
  # a process a thousand cases of the record or so (its `cases:`, the manifest's first), at most ORACLE_BC_SHARDS
  local n; n=$(sed -n 's/^cases: //p' "$dir/env.txt" | sed -n 1p); n=$(( (n + 999) / 1000 )); [ "$n" -gt "$oracle_bc_shards" ] && n=$oracle_bc_shards
  for k in $(seq 0 $((n - 1))); do
    oracle_bc_tool rows "$oracle_stage" "$dir" "$work/rows-$k.edn" --shard "$k/$n" --threads "${REPR_MLIR_THREADS:-4}" ${only:+--only "$only"} || return 1
    rows+=("$work/rows-$k.edn")
  done
  oracle_bc_tool judge "$oracle_stage" "$dir" "$root/test/mlir/divergences-oracle-bytecode.edn" "$root/test/mlir/controls-oracle-bytecode.edn" \
    "$out" "${rows[@]}" ${self:+--self-test} ${rec:+--record} ${only:+--only "$only"}
}

oracle_selftest_bytecode() {
  local full= st=$oracle_work/selftest-bytecode lim k tc args=() first rr b n stale_rc
  [ "${1:-}" = --full ] && full=1
  [ -d "$oracle_work/bundle-v2/mlir-oracle" ] || { echo "repr-mlir oracle selftest: the bundle v2 is not staged (oracle pack first)" >&2; return 1; }
  rm -rf "${st:?}"; mkdir -p "$st/stub" "$st/data"
  # the cases: every one with --full, else the manifest's first 200, Arbace's 16 samples and every case the controls name (L8: the
  # :stock-reason control's, a test op's custom form and a parser's rejection)
  lim=200; [ -n "$full" ] && lim=0
  if [ "$lim" != 0 ]; then
    { tail -n +2 "$oracle_stage/manifest.tsv" | sed -n "1,${lim}p" | cut -f1; tail -n +2 "$oracle_stage/manifest.tsv" | cut -f1 | grep '^samples/'
      grep -o ':\(subject\|reference\) "[^"]*"' "$root/test/mlir/controls-oracle-bytecode.edn" | sed 's/^[^"]*"\(.*\)"$/\1/'; } | awk '!seen[$0]++' > "$st/cases.txt"
    args=(--cases "$st/cases.txt")
  fi
  echo "== oracle selftest, the bytecode part (L6; SELF-TEST, not an oracle record): the bundle v2's run.sh, a stub emitting our own writer's bytes"
  # a. the stub's data: the synthetic text prints (our generic print renamed) and our writer's bytes at each version, the producer
  #    the stub's version's
  n=1; [ "$lim" = 0 ] && n=$oracle_bc_shards
  for k in $(seq 0 $((n - 1))); do
    oracle_bc_tool prep "$oracle_stage" "$st/data" MLIR23.1.7 "${args[@]}" --shard "$k/$n" --threads "${REPR_MLIR_THREADS:-4}" || return 1
  done
  # the run that sleeps past the limit: a case's version-5 bytecode run (its rc must be `timeout`, its read-back skipped)
  tc=$(cd "$st/data" && ls | grep '\.b5\.mlirbc$' | LC_ALL=C sort | sed -n 3p | sed 's/\.mlirbc$//')
  echo "$tc" > "$st/data/timeout-run"
  cat > "$st/stub/mlir-opt" <<'STUB'
#!/bin/sh
# SELF-TEST stub of mlir-opt for the bundle v2 (bin/repr-mlir oracle selftest; NOT mlir-opt): a version line; a text run prints
# the case's synthetic print (our own generic print, renamed); an --emit-bytecode run prints our own writer's bytes of the case
# at the version asked; a bytecode input (a results file cNNNNN.bX.out) prints our reader's read of those bytes, generic (L11:
# the stub data's cNNNNN.bX.back.*), else the case's synthetic print (a lossless round trip).
d=$MLIR_ORACLE_STUB_DATA; emit= ver=d gen= f=
for a in "$@"; do
  case $a in
    --version) echo "MLIR (http://mlir.llvm.org/):"; echo "  LLVM version ${MLIR_ORACLE_STUB_VERSION:-23.1.7}"; exit 0 ;;
    --emit-bytecode) emit=1 ;;
    --emit-bytecode-version=*) ver=${a#--emit-bytecode-version=} ;;
    --mlir-print-op-generic) gen=1 ;;
    -*) ;;
    *) f=$a ;;
  esac
done
b=${f##*/}; c=${b%%.*}
case $b in
  *.mlir)
    if [ -n "$emit" ]; then
      [ "$c.b$ver" = "$(cat "$d/timeout-run")" ] && sleep 5
      if [ -f "$d/$c.b$ver.mlirbc" ]; then cat "$d/$c.b$ver.mlirbc"; exit 0; fi
      if [ -f "$d/$c.b$ver.err" ]; then cat "$d/$c.b$ver.err" >&2; else echo "error: SELFTEST: no synthetic bytecode" >&2; fi
      exit 1
    fi
    m=c; [ -n "$gen" ] && m=g
    cat "$d/$c.$m.out"; cat "$d/$c.$m.err" >&2; exit "$(cat "$d/$c.$m.rc")" ;;
  *) m=${b#*.}; m=${m%%.*}
     if [ -f "$d/$c.$m.back.rc" ]; then cat "$d/$c.$m.back.out"; cat "$d/$c.$m.back.err" >&2; exit "$(cat "$d/$c.$m.back.rc")"; fi
     cat "$d/$c.g.out"; exit 0 ;;
esac
STUB
  chmod +x "$st/stub/mlir-opt"
  cp -r "$oracle_work/bundle-v2/mlir-oracle" "$st/run"
  # b. a version other than 23.1.x refused
  if ( cd "$st/run" && MLIR_OPT=$st/stub/mlir-opt MLIR_ORACLE_STUB_VERSION=23.0.4 busybox sh ./run.sh --limit 5 ) > "$st/refused.txt" 2>&1; then
    echo "FAIL: run.sh ran mlir-opt 23.0.4"; return 1
  fi
  grep -q "not 23.1.x" "$st/refused.txt" || { echo "FAIL: run.sh's refusal of 23.0.4 says: $(head -1 "$st/refused.txt")"; return 1; }
  echo "check: run.sh refuses mlir-opt 23.0.4, as it must"
  # c. the run, timed (the harness's own cost: the stub is a shell script)
  ( cd "$st/run" && MLIR_OPT=$st/stub/mlir-opt MLIR_ORACLE_STUB_DATA=$st/data MLIR_ORACLE_KIND=selftest MLIR_ORACLE_TIMEOUT=2 \
      /usr/bin/time -v busybox sh ./run.sh -j 4 "${args[@]}" 2> "$st/time.txt" | grep -v ' done$' | tail -4 )
  grep -E 'Elapsed|Maximum resident' "$st/time.txt" | sed 's/^[ \t]*/  harness: /'
  rr=$st/run/mlir-oracle-results
  [ "$(cat "$rr/$tc.rc")" = timeout ] && grep -q '^skipped' "$rr/${tc%.b5}.r5.rc" \
    || { echo "FAIL: $tc's rc is '$(cat "$rr/$tc.rc")', its read-back's '$(cat "$rr/${tc%.b5}.r5.rc")'"; return 1; }
  echo "check: $tc slept past the 2 s limit: its rc is 'timeout' and its read-back skipped, as they must"
  echo "  results: $(du -sk "$rr" | cut -f1) KiB in $(ls "$rr" | wc -l) files, packed $(stat -c %s "$st/run/mlir-oracle-results.tar.xz") bytes; bytecode $(find "$rr" -name '*.b[d50].out' -print0 | xargs -0 cat | wc -c) bytes in $(find "$rr" -name '*.b[d50].out' -size +0 | wc -l) files"
  # d. the resume: three cases' version-0 runs removed, run.sh again: those run again, the rest kept, the same sums
  grep -v ' env\.txt$' "$rr/SHA256SUMS" > "$st/sums-first"
  first=$(ls "$rr" | grep '\.b0\.rc$' | LC_ALL=C sort | sed -n 1,3p | sed 's/\.b0\.rc$//')
  for k in $first; do rm -f "$rr/$k.b0.rc" "$rr/$k.r0.rc" "$rr/$k.b0.out" "$rr/$k.r0.out"; done
  ( cd "$st/run" && MLIR_OPT=$st/stub/mlir-opt MLIR_ORACLE_STUB_DATA=$st/data MLIR_ORACLE_KIND=selftest MLIR_ORACLE_TIMEOUT=2 \
      busybox sh ./run.sh -j 4 "${args[@]}" > "$st/resume.txt" 2>&1 )
  grep -v ' env\.txt$' "$rr/SHA256SUMS" | cmp -s - "$st/sums-first" || { echo "FAIL: the resumed run's results differ from the first's"; return 1; }
  echo "check: resumed ($(echo $first)'s version-0 runs removed and made again): the same results, as they must be"
  # e. --text-only: v1's runs alone
  mkdir -p "$st/textonly"; cp -r "$oracle_work/bundle-v2/mlir-oracle" "$st/textonly/run"
  ( cd "$st/textonly/run" && MLIR_OPT=$st/stub/mlir-opt MLIR_ORACLE_STUB_DATA=$st/data MLIR_ORACLE_KIND=selftest busybox sh ./run.sh --text-only --limit 20 > /dev/null 2>&1 )
  grep -qx 'runs: g c' "$st/textonly/run/mlir-oracle-results/env.txt" && [ "$(ls "$st/textonly/run/mlir-oracle-results" | grep -c '\.rc$')" = 40 ] \
    || { echo "FAIL: --text-only did not make v1's 40 runs alone"; return 1; }
  echo "check: --text-only makes v1's runs alone (20 cases, 40 runs, runs: g c)"
  # f. ingest and judge
  oracle_selftest_root=$st oracle_ingest --self-test "$st/run/mlir-oracle-results.tar.xz" || return 1
  oracle_judge_bytecode --self-test --record || return 1
  # g. one byte of a judged file changed in the unpacked record: its row must fail
  k=$(grep -m1 '^\["bc-default/samples/oracle-samples.mlir#1" :pass' "$st/oracle-bytecode-results.edn" >/dev/null && \
      awk -F'\t' '$1 == "samples/oracle-samples.mlir#1" {print $2}' "$oracle_stage/manifest.tsv" | sed 's|cases/||; s|\.mlir$||')
  if [ -n "$k" ] && [ -f "$st/results/$k.bd.out" ]; then
    cp "$st/results/$k.bd.out" "$st/flip.bak"
    b=$(od -An -tu1 -j40 -N1 "$st/results/$k.bd.out" | tr -d ' ')
    printf "\\$(printf '%03o' $(( (b + 1) % 256 )))" | dd of="$st/results/$k.bd.out" bs=1 seek=40 conv=notrunc status=none
    oracle_bc_tool rows "$oracle_stage" "$st/results" "$st/flip-rows.edn" --only '^samples/oracle-samples\.mlir#1$' > /dev/null || return 1
    cp "$st/flip.bak" "$st/results/$k.bd.out"
    grep -q '^\["bc-default/samples/oracle-samples.mlir#1" :fail "write: bytes differ at 40 ' "$st/flip-rows.edn" \
      || { echo "FAIL: a changed byte at 40 of $k.bd.out was not caught: $(grep bc-default "$st/flip-rows.edn")"; return 1; }
    echo "check: one byte (40) of the record's $k.bd.out changed: its row fails, as it must ($(grep -o 'write: bytes differ at [^;"]*' "$st/flip-rows.edn" | head -1))"
  else
    echo "FAIL: samples/oracle-samples.mlir#1 does not pass at bc-default in the self-test"; return 1
  fi
  # g2. (L9) a row of the record changed (its reason): the plain judge must report it (rows held to the record byte for byte)
  cp "$st/oracle-bytecode-results.edn" "$st/record.bak"
  sed -i 's|^\["bc-default/samples/oracle-samples.mlir#1" :pass ""\]$|["bc-default/samples/oracle-samples.mlir#1" :pass "stale"]|' "$st/oracle-bytecode-results.edn"
  oracle_judge_bytecode --bytecode --self-test --only '^samples/oracle-samples\.mlir#1$' > "$st/stale.txt" 2>&1 && stale_rc=0 || stale_rc=$?
  cp "$st/record.bak" "$st/oracle-bytecode-results.edn"
  if [ "$stale_rc" -ne 0 ] && grep -q '^FAIL: differs from the record: bc-default/samples/oracle-samples.mlir#1: ' "$st/stale.txt"; then
    echo "check: a row of the record changed (bc-default/samples/oracle-samples.mlir#1's reason): the plain judge reports it, as it must"
  else
    echo "FAIL: a changed row of the record was not reported: $(tail -2 "$st/stale.txt")"; return 1
  fi
  # h. the real record's path (not the self-test's) on Arbace's samples, when the pinned record is unpacked
  if [ -f "$oracle_work/results/env.txt" ] && grep -q '^kind: oracle' "$oracle_work/results/env.txt"; then
    oracle_judge_bytecode --bytecode --only '^samples/' > "$st/real-path.txt" 2>&1 \
      || { echo "FAIL: oracle judge --bytecode --only '^samples/' on the pinned record:"; tail -5 "$st/real-path.txt"; return 1; }
    grep -q '^oracle judge --bytecode: ok$' "$st/real-path.txt" \
      || { echo "FAIL: the real record's path did not judge: $(tail -1 "$st/real-path.txt")"; return 1; }
    echo "check: the real record's path (oracle judge --bytecode --only '^samples/', the pinned record): $(grep -o 'bc-default: [^,]*' "$st/real-path.txt" | head -1), ok, as it must"
  else
    echo "note: no pinned oracle record unpacked ($oracle_work/results): the real record's path is not run"
  fi
}
