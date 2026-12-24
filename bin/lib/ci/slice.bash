# ci_slice K/N LIST OUT: OUT, the programs of LIST a run of slice K/N takes (the essential gate's :spread, bin/lib/slice.bash): every
# program that is not ci-run's, ci-run's of the slice, and the :run controls' subjects and references (test/c/controls.edn), so that
# each slice judges every control. Sourced by bin/lib/ci/check and check-aot, after $root is set. The slice is printed.
. "${BASH_SOURCE[0]%/*}/../root-guard.bash" && arbace_root_guard || return 1
. "$root/bin/lib/slice.bash" || return 1
ci_slice() {
  local t=$3.t
  slice_check "ci check" "$1" || return 2
  grep '^ci-run/' "$2" > "$t.run" || { echo "ci check: --slice: $2 names no program of ci-run" >&2; return 2; }
  grep ':level :run ' "$root/test/c/controls.edn" | grep -oE ':(subject|reference) "[^"]*"' | cut -d'"' -f2 | sort -u > "$t.always"
  [ -s "$t.always" ] || { echo "ci check: --slice: no :run control read from test/c/controls.edn" >&2; return 2; }
  slice_ids "ci check" "$1" "$t.run" "$t.always" > "$t.slice" || return 2
  awk 'FILENAME == ARGV[1] { s[$0] = 1; next } !/^ci-run\// || ($0 in s)' "$t.slice" "$2" > "$3"
  echo "ci slice $1: $(wc -l < "$t.slice") of ci-run's $(wc -l < "$t.run") programs (its controls' in each), $(grep -vc '^ci-run/' "$2") of the other corpora"
  rm -f "$t.run" "$t.always" "$t.slice"
}
