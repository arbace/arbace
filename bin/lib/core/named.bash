# The rule for a run that names items (judges-named-1223, doc/core/SPEC.md §37.7; built as recommended, not ruled by the user): a run
# that names items fails for every name it did not judge, by that name, whatever the reason (no row, no choice, no pair, a typo, a
# filter, a step, a sample); a named run that judged nothing fails. One helper for every driver, called after the driver's own
# filtering and after any step or sample, so that no driver drops a name unsaid. Sourced by the drivers of bin/lib/core and by
# bin/core-kernel, after $root is set.
#
#   named_list FILE
#       FILE's names, a line each: the first word of each line, `#` to the line's end and blank lines dropped. The one reader of a
#       list file: each driver's filter reads its list through it (or through named_rows), and named_unjudged its count, so that
#       the two never disagree on what a name is (judges-named-1223's review, F11: `ID  # a note` was a name to the helper and a
#       line of no module to five filters, and a named run failed for a module it had).
#   named_rows NAMED FILE
#       FILE's lines whose first field (to the first tab) is a name of NAMED, in FILE's order, compared whole: a driver's filter.
#   named_unjudged WHO NAMED JUDGED [WHY]
#       NAMED and JUDGED: files of names, read by named_list (a process substitution will do). A line `   FAIL WHO NAME: WHY` on
#       stdout for each name of NAMED that JUDGED lacks, compared whole (never a pattern, never a prefix), each once, in NAMED's
#       order; status 1 when any is missing, or when NAMED names nothing (a named run of no name judged nothing). WHY: "named, and
#       the run judged nothing of that name" unless given.
. "${BASH_SOURCE[0]%/*}/../root-guard.bash" && arbace_root_guard || return 1

named_list() { sed 's/#.*//' "$1" | awk 'NF { print $1 }'; }

# FILENAME, not NR == FNR: an empty first file leaves NR == FNR true over the second's lines
named_rows() { awk -F'\t' 'FILENAME == ARGV[1] { w[$0] = 1; next } ($1 in w)' <(named_list "$1") "$2"; }

#   named_lines FILE
#       FILE's lines without their notes (a `#` at a line's start or after a blank: a `#` inside a name, mlir's `path#section`, is
#       the name's) and end blanks, blank lines dropped.
named_lines() { sed -E 's/(^|[[:space:]]+)#.*//; s/^[[:space:]]+//; s/[[:space:]]+$//; /^$/d' "$1"; }

#   named_held WHO LIST HAVE
#       Every line of LIST (named_lines) is a line of HAVE, what the run holds: each one HAVE lacks a `FAIL WHO NAME` line and
#       status 1, and so is a LIST that is no file or names nothing.
named_held() {
  local who=$1 names miss
  [ -e "$2" ] && [ ! -d "$2" ] || { echo "   FAIL $who: no such list $2" >&2; return 1; }
  names=$(named_lines "$2")
  [ -n "$names" ] || { echo "   FAIL $who: a list that names nothing judges nothing" >&2; return 1; }
  miss=$(awk 'FILENAME == ARGV[1] { h[$0] = 1; next } !($0 in h) && !seen[$0]++' "$3" <(printf '%s\n' "$names"))
  [ -n "$miss" ] || return 0
  printf '%s\n' "$miss" | while IFS= read -r m; do echo "   FAIL $who $m: the run holds none of that name" >&2; done
  return 1
}

#   named_copy FILE OUT
#       FILE's lines written to OUT (a file of the run's work directory) without their notes and end blanks, blank lines dropped,
#       and OUT printed: for a driver whose filter compares whole lines, a name with a space among them (test/c/essential-check.txt's
#       `cxgo/main with args.c`, which named_list's first word would cut). Status 1, said on stderr, when FILE is no file or names
#       nothing.
named_copy() {
  [ -f "$1" ] || { echo "   FAIL $1: no such list" >&2; return 1; }
  named_lines "$1" > "$2" || return 1
  [ -s "$2" ] || { echo "   FAIL $1: a list that names nothing judges nothing" >&2; return 1; }
  printf '%s\n' "$2"
}

named_unjudged() {
  local who=$1 named=$2 judged=$3 why=${4:-named, and the run judged nothing of that name} names miss
  names=$(named_list "$named")
  [ -n "$names" ] || { echo "   FAIL $who: a named run that names nothing judges nothing"; return 1; }
  miss=$(awk 'FILENAME == ARGV[1] { j[$0] = 1; next } !($0 in j) && !seen[$0]++' <(named_list "$judged") <(printf '%s\n' "$names"))
  [ -n "$miss" ] || return 0
  printf '%s\n' "$miss" | while IFS= read -r m; do echo "   FAIL $who $m: $why"; done
  return 1
}
