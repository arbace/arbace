# bin/repr-mlir oracle judge --canonical, and the canonical half of oracle selftest (queue 633, track P3; doc/mlir/ORACLE.md,
# doc/mlir/OPS-P.md): sourced by bin/lib/repr-mlir/oracle.bash, whose variables (root, oracle_work, oracle_stage) and helpers
# (oracle_usage) it uses. The namespace is arbace.mlir.oracle-canonical (arbace/mlir/oracle_canonical.ae).
#
#   oracle judge --canonical [--record] [--self-test]   each case printed canonically by ML7's printer (as mlir-opt with the
#                                case's parse flags) against mlir-opt's canonical print (run.sh's mode c), byte for byte; rows
#                                against test/mlir/oracle-canonical-results.edn, classes test/mlir/divergences-oracle-canonical.edn,
#                                controls test/mlir/controls-oracle-canonical.edn
. "${BASH_SOURCE[0]%/*}/../root-guard.bash" && arbace_root_guard || return 1 # queue 638: refuses a $root that is not the checkout
oracle_canonical_tool() { arbace_tool -m arbace.mlir.oracle-canonical "$@"; }

oracle_judge_canonical() {
  local self= rec= a dir out
  for a in "$@"; do case $a in --canonical) ;; --self-test) self=1 ;; --record) rec=1 ;; *) oracle_usage ;; esac; done
  if [ -n "$self" ]; then dir=$oracle_work/selftest/results; out=$oracle_work/selftest/oracle-canonical-results.edn; else dir=$oracle_work/results; out=$root/test/mlir/oracle-canonical-results.edn; fi
  if [ ! -f "$dir/env.txt" ]; then
    echo "repr-mlir oracle judge --canonical: no oracle record yet ($dir): the user's run is pending; nothing to judge (exit 3)" >&2; return 3
  fi
  if [ -z "$self" ]; then
    [ -f "$root/test/mlir/oracle-pin.edn" ] || { echo "repr-mlir oracle judge --canonical: no test/mlir/oracle-pin.edn" >&2; return 1; }
    grep -q "\"$(cat "$dir/.pin-sha")\"" "$root/test/mlir/oracle-pin.edn" || { echo "repr-mlir oracle judge --canonical: the unpacked results are not the pinned ones" >&2; return 1; }
  fi
  [ -f "$oracle_stage/manifest.tsv" ] || { echo "repr-mlir oracle judge --canonical: no staged bundle (oracle pack first)" >&2; return 1; }
  oracle_canonical_tool judge "$oracle_stage" "$dir" "$root/test/mlir/divergences-oracle-canonical.edn" \
    "$root/test/mlir/controls-oracle-canonical.edn" "$out" ${self:+--self-test} ${rec:+--record}
}

# the self-test's stub for modes g and c: every case's cNNNNN.{g,c}.{out,err,rc} as ML7's own generic and canonical prints (SELF-TEST)
oracle_canonical_selftest_outputs() { oracle_canonical_tool selftest "$oracle_stage" "$1"; }
