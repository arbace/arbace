# ci_only_whole WORK ONLY CORPUS... (fail-open-1222): every id the --only list ONLY names is a program of WORK/CORPUS/list.tsv, the run's
# plan; one gcc did not build (test/c/ref-gcc15.edn's :no-build) or the corpus no longer holds fails by name, 1. Until now the plan's
# awk took the listed ids it found and dropped the rest unsaid, and the judge held the subset to what was planned. Sourced by
# bin/lib/ci/check and check-aot after $root.
. "${BASH_SOURCE[0]%/*}/../root-guard.bash" && arbace_root_guard || return 1 # queue 638: refuses a $root that is not the checkout
ci_only_whole() {
  local work=$1 only=$2 c miss=""; shift 2
  [ -n "$only" ] || return 0
  miss=$(for c; do [ -f "$work/$c/list.tsv" ] && cut -f1 "$work/$c/list.tsv"; done | awk 'FNR == NR { have[$0] = 1; next } { sub(/[ \t]*#.*/, "") } $0 != "" && !($0 in have)' - "$only")
  [ -n "$miss" ] || return 0
  while read -r c; do
    if grep -qF "{:id \"$c\" :status :no-build" "$root/test/c/ref-gcc15.edn"; then echo "ci check: --only lists $c, which gcc did not build (test/c/ref-gcc15.edn :no-build): never run" >&2
    else echo "ci check: --only lists $c, which the run's corpus does not hold" >&2; fi
  done <<< "$miss"
  return 1
}
