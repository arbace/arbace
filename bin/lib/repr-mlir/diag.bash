# bin/repr-mlir diag test|check: ML6's diagnostic verifier (doc/mlir/VERIFY.md), sourced by bin/repr-mlir with its variables (root,
# main, src, llvm_project, mlir_dir) and the verb's arguments. Not run on its own.
#
#   bin/repr-mlir diag test      test/mlir/diag_unit.ae: arbace.mlir.diag's unit cases (the directives' placement, the matching
#                                rules, MLIR's messages and places), MLIR's own tests of -verify-diagnostics judged by their CHECK
#                                lines, a section's diagnostics judged as another's (must fail), and arbace.mlir.verify's cases
#                                (test/mlir/verify_unit.ae: small sections and MLIR's diagnostics for them); then the roads'
#                                verification (test/mlir/verify_road_check.ae: test/mlir/verify-road/'s modules through mliri,
#                                mlirflat, the translation and mlir-runner, each refused at its read as mlir-opt refuses it; the
#                                controls REPR_MLIR_VERIFY_OFF, all roads and each, and REPR_MLIR_VERIFY_PASSES)
#   bin/repr-mlir diag check [--record] [--only LIST] [--verify] [--no-ods] [expects] [valid]   the core tier's sections: expects (the
#                                default), those with an expected-* line; valid, those of kinds pass, parse-print and execution with
#                                none. Each read as the read level reads it (the dialects' ports loaded), its reader error and
#                                (--verify) arbace.mlir.verify's diagnostics judged by arbace.mlir.diag against its own expected-*
#                                lines, as mlir-opt -verify-diagnostics would (a valid section: no diagnostic; a section with
#                                check lines of a file whose run is `not mlir-opt ... -verify-diagnostics 2>&1 | FileCheck`:
#                                the handler failing and FileCheck passing its check lines over the handler's output); rows against
#                                test/mlir/diag-results.edn (--record rewrites the run corpora's rows), every non-pass in a class of
#                                test/mlir/divergences-diag.edn, the negative controls of test/mlir/controls-diag.edn (one section's
#                                expected diagnostics judged against another's emitted ones, a terminator removed, a use moved before
#                                its definition, a handler's message broken) failing as they must, their subjects passing. --only LIST: the sections LIST names (ID a
#                                line), judged on what ran (the controls run too). --no-ods: without track K's ODS half
#                                (arbace.mlir.verify-ods: the parse-time checks and OpInvariants' constraints), a measurement:
#                                the record not compared, --record refused. WORK .tmp/repr-mlir/diag
. "${BASH_SOURCE[0]%/*}/../root-guard.bash" && arbace_root_guard || return 1 # queue 638: refuses a $root that is not the checkout
diag_verb=${1:-}
[ $# -gt 0 ] && shift
export REPR_MLIR_SRC=$src
case $diag_verb in
  test)
    # from the checkout's root: test/mlir/verify_road_check.ae's modules (test/mlir/verify-road/) are paths in it
    (cd "$root" && arbace_tool -e "(do (load-file \"$root/test/mlir/diag_unit.ae\") (load-file \"$root/test/mlir/verify_unit.ae\") (load-file \"$root/test/mlir/verify_road_check.ae\") nil)" \
      -e "(mlir.diag-unit/main)" -e "(mlir.verify-road-check/main)") ;;
  check)
    diag_record= diag_only= diag_verify= diag_ods= diag_ids=()
    while [ $# -gt 0 ]; do
      case $1 in
        --record) diag_record=1; shift ;;
        --only) diag_only=${2:-}; [ -n "$diag_only" ] || { echo "repr-mlir diag check: --only names nothing" >&2; exit 2; }; shift 2 ;;
        --verify) diag_verify=1; shift ;;
        --no-ods) diag_ods=no-ods; shift ;;
        -*) echo "repr-mlir diag check: unknown option $1" >&2; exit 2 ;;
        *) diag_ids+=("$1"); shift ;;
      esac
    done
    [ ${#diag_ids[@]} -gt 0 ] || diag_ids=(expects)
    if [ -n "$diag_only" ]; then
      [ -f "$diag_only" ] || { echo "repr-mlir diag check: --only $diag_only: no such file" >&2; exit 2; }
      [ -z "$diag_record" ] || { echo "repr-mlir diag check: --only with --record would drop the rows it did not run" >&2; exit 2; }
    fi
    [ -z "$diag_ods" ] || [ -z "$diag_record" ] || { echo "repr-mlir diag check: --no-ods is a measurement, not recorded" >&2; exit 2; }
    work=$root/.tmp/repr-mlir/diag
    rm -rf "$work"; mkdir -p "$work"
    [ -f "$root/test/mlir/corpus-tier.tsv" ] || { echo "repr-mlir: test/mlir/corpus-tier.tsv missing" >&2; exit 1; }
    [ -d "$mlir_dir/test" ] || { echo "repr-mlir: $mlir_dir/test missing (bin/repr-mlir corpus src)" >&2; exit 1; }
    # ID FILE START END KIND CORPUS: expects, the core tier's sections with an expected-* line; valid, those of kinds pass,
    # parse-print and execution with none (all.tsv holds both: the controls name sections of either)
    awk -F'\t' -v t="$mlir_dir/test" 'NR > 1 && ($8 > 0 || $6 == "pass" || $6 == "parse-print" || $6 == "execution") {
      printf "%s#%s\t%s/%s\t%s\t%s\t%s\t%s\n", $1, $2, t, $1, $4, $5, $6, ($8 > 0 ? "expects" : "valid") }' \
      "$root/test/mlir/corpus-tier.tsv" > "$work/all.tsv"
    for id in "${diag_ids[@]}"; do
      case $id in
        expects|valid) ;;
        *) echo "repr-mlir diag check: no corpus $id (expects, valid)" >&2; exit 2 ;;
      esac
    done
    awk -F'\t' -v want=" ${diag_ids[*]} " 'index(want, " " $6 " ")' "$work/all.tsv" > "$work/run.tsv"
    if [ -n "$diag_only" ]; then
      . "$root/bin/lib/core/named.bash" || exit 2
      named_held "repr-mlir diag check --only" "$diag_only" <(cut -f1 "$work/run.tsv") || exit 1   # (judges-named-1223)
      awk -F'\t' 'NR == FNR { want[$1] = 1; next } want[$1]' <(named_lines "$diag_only") "$work/run.tsv" > "$work/list.tsv"
    else
      cp "$work/run.tsv" "$work/list.tsv"
    fi
    echo "repr-mlir diag check: $(wc -l < "$work/list.tsv") sections"
    arbace_tool -m arbace.mlir.diag.check "$work/list.tsv" "$work/rows.edn" "$work/all.tsv" "$root/test/mlir" \
      "${diag_verify:+yes}" "${diag_record:+yes}" "${diag_only:+partial}" "$diag_ods" ;;
  ""|-h|--help|help) sed -n '1,/^diag_verb=/p' "$root/bin/lib/repr-mlir/diag.bash" | sed '$d' | sed 's/^# \{0,1\}//' ;;
  *) echo "repr-mlir diag: unknown verb '$diag_verb' (test, check)" >&2; exit 2 ;;
esac
