# bin/repr-mlir affine: MLIR's AffineExpr simplification, arbace.repr.mlir.affine-simplify (doc/mlir/AFFINE.md; decision
# 633-K3), judged by the tests' own verdicts on the tools' host. Sourced by bin/repr-mlir with the arguments after `affine`
# (it needs bin/repr-mlir's root, mlir_dir and bin/lib/tools.bash):
#
#   affine check [--record]    the parse-and-print files' affine definitions printed as mlir-opt prints them, each against
#                              the CHECK line of its paragraph (arbace.filecheck); every corpus definition's print read
#                              again to the same value; AffineExprTest.cpp's assertions (test/mlir/affine-units.edn);
#                              memref-stride-calculation.mlir's strides; the read level's core sections whose memref
#                              layouts need simplifyAffineExpr for isStrided; the negative controls
#                              (test/mlir/controls-affine.edn). The results against test/mlir/affine-results.edn (--record
#                              writes it). Needs the pinned mlir/test.
#
# Work in .tmp/repr-mlir/affine/. One process, under GOMEMLIMIT.
. "${BASH_SOURCE[0]%/*}/../root-guard.bash" && arbace_root_guard || return 1 # queue 638: refuses a $root that is not the checkout
affine_work=$root/.tmp/repr-mlir/affine
affine_results=$root/test/mlir/affine-results.edn
mkdir -p "$affine_work"
case ${1:-} in
  check)
    [ -d "$mlir_dir/test" ] || { echo "repr-mlir affine check: no $mlir_dir/test (the pinned sources, \$REPR_MLIR_SRC)" >&2; exit 2; }
    st=0
    arbace_tool -e "(do (load-file \"$root/test/mlir/affine_check.ae\") nil)" \
      -e "(mlir.affine-check/-main \"$mlir_dir/test\" \"$root/test/mlir/corpus-files.tsv\" \"$root/test/mlir/corpus-tier.tsv\" \"$root/test/mlir/read-results.edn\" \"$root/test/mlir/read-samples.mlir\" \"$root/test/mlir/affine-units.edn\" \"$root/test/mlir/controls-affine.edn\" \"$affine_work/affine-results.edn\" \"$affine_work\")" || st=1
    if [ "${2:-}" = --record ]; then
      cp "$affine_work/affine-results.edn" "$affine_results"; echo "repr-mlir affine: recorded $affine_results"
    elif cmp -s "$affine_work/affine-results.edn" "$affine_results"; then
      echo "repr-mlir affine: the results are the record's, byte for byte ($affine_results)"
    else
      echo "repr-mlir affine: the results differ from the record's ($affine_results; made $affine_work/affine-results.edn):"
      diff "$affine_results" "$affine_work/affine-results.edn" | head -20; st=1
    fi
    exit $st ;;
  *) echo "bin/repr-mlir affine: check [--record]" >&2; exit 2 ;;
esac
