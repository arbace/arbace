# bin/repr-mlir diag test|check: ML6's diagnostic verifier (doc/mlir/VERIFY.md), sourced by bin/repr-mlir with its variables (root,
# main, src, llvm_project, mlir_dir) and the verb's arguments. Not run on its own.
#
#   bin/repr-mlir diag test      test/mlir/diag_unit.ae: arbace.mlir.diag's unit cases (the directives' placement, the matching
#                                rules, MLIR's messages and places), MLIR's own tests of -verify-diagnostics judged by their CHECK
#                                lines, and a section's diagnostics judged as another's (must fail)
#   bin/repr-mlir diag check [--record] [--only LIST] [--verify] [core-tier]   the core tier's sections that expect errors (the
#                                corpus tier's kind diagnostics or pass-diagnostics with an expected-* line): each read as the read
#                                level reads it (the dialects' ports loaded), its reader error and (--verify) arbace.mlir.verify's
#                                diagnostics judged by arbace.mlir.diag against its own expected-* lines, as mlir-opt
#                                -verify-diagnostics would; rows against test/mlir/diag-results.edn (--record rewrites them), every
#                                non-pass in a class of test/mlir/divergences-diag.edn, the controls of test/mlir/controls-diag.edn
#                                (one section's expected diagnostics judged against another's emitted ones) failing as they must.
#                                --only LIST: the sections LIST names (ID a line), judged on what ran. WORK .tmp/repr-mlir/diag
diag_verb=${1:-}
[ $# -gt 0 ] && shift
export REPR_MLIR_SRC=$src
case $diag_verb in
  test)
    arbace_tool -e "(do (load-file \"$root/test/mlir/diag_unit.ae\") nil)" -e "(mlir.diag-unit/main)" ;;
  check)
    diag_record= diag_only= diag_verify= diag_ids=()
    while [ $# -gt 0 ]; do
      case $1 in
        --record) diag_record=1; shift ;;
        --only) diag_only=${2:-}; shift 2 ;;
        --verify) diag_verify=1; shift ;;
        -*) echo "repr-mlir diag check: unknown option $1" >&2; exit 2 ;;
        *) diag_ids+=("$1"); shift ;;
      esac
    done
    [ ${#diag_ids[@]} -gt 0 ] || diag_ids=(core-tier)
    if [ -n "$diag_only" ]; then
      [ -f "$diag_only" ] || { echo "repr-mlir diag check: --only $diag_only: no such file" >&2; exit 2; }
      [ -z "$diag_record" ] || { echo "repr-mlir diag check: --only with --record would drop the rows it did not run" >&2; exit 2; }
    fi
    work=$root/.tmp/repr-mlir/diag
    rm -rf "$work"; mkdir -p "$work"
    for id in "${diag_ids[@]}"; do
      case $id in
        core-tier)
          [ -f "$root/test/mlir/corpus-tier.tsv" ] || { echo "repr-mlir: test/mlir/corpus-tier.tsv missing" >&2; exit 1; }
          [ -d "$mlir_dir/test" ] || { echo "repr-mlir: $mlir_dir/test missing (bin/repr-mlir corpus src)" >&2; exit 1; }
          # ID FILE START END KIND: the core tier's sections with an expected-* line
          awk -F'\t' -v t="$mlir_dir/test" 'NR > 1 && $8 > 0 { printf "%s#%s\t%s/%s\t%s\t%s\t%s\n", $1, $2, t, $1, $4, $5, $6 }' \
            "$root/test/mlir/corpus-tier.tsv" ;;
        *) echo "repr-mlir diag check: no corpus $id (core-tier)" >&2; exit 2 ;;
      esac
    done > "$work/all.tsv"
    if [ -n "$diag_only" ]; then
      awk -F'\t' 'NR == FNR { want[$1] = 1; next } want[$1]' "$diag_only" "$work/all.tsv" > "$work/list.tsv"
    else
      cp "$work/all.tsv" "$work/list.tsv"
    fi
    echo "repr-mlir diag check: $(wc -l < "$work/list.tsv") sections"
    arbace_tool -m arbace.mlir.diag.check "$work/list.tsv" "$work/rows.edn" "$work/all.tsv" "$root/test/mlir" \
      "${diag_verify:-no}" "${diag_record:-no}" "${diag_only:+partial}" ;;
  ""|-h|--help|help) sed -n '1,/^diag_verb=/p' "$root/bin/lib/repr-mlir/diag.bash" | sed '$d' | sed 's/^# \{0,1\}//' ;;
  *) echo "repr-mlir diag: unknown verb '$diag_verb' (test, check)" >&2; exit 2 ;;
esac
