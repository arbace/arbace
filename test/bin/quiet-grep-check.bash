#!/bin/bash
# No pipe into a quiet grep in the repository's shell files: WRITER | grep -q X under pipefail answers "no" now and then though X is there
# (bin/lib/core/ask.bash's header), and out_has and out_lacks ask the same of the whole output; for a variable's text, or a writer whose
# failure may count as "no", grep -q X <<< "$(WRITER)". The rule holds for every such pipe, also where the writer writes one line, or
# pipefail is not in force today: one rule a line search can hold, where "can it go wrong here" needs a reader (tools/pipe-search is that).
# The places that stay are lines of LIST: FILE, a tab, the pipe's text (a part of its line, one place each), a tab, the reason. A pipe that
# is not in LIST fails, and so does a line of LIST that names none. Two more fail: `! out_has` and `! out_lacks`, which make a pass of "no
# answer", and a file that names out_has, out_lacks or sift and never bin/lib/core/ask.bash.
# None is a grep whose patterns are the pipe (-f -): it reads all. Not seen: a function behind the pipe that leaves early
# (f() { grep -q X; }; W | f), a name in a variable, and the readers head, sed q, grep -m and awk's exit, whose place in a pipe is a take,
# not a question (sed -n 1p there).
# Usage: test/bin/quiet-grep-check.bash [--root DIR] [--list LIST] [FILE...]
#        the FILEs, or every shell file git knows in DIR's bin/, test/ and tools/; DIR this checkout, LIST its test/bin/quiet-grep-allowed.tsv
set -uo pipefail
here=$(cd "$(dirname "$0")" && pwd) root=; list=; files=()
while [ $# -gt 0 ]; do case $1 in --root) root=$2; shift 2 ;; --list) list=$2; shift 2 ;; *) files+=("$1"); shift ;; esac; done
if [ -z "$root" ]; then root=${here%/test/bin}; list=${list:-$here/quiet-grep-allowed.tsv}; fi
[ -d "$root" ] || { echo "quiet-grep-check: no directory $root" >&2; exit 2; }
cd "$root" || exit 2
if [ ${#files[@]} = 0 ]; then
  # shell: named so, or a first line that says so, or (a library without either) under bin/lib and read by a `.`: every file there without
  # an extension
  all=$(git ls-files -- bin test tools) || exit 2
  mapfile -t files < <(while IFS= read -r f; do [ -f "$f" ] && [ ! -L "$f" ] || continue
    case ${f##*/} in *.sh|*.bash) echo "$f" ;; *.*) ;; *) IFS= read -r l < "$f"; case ${l:-} in '#!'*sh|'#!'*sh' '*) echo "$f" ;; '#!'*) ;; *) case $f in bin/*) echo "$f" ;; esac ;; esac ;; esac 2> /dev/null; done <<< "$all")
fi
[ ${#files[@]} -gt 0 ] || { echo "quiet-grep-check: no shell file" >&2; exit 2; }
hits=$(awk '
  function out(   s, g) {                               # the logical line: one hit a pipe
    s = buf
    while (match(s, /\|&?[ \t]*(([A-Za-z_]+=[^ \t]*|command|busybox)[ \t]+)*[efz]?grep([ \t]+[^|;&]*)?[ \t](-[A-Za-z]*q[A-Za-z]*|--quiet|--silent)([ \t;)]|$)/)) {
      # (|| is no pipe: the character before the match)
      g = substr(s, RSTART); sub(/^\|&?/, "", g); sub(/[|;&].*/, "", g)     # the grep, to the next command
      if ((RSTART == 1 || substr(s, RSTART - 1, 1) != "|") && g !~ /[ \t]-[A-Za-z]*f[ \t]*-([ \t)]|$)/) print fn "\tpipe\t" at "\t" buf
      s = substr(s, RSTART + RLENGTH - 1)
    }
    if (match(buf, /(^|[ \t;&|(])![ \t]+(out_has|out_lacks)[ \t].*[ \t]--[ \t]/)) print fn "\tnot\t" at "\t" buf
    if (match(buf, /(^|[ \t;&|({])(out_has|out_lacks|sift)[ \t]+[^() \t]/) && !(fn in asks)) asks[fn] = at "\t" buf
    buf = ""
  }
  FNR == 1 { if (buf != "") out(); cont = 0; prev = ""; fn = names[++nf] = FILENAME }
  /core\/ask\.bash/ { has[FILENAME] = 1 }
  /^[ \t]*#/ { next }                                   # a comment, inside a joined line too
  { l = $0; sub(/^[ \t]+/, "", l); gsub(/\t/, " ", l)
    if (l ~ /^\|([^|]|$)/ && prev != "") { buf = prev " " l; at = pat } else { buf = (cont ? held " " : "") l; if (!cont) at = FNR }
    # a line that goes on: a backslash or a pipe at its end
    if (buf ~ /\\$/) { held = buf; sub(/\\$/, "", held); cont = 1; prev = ""; next }
    if (buf ~ /(^|[^|])\|$/) { held = buf; cont = 1; prev = ""; next }
    cont = 0; prev = buf; pat = at; out() }
  END { if (buf != "") out()
    for (i = 1; i <= nf; i++) if (names[i] in asks && !(names[i] in has) && names[i] !~ /(^|\/)ask\.bash$/) print names[i] "\tunread\t" asks[names[i]] }' "${files[@]}") || exit 2
list=$list awk -F'\t' '
  BEGIN {
    if (ENVIRON["list"] != "") while ((r = (getline l < ENVIRON["list"])) > 0) { if (l ~ /^#/ || l == "") continue
      if (split(l, a, "\t") != 3) { print "FAIL " ENVIRON["list"] ": not FILE, text, reason: " l; bad++; continue }
      n++; lf[n] = a[1]; lt[n] = a[2] }
    if (r < 0) { print "FAIL no list " ENVIRON["list"]; bad++ } }
  $0 != "" { ok = 0; tot++
      if ($2 == "pipe") for (j = 1; j <= n && !ok; j++) if (!used[j] && lf[j] == $1 && index($4, lt[j])) { used[j] = 1; ok = 1 }
      if (!ok) { bad++; print "FAIL " $1 ":" $3 ": " ($2 == "pipe" ? "a pipe into a quiet grep" : $2 == "not" ? "! before out_has or out_lacks" : "out_has, out_lacks or sift, and no bin/lib/core/ask.bash read") ": " substr($4, 1, 150) } }
  END {
    for (j = 1; j <= n; j++) if (!used[j]) { bad++; print "FAIL the list names a pipe that is not there: " lf[j] ": " lt[j] }
    print "quiet-grep-check: " tot + 0 " found, " n + 0 " in the list, " bad + 0 " failed"; exit bad > 0 }' <<< "$hits"
