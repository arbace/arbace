# bin/repr-mlir verify-ods: ML6's ODS half, arbace.mlir.verify-ods (doc/mlir/VERIFY-ODS.md; queue 633, K2), judged by the
# core tier's own directives on the tools' host. Sourced by bin/repr-mlir with the arguments after `verify-ods` (it needs
# bin/repr-mlir's root, mlir_dir and bin/lib/tools.bash):
#
#   verify-ods check [--record]   every section of test/mlir/corpus-tier.tsv read and verified with ODS's checks alone, as
#                                 mlir-opt makes them (parse time: setPropertiesFromAttr, verifyInherentAttrs, the formats'
#                                 type resolution; then the verifier's walk: verifyInvariantsImpl); the diagnostics matched
#                                 with the section's `expected-*` directives (the check's own matcher, decision 633-K8); a
#                                 diagnostic in a valid section a false positive; the negative controls
#                                 (test/mlir/controls-verify-ods.edn). Fails on a false positive, a throw or a control that
#                                 does not fail; the results against test/mlir/verify-ods-results.edn (--record writes it).
#                                 Needs the pinned mlir/test.
#
# Work in .tmp/repr-mlir/verify-ods/. One process, under GOMEMLIMIT (about 1.5 GB, 75 s).
. "${BASH_SOURCE[0]%/*}/../root-guard.bash" && arbace_root_guard || return 1 # queue 638: refuses a $root that is not the checkout
vods_work=$root/.tmp/repr-mlir/verify-ods
vods_results=$root/test/mlir/verify-ods-results.edn
mkdir -p "$vods_work"
case ${1:-} in
  check)
    [ -d "$mlir_dir/test" ] || { echo "repr-mlir verify-ods check: no $mlir_dir/test (the pinned sources, \$REPR_MLIR_SRC)" >&2; exit 2; }
    st=0
    arbace_tool -e "(do (load-file \"$root/test/mlir/verify_ods_check.ae\") nil)" \
      -e "(mlir.verify-ods-check/-main \"$mlir_dir/test\" \"$root/test/mlir/corpus-tier.tsv\" \"$root/test/mlir/controls-verify-ods.edn\" \"$vods_work/verify-ods-results.edn\")" || st=1
    if [ "${2:-}" = --record ]; then
      cp "$vods_work/verify-ods-results.edn" "$vods_results"; echo "repr-mlir verify-ods: recorded $vods_results"
    elif cmp -s "$vods_work/verify-ods-results.edn" "$vods_results"; then
      echo "repr-mlir verify-ods: the results are the record's, byte for byte ($vods_results)"
    else
      echo "repr-mlir verify-ods: the results differ from the record's ($vods_results; made $vods_work/verify-ods-results.edn):"
      diff "$vods_results" "$vods_work/verify-ods-results.edn" | head -20; st=1
    fi
    exit $st ;;
  *) echo "bin/repr-mlir verify-ods: check [--record]" >&2; exit 2 ;;
esac
