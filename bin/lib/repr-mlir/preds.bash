# bin/repr-mlir preds: MLS7's predicate table (doc/mlir/PREDS.md; doc/mlir/MLIR-SURVEY.md §4.1 (4), MLS7 (a)): ODS's C++
# predicates of the core tier as Arbace predicates, arbace.mlir.preds on the tools' host. Sourced by bin/repr-mlir with the
# arguments after `preds` (it needs bin/repr-mlir's root, mlir_dir and bin/lib/tools.bash):
#
#   preds gen                   mlir/preds.edn made afresh from mlir/ods.edn and the hand table mlir/preds-hand.edn: every
#                               distinct leaf of the core's predicates translated, or mapped by hand, or refused by class
#   preds check                 the same into .tmp/repr-mlir/preds/preds.edn, byte for byte against mlir/preds.edn; then
#                               the table's negative controls (test/mlir/controls-preds.edn, :check :table)
#   preds cases [--record]      each mapped leaf's positive and negative value found among the forms the reader produces
#                               (the read level's passing sections, needing the pinned mlir/test; the palette
#                               test/mlir/preds-values.mlir; ops built from it), against test/mlir/preds-cases.edn
#                               (--record writes it); the leaves of tier 2's dialects alone in a pass of their own, on
#                               the palette and test/mlir/preds-tier2.tsv's sections of their dialects (queue 633 M7)
#   preds test [--record]       the cases judged on mlir/preds.edn's expressions, each also swapped (the per-case negative
#                               controls, which must fail), and the :cases controls; the verdicts against
#                               test/mlir/preds-results.edn (--record writes it). Needs no pinned source.
#
# Work and outputs in .tmp/repr-mlir/preds/. One process at a time, under GOMEMLIMIT.
. "${BASH_SOURCE[0]%/*}/../root-guard.bash" && arbace_root_guard || return 1 # queue 638: refuses a $root that is not the checkout
preds_work=$root/.tmp/repr-mlir/preds
preds_table=$root/mlir/preds.edn
preds_hand=$root/mlir/preds-hand.edn
preds_ods=$root/mlir/ods.edn
preds_controls=$root/test/mlir/controls-preds.edn
preds_cases=$root/test/mlir/preds-cases.edn
preds_results=$root/test/mlir/preds-results.edn
preds_palette=$root/test/mlir/preds-values.mlir
preds_tool() { arbace_tool -m arbace.mlir.preds "$@"; }

# preds_compare MADE RECORD WHAT RECORD?: MADE against RECORD byte for byte, or MADE recorded into it
preds_compare() {
  if [ "$4" = 1 ]; then
    cp "$1" "$2"; echo "repr-mlir preds: recorded $2"
  elif cmp -s "$1" "$2"; then
    echo "repr-mlir preds: $3 the record's, byte for byte ($2)"
  else
    echo "repr-mlir preds: $3 differ from the record's ($2; made $1):"; diff "$2" "$1" | head -20; return 1
  fi
}

mkdir -p "$preds_work"
record=0
[ "${2:-}" = --record ] && record=1
case ${1:-} in
  gen) preds_tool gen "$preds_table" "$preds_ods" "$preds_hand" ;;
  check)
    preds_tool gen "$preds_work/preds.edn" "$preds_ods" "$preds_hand" || exit 1
    st=0
    if cmp -s "$preds_work/preds.edn" "$preds_table"; then
      echo "repr-mlir preds: $preds_table is the generator's, byte for byte"
    else
      echo "repr-mlir preds: $preds_table differs from the generator's ($preds_work/preds.edn):"
      diff "$preds_table" "$preds_work/preds.edn" | head -20
      st=1
    fi
    preds_tool table-controls "$preds_controls" "$preds_table" "$preds_ods" "$preds_hand" "$preds_work" || st=1
    exit $st ;;
  cases)
    [ -d "$mlir_dir/test" ] || { echo "repr-mlir preds cases: no $mlir_dir/test (the pinned sources, \$REPR_MLIR_SRC)" >&2; exit 2; }
    preds_tool cases "$preds_work/preds-cases.edn" "$preds_ods" "$preds_hand" "$mlir_dir/test" "$root/test/mlir/corpus-tier.tsv" \
      "$root/test/mlir/read-results.edn" "$root/test/mlir/read-samples.mlir" "$preds_palette" \
      "$root/test/mlir/preds-tier2.tsv" || exit 1
    preds_compare "$preds_work/preds-cases.edn" "$preds_cases" "the cases are" $record ;;
  test)
    st=0
    preds_tool test "$preds_work/preds-results.edn" "$preds_cases" "$preds_table" "$preds_ods" "$preds_controls" || st=1
    preds_compare "$preds_work/preds-results.edn" "$preds_results" "the verdicts are" $record || st=1
    exit $st ;;
  *) echo "bin/repr-mlir preds gen|check|cases [--record]|test [--record]" >&2; exit 2 ;;
esac
