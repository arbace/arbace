# bin/repr-mlir attrs: ML4's attribute and type level (doc/mlir/ATTRS.md; arbace.repr.mlir.attrs and its ports, queue 633 track F),
# sourced by bin/repr-mlir with its variables (root, main, src, llvm_project, mlir_dir) and the arguments after `attrs`. Not run on
# its own.
#
#   bin/repr-mlir attrs [--record] [--only LIST]   every dialect attribute and type written in the core tier's sections
#                                               (test/mlir/corpus-tier.tsv) read by the registered dialects' parsers at its place
#                                               (the section's aliases known), printed, the print read again to the same form;
#                                               the counts by symbol and verdict against test/mlir/attrs-results.edn (--record
#                                               rewrites it), no failing verdict (:error outside a section expecting errors,
#                                               :differs, :print-fails); then the controls of test/mlir/controls-attrs.edn.
#                                               --only LIST: the sections LIST names (ID a line), not judged against the record.
#                                               WORK .tmp/repr-mlir/attrs: run.tsv (a line a symbol: ID OFFSET SYMBOL VERDICT
#                                               FORM DETAIL), run.summary.tsv
. "${BASH_SOURCE[0]%/*}/../root-guard.bash" && arbace_root_guard || return 1 # queue 638: refuses a $root that is not the checkout
attrs_work=$root/.tmp/repr-mlir/attrs
attrs_record=0 attrs_only=
while [ $# -gt 0 ]; do
  case $1 in
    --record) attrs_record=1; shift ;;
    --only) attrs_only=${2:-}; [ -n "$attrs_only" ] || { echo "repr-mlir attrs: --only names nothing" >&2; exit 2; }; shift 2 ;;
    *) echo "repr-mlir attrs: unknown argument $1" >&2; exit 2 ;;
  esac
done
mkdir -p "$attrs_work"
[ -f "$root/test/mlir/corpus-tier.tsv" ] || { echo "repr-mlir attrs: test/mlir/corpus-tier.tsv missing" >&2; exit 1; }
[ -d "$mlir_dir/test" ] || { echo "repr-mlir attrs: $mlir_dir/test missing (bin/repr-mlir corpus src)" >&2; exit 1; }
awk -F'\t' -v t="$mlir_dir/test" 'NR > 1 { printf "%s#%s\t%s/%s\t%s\t%s\t%s\n", $1, $2, t, $1, $4, $5, ($8 > 0 ? "y" : "n") }' \
  "$root/test/mlir/corpus-tier.tsv" > "$attrs_work/core-tier.tsv"
attrs_list=$attrs_work/core-tier.tsv
if [ -n "$attrs_only" ]; then
  . "$root/bin/lib/core/named.bash" || exit 2
  named_held "repr-mlir attrs --only" "$attrs_only" <(cut -f1 "$attrs_list") || exit 1   # (judges-named-1223)
  awk -F'\t' 'NR == FNR { want[$1] = 1; next } want[$1]' <(named_lines "$attrs_only") "$attrs_list" > "$attrs_work/only.tsv"
  attrs_list=$attrs_work/only.tsv
fi
cd "$root"
arbace_tool -m arbace.repr.mlir.attrs.check run "$attrs_list" "$attrs_work/run" || exit 1
st=0
if [ -n "$attrs_only" ]; then
  echo "repr-mlir attrs: --only, not judged against the record (summary $attrs_work/run.summary.tsv)"
elif [ $attrs_record = 1 ]; then
  arbace_tool -m arbace.repr.mlir.attrs.check record "$attrs_work/run.summary.tsv" "$root/test/mlir/attrs-results.edn" || exit 1
else
  arbace_tool -m arbace.repr.mlir.attrs.check judge "$attrs_work/run.summary.tsv" "$root/test/mlir/attrs-results.edn" || st=1
fi
[ -f "$root/test/mlir/attrs-results.edn" ] &&
  { arbace_tool -m arbace.repr.mlir.attrs.check controls "$root/test/mlir/controls-attrs.edn" "$attrs_work" || st=1; }
exit $st
