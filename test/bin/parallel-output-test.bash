#!/bin/bash
# What parallel jobs write into one file (2026-12-27): `xargs -P N ... > F` gives every job the same open file and offset. A job's
# printf appends under the offset's lock; its `cat` does not since coreutils 9.11, which moves a pipe by splice and a file by
# copy_file_range: both read the shared offset, write, and set it, without the lock, so that two jobs write at one place and a row is
# gone (60 of 3,000 rows here; wasm-essential lost go/fixedbugs/bug009.go's). A file opened to append has no such offset. So the
# rule: where xargs runs jobs in parallel and its output goes to a file, the file is emptied and then opened to append,
# `> F >> F`, or `>> F`. This test reads every script of bin/ and test/ and refuses another redirection behind an xargs with -P (a
# pipe behind it is fine: one writer; -P 1 is none). Then its controls: four texts it must refuse, five it must take.
# Not seen: a function whose caller redirects it, and loops with `&` (three such places were looked at by hand).
# A few seconds, awk alone. Run by the gate's makefile step.
# Usage: test/bin/parallel-output-test.bash
set -uo pipefail
root=$(cd "$(dirname "$0")/../.." && pwd)
export TMPDIR=${TMPDIR:-$root/.tmp/tmp}
T=$TMPDIR/parallel-output-test; rm -rf "$T"; mkdir -p "$T"
fail=0
ok() { echo "ok   $*"; }
bad() { echo "FAIL $*"; fail=1; }

# scan FILE...: FILE:LINE TARGET of each redirection the rule refuses. From an xargs on, its command is read to its end: quotes, $( )
# in double quotes, backslashes and comments passed over
scan() {
  awk '
  function judge(s, i, line,   n, c, q, d, k, j, t, op, last, bad, badline, two) {
    n = length(s); q = ""; d = 0; bad = ""; last = ""
    while (i <= n) {
      c = substr(s, i, 1)
      if (c == "\n") line++
      if (q == "\047") { if (c == "\047") q = ""; i++; continue }
      if (c == "\\") { if (substr(s, i + 1, 1) == "\n") line++; i += 2; continue }
      if (q == "\"") {
        if (c == "\"") q = ""
        else if (substr(s, i, 2) == "$(") {
          k = 1; i += 2
          while (i <= n && k) { c = substr(s, i, 1); if (c == "\n") line++; if (c == "(") k++; if (c == ")") k--; i++ }
          continue }
        i++; continue }
      if (c == "\047" || c == "\"") { q = c; i++; continue }
      if (c == "#" && substr(s, i - 1, 1) ~ /[ \t\n;]/) { while (i <= n && substr(s, i, 1) != "\n") i++; continue }
      if (c == "(") { d++; i++; continue }
      if (c == ")") { if (!d) break; d--; i++; continue }
      if (!d && (c == "\n" || c == ";")) break
      if (!d && c == "|") { if (substr(s, i + 1, 1) != "|") bad = ""; break }
      if (!d && c == "&" && substr(s, i - 1, 1) != ">" && substr(s, i + 1, 1) != ">") break
      if (!d && c == ">") {
        two = substr(s, i + 1, 1) == ">"; op = two ? ">>" : ">"
        t = substr(s, i - 1, 1) ~ /[0-9]/ && substr(s, i - 2, 1) ~ /[ \t]/ ? substr(s, i - 1, 1) : 1
        j = i + length(op); while (substr(s, j, 1) ~ /[ \t]/) j++
        k = j; q = ""
        while (k <= n) { c = substr(s, k, 1); if (c == "\"") q = q == "" ? c : ""; else if (q == "" && c ~ /[ \t\n;|)]/) break; k++ }
        q = ""; c = substr(s, j, k - j)
        if (t == 1 && substr(c, 1, 1) != "&" && c != "/dev/null") {
          if (!two) { bad = c; badline = line } else if (c == bad) bad = "" }
        i = k; continue }
      i++ }
    if (bad != "") print file ":" badline " " bad }
  function whole(   i, n, l, p, m, at, line) {
    n = split(text, l, "\n"); at = 1
    for (i = 1; i <= n; i++) {
      if (l[i] !~ /^[ \t]*#/ && match(l[i], /(^|[^A-Za-z0-9_-])xargs[^|]*[ \t]-P/)) {
        p = RSTART + RLENGTH; m = substr(l[i], p)
        if (m !~ /^[ \t]*1([^0-9]|$)/) judge(text, at + p - 1, i) }
      at += length(l[i]) + 1 } }
  FNR == 1 { if (file != "") whole(); file = FILENAME; text = "" }
  { text = text $0 "\n" }
  END { if (file != "") whole() }' "$@"
}

cd "$root" || exit 1
find bin test -type f \( -path 'bin/*' -o -name '*.bash' -o -name '*.sh' \) ! -name 'parallel-output-test.bash' ! -name '*.edn' ! -name '*.ae' | LC_ALL=C sort > "$T/files"
xargs -d '\n' awk 'FNR == 1 { print FILENAME; nextfile }' < "$T/files" > "$T/read" || bad "a script cannot be read"
xargs -d '\n' grep -l 'xargs' < "$T/files" > "$T/with"
n=$(grep -c . "$T/with")
[ "$n" -gt 50 ] && ok "$n scripts name xargs" || bad "$n scripts name xargs, more than 50 expected: the search is broken"
mapfile -t with < "$T/with"
scan "${with[@]}" > "$T/found" || bad "the scan ended with status $?"
if [ -s "$T/found" ]; then bad "parallel jobs share a file opened by > alone (write > F >> F):"; sed 's/^/     /' "$T/found"
else ok "every file parallel jobs write is opened to append"; fi

# the controls: NAME yes|no TEXT
control() {
  printf '%s\n' "$3" > "$T/$1.bash"; scan "$T/$1.bash" > "$T/$1.out"
  if [ "$2" = yes ]; then [ -s "$T/$1.out" ] && ok "control $1: refused" || bad "control $1: taken, must be refused"
  else [ -s "$T/$1.out" ] && bad "control $1: refused ($(cat "$T/$1.out")), must be taken" || ok "control $1: taken"; fi; }
control plain yes 'xargs -P 4 -I{} bash -c "one {}" < "$l" > "$w/rows.tsv"'
control lines yes $'seq 9 | xargs -n 1 -P "$jobs" bash -c \'\n  one "$1" | cat\n\' _ > "$w/rows.tsv" 2> "$w/err"'
control other yes 'xargs -a "$l" -P 4 one > "$a" >> "$b"'
control nested yes 'x=$(xargs -P 8 one "$(cat "$l")" > "$w/rows")'
control append no 'xargs -P 4 one < "$l" > "$w/rows.tsv" >> "$w/rows.tsv"'
control only-append no 'xargs -P 4 one < "$l" >> "$w/rows.tsv"'
control piped no 'xargs -P 4 one < "$l" | sort > "$w/rows.tsv"'
control one-job no 'xargs -P 1 one < "$l" > "$w/rows.tsv"'
control inside no $'xargs -P 4 -I{} bash -c \'one {} > "$w/{}.out"\' < "$l"'
exit $fail
