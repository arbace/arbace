# test/gate/workdir-scan.awk FILE...: the removals of a work directory that the --work guard (bin/lib/workdir.bash) does not
# cover, one a line (FILE:LINE: TEXT); none prints nothing. Read by test/gate/workdir-test.bash (the places' `script` entries) and
# test/js/workdir-test.bash. A block is a function's body (from `NAME() {` to a `}` at the line's start, or one line) or a file's
# top level. Flagged (REVIEW-tools-1217 W3: the scan saw only `rm -rf "$work"` whole, not bun-aot's `rm -rf "$work/runs"`):
# - `rm -r... "$work"`, the whole directory: the guard alone clears it;
# - `rm -r... "$work/...` in a block that neither calls the guard (jsi_work_clear, jsi_work_take, arbace_work_clear,
#   arbace_work_take, on "$work") nor takes its work as $1 (`work=$1`: a helper given a directory its caller guarded).
function flush(   i) {
  if (!guarded && !param) for (i = 1; i <= nsub; i++) print sub_[i]
  nsub = 0; guarded = 0; param = 0
}
FNR == 1 { if (NR > 1) { flush(); top_flush() } infn = 0 }
function top_flush(   i) {
  if (!tguarded && !tparam) for (i = 1; i <= ntsub; i++) print tsub[i]
  ntsub = 0; tguarded = 0; tparam = 0
}
{
  line = $0; sub(/^[ \t]*#.*/, "", line)
  start = (line ~ /^[ \t]*[A-Za-z_][A-Za-z0-9_:-]*[ \t]*\(\)[ \t]*\{/)
  if (start && !infn) infn = 1
  g = (line ~ /(jsi|arbace)_work_(clear|take)( [a-z0-9-]+)? "\$work"/)
  p = (line ~ /(^|[ \t;])work=\$1([ \t;]|$)/)
  whole = (line ~ /rm -[a-z]*r[a-z]* ([^;|&]* )?"\$\{?work\}?"([ \t;)|&]|$)/)
  part = (line ~ /rm -[a-z]*r[a-z]* ([^;|&]* )?"\$\{?work\}?\//)
  text = FILENAME ":" FNR ": " $0
  if (whole) print text
  if (infn) {
    if (g) guarded = 1
    if (p) param = 1
    if (part) sub_[++nsub] = text
    if (line ~ /^\}/ || (start && line ~ /\}[ \t;]*$/)) { infn = 0; flush() }
  } else {
    if (g) tguarded = 1
    if (p) tparam = 1
    if (part) tsub[++ntsub] = text
  }
}
END { flush(); top_flush() }
