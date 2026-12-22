# bin/repr-mlir oracle ...: the by-hand oracle (queue 633 track G; doc/mlir/ORACLE.md), sourced by bin/repr-mlir with its variables
# (root, main, mlir_dir) and the arguments after `oracle`. Homebrew's mlir-opt 23.1.7 on the user's Mac is the oracle; nothing
# here runs an mlir-opt except the self-test's stub.
#
#   oracle pack                  the bundles .tmp/mlir-oracle/mlir-oracle-bundle.tar.xz (v1: text runs) and (L6) mlir-oracle-bundle-v2.tar.xz
#                                (v2: v1's runs, then bytecode at the default version, 5 and 0, each read back), deterministic (sorted
#                                names, mtime 0, owner 0; their SHA-256 printed): 7,507 cases (the core tier's sections less
#                                test/mlir/testlib-sections.tsv's 1,836; the count is checked), manifest.tsv, run.sh for macOS, README.txt
#   oracle ingest FILE [--self-test]   FILE (mlir-oracle-results.tar.xz|.tar.gz) checked against the bundle's manifest and its own
#                                SHA256SUMS (every run its env.txt's `runs:` names, v1's g c when none), unpacked into
#                                .tmp/mlir-oracle/results/ and pinned (sha256, version) in test/mlir/oracle-pin.edn; --self-test: into
#                                .tmp/mlir-oracle/selftest/ (oracle_selftest_root), pin beside it, never the oracle's
#   oracle judge [--record] [--self-test]   the record alone (no mlir-opt): each section our reader reads, ML7's generic print
#                                (as mlir-opt FLAGS --mlir-print-op-generic) against mlir-opt's, byte for byte (P4, DECISION 633-P9);
#                                rows against test/mlir/oracle-results.edn, classes test/mlir/divergences-oracle.edn, controls
#                                test/mlir/controls-oracle.edn
#   oracle judge --canonical [--record] [--self-test]   (P3, bin/lib/repr-mlir/oracle-canonical.bash) the canonical prints, mode c:
#                                ML7's print of each case against mlir-opt's, byte for byte; test/mlir/oracle-canonical-results.edn
#   oracle selftest [--full]     the whole chain without a Mac: run.sh under busybox sh with a stub mlir-opt (--limit 200, or all
#                                with --full), then synthetic results of ML7's own prints, ingested and judged, controls.
#                                LABELLED a self-test everywhere: it is not an oracle record
#   oracle judge --bytecode [--record] [--self-test]   (L6, bin/lib/repr-mlir/oracle-bytecode.bash) the bundle v2's bytecode runs:
#                                our writer's bytes against mlir-opt's, our reader of mlir-opt's bytes to the text's forms; rows
#                                test/mlir/oracle-bytecode-results.edn, classes divergences-oracle-bytecode.edn, controls
#                                controls-oracle-bytecode.edn; selftest's bytecode part (L6, after its run.sh part): the bundle v2's
#                                run.sh with a stub that emits our own writer's bytes, ingested, judged --bytecode with its controls
. "${BASH_SOURCE[0]%/*}/../root-guard.bash" && arbace_root_guard || return 1 # queue 638: refuses a $root that is not the checkout
oracle_work=$root/.tmp/mlir-oracle
oracle_stage=$oracle_work/bundle/mlir-oracle
oracle_bundle=$oracle_work/mlir-oracle-bundle.tar.xz
oracle_bundle_v2=$oracle_work/mlir-oracle-bundle-v2.tar.xz
oracle_tool() { arbace_tool -m arbace.mlir.oracle "$@"; }
oracle_sha() { sha256sum "$1" | cut -d' ' -f1; }
. "$root/bin/lib/repr-mlir/oracle-canonical.bash" # P3: judge --canonical, the self-test's mode c

oracle_usage() { sed -n '2,/^oracle_work/p' "$root/bin/lib/repr-mlir/oracle.bash" | sed '$d' | sed 's/^# \{0,1\}//' >&2; exit 2; }

oracle_pack() {
  [ -d "$mlir_dir/test" ] || { echo "repr-mlir oracle: $mlir_dir/test missing (bin/repr-mlir corpus src)" >&2; return 1; }
  rm -rf "${oracle_work:?}/bundle"; mkdir -p "$oracle_stage/cases"
  oracle_tool stage "$root" "$mlir_dir/test" "$oracle_stage" || return 1
  cp "$root/bin/lib/repr-mlir/oracle-run.sh" "$oracle_stage/run.sh"; chmod 755 "$oracle_stage/run.sh"
  cp "$root/bin/lib/repr-mlir/oracle-README.txt" "$oracle_stage/README.txt"
  local ms; ms=$(oracle_sha "$oracle_stage/manifest.tsv")
  printf 'Arbace MLIR oracle bundle\nsources: llvm-project-23.1.5.src.tar.xz (SHA-256 fb50b1eac93ddeb3aa8dab4cfe324dff74f4a9c2bdee6160c9e36188f8d06a6e), mlir/test\nmanifest-sha256: %s\nrepository: bin/repr-mlir oracle pack, doc/mlir/ORACLE.md\n' "$ms" > "$oracle_stage/VERSION"
  ( cd "$oracle_work/bundle" && LC_ALL=C tar --sort=name --format=gnu --mtime=@0 --owner=0 --group=0 --numeric-owner -cf - mlir-oracle | xz -9e -T1 > "$oracle_bundle" )
  echo "repr-mlir oracle pack: $oracle_bundle ($(stat -c %s "$oracle_bundle") bytes), $(($(wc -l < "$oracle_stage/manifest.tsv") - 1)) cases, manifest SHA-256 $ms"
  echo "SHA-256 $(oracle_sha "$oracle_bundle")"
  # the bundle v2 (L6): the same cases and manifest, v2's run.sh and README, VERSION naming it
  local st2=$oracle_work/bundle-v2/mlir-oracle
  rm -rf "${oracle_work:?}/bundle-v2"; mkdir -p "$st2"
  cp -al "$oracle_stage/cases" "$st2/cases"; cp "$oracle_stage/manifest.tsv" "$st2/manifest.tsv"
  cp "$root/bin/lib/repr-mlir/oracle-run-v2.sh" "$st2/run.sh"; chmod 755 "$st2/run.sh"
  cp "$root/bin/lib/repr-mlir/oracle-README-v2.txt" "$st2/README.txt"
  { cat "$oracle_stage/VERSION"; echo "bundle: v2 (v1's text runs, then --emit-bytecode at the default version, 5 and 0, each read back)"; } > "$st2/VERSION"
  ( cd "$oracle_work/bundle-v2" && LC_ALL=C tar --sort=name --format=gnu --mtime=@0 --owner=0 --group=0 --numeric-owner -cf - mlir-oracle | xz -9e -T1 > "$oracle_bundle_v2" )
  echo "repr-mlir oracle pack: $oracle_bundle_v2 ($(stat -c %s "$oracle_bundle_v2") bytes), the bundle v2: the same cases and manifest"
  echo "SHA-256 $(oracle_sha "$oracle_bundle_v2")"
}

oracle_unpack_check() { # FILE DIR: unpack and check
  local f=$1 dir=$2
  rm -rf "${dir:?}"; mkdir -p "$dir"
  tar -xf "$f" -C "$dir" --strip-components=1 || { echo "repr-mlir oracle ingest: $f does not unpack" >&2; return 1; }
  [ -f "$dir/SHA256SUMS" ] && [ -f "$dir/env.txt" ] || { echo "repr-mlir oracle ingest: no SHA256SUMS or env.txt in $f" >&2; return 1; }
  ( cd "$dir" && sha256sum -c SHA256SUMS >/dev/null 2>"$dir/.sumerr" ) || { echo "repr-mlir oracle ingest: SHA256SUMS does not hold:" >&2; head -3 "$dir/.sumerr" >&2; return 1; }
  rm -f "$dir/.sumerr"
  # every file listed, nothing else
  ( cd "$dir" && ls | grep -v '^SHA256SUMS$' | LC_ALL=C sort > "$dir/.names" && awk '{print $2}' SHA256SUMS | sed 's/^\*//' | LC_ALL=C sort > "$dir/.listed" )
  cmp -s "$dir/.names" "$dir/.listed" || { echo "repr-mlir oracle ingest: files and SHA256SUMS disagree" >&2; diff "$dir/.names" "$dir/.listed" | head -5 >&2; return 1; }
  rm -f "$dir/.names" "$dir/.listed"
}

oracle_ingest() {
  local file= self= f dir pin
  while [ $# -gt 0 ]; do case $1 in --self-test) self=1 ;; -*) oracle_usage ;; *) file=$1 ;; esac; shift; done
  [ -f "$file" ] || { echo "repr-mlir oracle ingest: no results file '$file'" >&2; return 1; }
  [ -f "$oracle_stage/manifest.tsv" ] || { echo "repr-mlir oracle ingest: no staged bundle (bin/repr-mlir oracle pack first)" >&2; return 1; }
  if [ -n "$self" ]; then dir=${oracle_selftest_root:-$oracle_work/selftest}/results; pin=${oracle_selftest_root:-$oracle_work/selftest}/pin.edn; else dir=$oracle_work/results; pin=$root/test/mlir/oracle-pin.edn; fi
  mkdir -p "$(dirname "$dir")"
  local final=$dir; dir=$dir.new
  oracle_unpack_check "$file" "$dir" || return 1
  local env=$dir/env.txt kind ver ms want n nok cases runs m
  kind=$(sed -n 's/^kind: //p' "$env" | sed -n 1p); ver=$(sed -n 's/^mlir-opt-version: //p' "$env" | sed -n 1p)
  ms=$(sed -n 's/^bundle-manifest-sha256: //p' "$env" | sed -n 1p); want=$(oracle_sha "$oracle_stage/manifest.tsv")
  [ "$ms" = "$want" ] || { echo "repr-mlir oracle ingest: the results are of another bundle (manifest $ms, ours $want)" >&2; return 1; }
  if [ -n "$self" ]; then [ "$kind" = selftest ] || { echo "repr-mlir oracle ingest: --self-test but the results' kind is '$kind'" >&2; return 1; }
  else
    [ "$kind" = oracle ] || { echo "repr-mlir oracle ingest: the results' kind is '$kind', not oracle (a self-test is ingested with --self-test)" >&2; return 1; }
    case $ver in *"version 23.1."*) ;; *) echo "repr-mlir oracle ingest: mlir-opt's version '$ver' is not 23.1.x" >&2; return 1 ;; esac
  fi
  n=$(($(wc -l < "$oracle_stage/manifest.tsv") - 1))
  cases=$(sed -n 's/^cases: //p' "$env" | sed -n 1p)
  # every run env.txt names (v1's g c when it names none; the bundle v2's eight, L6), one .rc a case each
  runs=$(sed -n 's/^runs: //p' "$env" | sed -n 1p); [ -n "$runs" ] || runs="g c"
  for m in $runs; do
    nok=$(ls "$dir" | grep -c "\.$m\.rc\$" || true)
    [ "$nok" = "$cases" ] || { echo "repr-mlir oracle ingest: $nok .$m.rc files, $cases cases declared" >&2; return 1; }
  done
  for f in $(ls "$dir" | grep '\.rc$' | sed 's/\.rc$//'); do
    [ -f "$dir/$f.out" ] && [ -f "$dir/$f.err" ] || { echo "repr-mlir oracle ingest: $f lacks its .out or .err" >&2; return 1; }
  done
  [ "$cases" = "$n" ] || echo "repr-mlir oracle ingest: NOTE a partial run: $cases of $n cases"
  local sha size rcs; sha=$(oracle_sha "$file"); size=$(stat -c %s "$file")
  # only a results set that passed every check replaces the unpacked one
  rm -rf "${final:?}"; mv "$dir" "$final"; dir=$final; env=$dir/env.txt
  printf '%s\n' "$sha" > "$dir/.pin-sha"
  rcs=$(find "$dir" -name "*.g.rc" -print0 | xargs -0 cat | sort | uniq -c | awk '{printf "%s%s=%s", (NR>1?", ":""), $2, $1}')
  {
    echo ";; the oracle's record, pinned (bin/repr-mlir oracle ingest; doc/mlir/ORACLE.md). Read with the Clojure reader."
    [ -n "$self" ] && echo ";; SELF-TEST: synthetic results (our own print renamed, or a stub mlir-opt). NOT an oracle record."
    echo "{:kind $([ -n "$self" ] && echo :self-test || echo :oracle)"
    echo " :results-sha256 \"$sha\" :results-bytes $size"
    echo " :manifest-sha256 \"$ms\" :cases $cases"
    echo " :mlir-opt-version \"$ver\""
    echo " :run-sh-sha256 \"$(sed -n 's/^run-sh-sha256: //p' "$env" | head -1)\""
    echo " :host \"$(sed -n 's/^host: //p' "$env" | head -1)\""
    echo " :started \"$(sed -n 's/^started-utc: //p' "$env" | head -1)\" :elapsed-seconds \"$(sed -n 's/^elapsed-seconds: //p' "$env" | head -1)\""
    echo " :bundle \"$(sed -n 's/^bundle: //p' "$env" | head -1)\" :runs \"$runs\""
    echo " :bytecode-exit-codes \"$(find "$dir" -name "*.bd.rc" -print0 | xargs -0 -r cat | sort | uniq -c | awk '{printf "%s%s=%s", (NR>1?", ":""), $2, $1}')\""
    echo " :generic-exit-codes \"$rcs\"}"
  } > "$pin"
  echo "repr-mlir oracle ingest$([ -n "$self" ] && echo ' (SELF-TEST, not an oracle record)'): $file ($size bytes, SHA-256 $sha), $cases cases, $ver; exit codes of the generic runs: $rcs"
  echo "  unpacked into $dir, pinned in ${pin#"$root"/}"
}

oracle_judge() {
  case " $* " in *" --bytecode "*) . "$root/bin/lib/repr-mlir/oracle-bytecode.bash"; oracle_judge_bytecode "$@"; return ;; esac
  local self= rec= a dir out
  for a in "$@"; do case $a in --self-test) self=1 ;; --record) rec=1 ;; *) oracle_usage ;; esac; done
  if [ -n "$self" ]; then dir=$oracle_work/selftest/results; out=$oracle_work/selftest/oracle-results.edn; else dir=$oracle_work/results; out=$root/test/mlir/oracle-results.edn; fi
  if [ ! -f "$dir/env.txt" ]; then
    echo "repr-mlir oracle judge: no oracle record yet ($dir): the user's run is pending; nothing to judge (exit 3)" >&2; return 3
  fi
  if [ -z "$self" ]; then
    [ -f "$root/test/mlir/oracle-pin.edn" ] || { echo "repr-mlir oracle judge: no test/mlir/oracle-pin.edn" >&2; return 1; }
    grep -q "\"$(cat "$dir/.pin-sha")\"" "$root/test/mlir/oracle-pin.edn" || { echo "repr-mlir oracle judge: the unpacked results are not the pinned ones" >&2; return 1; }
  fi
  [ -f "$oracle_stage/manifest.tsv" ] || { echo "repr-mlir oracle judge: no staged bundle (oracle pack first)" >&2; return 1; }
  oracle_tool judge "$oracle_stage" "$dir" "$root/test/mlir/divergences-oracle.edn" "$root/test/mlir/controls-oracle.edn" "$out" \
    ${self:+--self-test} ${rec:+--record}
}

oracle_selftest() {
  local full= st=$oracle_work/selftest n ms lim
  [ "${1:-}" = --full ] && full=1
  [ -f "$oracle_stage/manifest.tsv" ] || { echo "repr-mlir oracle selftest: oracle pack first" >&2; return 1; }
  rm -rf "${st:?}"; mkdir -p "$st/stub"
  # 1. run.sh itself, under busybox sh, with a stub mlir-opt
  cat > "$st/stub/mlir-opt" <<'STUB'
#!/bin/sh
# SELF-TEST stub: a version line, else the input file echoed (flags ignored)
for a in "$@"; do
  case $a in --version) echo "LLVM (http://llvm.org/):"; echo "  LLVM version 23.1.7"; exit 0 ;; -*) ;; *) f=$a ;; esac
done
case $f in *c00007.mlir) sleep 5 ;; esac
cat "$f"
STUB
  chmod +x "$st/stub/mlir-opt"
  cp -r "$oracle_stage" "$st/stubrun"
  lim=200; [ -n "$full" ] && lim=0
  ( cd "$st/stubrun" && MLIR_OPT=$st/stub/mlir-opt MLIR_ORACLE_KIND=selftest MLIR_ORACLE_TIMEOUT=2 \
      /usr/bin/time -v busybox sh ./run.sh -j 4 $([ "$lim" != 0 ] && echo "--limit $lim") 2> "$st/stub-time.txt" | tail -4 )
  grep -E 'Elapsed|Maximum resident' "$st/stub-time.txt" | sed 's/^[ \t]*/  harness: /'
  echo "  (case c00007 sleeps 5 s under a 2 s limit: its rc must be 'timeout'): $(cat "$st/stubrun/mlir-oracle-results/c00007.g.rc")"
  oracle_ingest --self-test "$st/stubrun/mlir-oracle-results.tar.xz" || return 1
  # (L6) the bytecode part: the bundle v2's run.sh with a stub that emits our own writer's bytes, ingested, judged --bytecode
  . "$root/bin/lib/repr-mlir/oracle-bytecode.bash"; oracle_selftest_bytecode ${full:+--full} || return 1
  # 2. synthetic results from our own print, ingested and judged
  #    (P4: ML7's generic and canonical prints, modes g and c, arbace.mlir.oracle-canonical's selftest)
  mkdir -p "$st/synpack/mlir-oracle-results"; oracle_canonical_selftest_outputs "$st/synpack/mlir-oracle-results" 2>&1 || return 1
  ms=$(oracle_sha "$oracle_stage/manifest.tsv")
  n=$(($(wc -l < "$oracle_stage/manifest.tsv") - 1))
  { echo "kind: selftest"; echo "mlir-opt-version: SELFTEST (synthetic, not an mlir-opt)"; echo "bundle-manifest-sha256: $ms"
    echo "run-sh-sha256: -"; echo "cases: $n"; echo "host: selftest"; } > "$st/synpack/mlir-oracle-results/env.txt"
  ( cd "$st/synpack/mlir-oracle-results" && ls | grep -v '^SHA256SUMS$' | LC_ALL=C sort | xargs -n 500 sha256sum > SHA256SUMS )
  ( cd "$st/synpack" && tar -cJf "$st/synthetic-results.tar.xz" mlir-oracle-results )
  oracle_ingest --self-test "$st/synthetic-results.tar.xz" || return 1
  local jrc=0; oracle_judge --self-test --record || jrc=1
  oracle_judge_canonical --self-test --record || jrc=1 # P3
  return $jrc
}

verb=${1:-}; [ $# -gt 0 ] && shift
case $verb in
  pack) oracle_pack "$@" ;;
  ingest) oracle_ingest "$@" ;;
  judge) case " $* " in *" --canonical "*) oracle_judge_canonical "$@" ;; *) oracle_judge "$@" ;; esac ;;
  selftest) oracle_selftest "$@" ;;
  *) oracle_usage ;;
esac
