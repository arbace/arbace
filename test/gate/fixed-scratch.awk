# The fixed work directories of a checkout's .tmp/ that a test makes, writes or removes: prints FILE:LINE PATH, once a path of a file.
# Two copies of such a test at once in one checkout (bin/gate-tests, and the suites gate-reads-test and gate-tests-test run nested) remove
# each other's files. Seen: a name the test gives the checkout (VAR=$(cd "$(dirname ...", VAR=${1:-$here}, VAR=$here), until it gives that name to
# something else; then X=$VAR/.tmp/PATH, used as "$X" by a command that writes, or that path itself so used. A PATH with a $ in it ($$, a
# variable) or of mktemp's XXXXXX is a run's own. Left out: comments, here-documents,
# single-quoted text (what a test writes for its own tree), ${VAR:-DEFAULT}. Not seen: a path computed otherwise, and what a script the test runs does.
# Usage: awk -f test/gate/fixed-scratch.awk TEST...
function flush_file(   v, i) {
  for (i = 1; i <= nu; i++) { v = uv[i]; if ((v in path) && !((v, "said") in said)) { said[v, "said"] = 1; print fn ":" pl[v] " " path[v] } }
  split("", chk); split("", path); split("", pl); split("", said); nu = 0
}
FNR == 1 { if (fn != "") flush_file(); fn = FILENAME; doc = "" }
doc != "" { d = $0; sub(/^\t+/, "", d); if (d == doc) doc = ""; next }
/^[ \t]*#/ { next }
{
  l = $0
  if (match(l, /<<-?[ ]?['"\\]?[A-Za-z_]+/) && substr(l, RSTART, 3) != "<<<") { doc = substr(l, RSTART, RLENGTH); sub(/^<<-?[ ]?['"\\]?/, "", doc) }
  gsub(/'[^']*'/, "QUOTED", l); gsub(/"/, "", l); w = l
  writes = (l ~ /(^|[ \t;&|({])(rm|mkdir|rmdir|mv|cp|ln|touch|tee|install|chmod|tar)[ \t]/ || l ~ />/)
  # the line's assignments, in order
  while (match(w, /(^|[ \t;&({])[A-Za-z_][A-Za-z_0-9]*=[^ \t;&)]*/)) {
    a = substr(w, RSTART, RLENGTH); rest = substr(w, RSTART + RLENGTH); sub(/^[ \t;&({]+/, "", a)
    e = index(a, "="); v = substr(a, 1, e - 1); x = substr(a, e + 1)
    if (x == "$(cd" && rest ~ /^ \$\(dirname /) { chk[v] = 1; w = rest; continue }
    if (match(x, /^\$\{[A-Za-z_0-9]+:-.*\}$/)) { sub(/^\$\{[A-Za-z_0-9]+:-/, "", x); sub(/\}$/, "", x) }
    b = x; sub(/^\$\{?/, "", b); n = match(b, /[^A-Za-z_0-9]/); base = n ? substr(b, 1, n - 1) : b; tail = n ? substr(b, n) : ""; sub(/^\}/, "", tail)
    if (x ~ /^\$/ && (base in chk) && tail == "") chk[v] = 1
    else {
      if (v in chk) delete chk[v]
      if (x ~ /^\$/ && (base in chk) && tail ~ /^\/\.tmp\// && tail !~ /[$?*]|XXXX/ && tail !~ /^\/\.tmp\/tmp\/?$/) { if (!(v in path)) { path[v] = substr(tail, 2); pl[v] = FNR } }
    }
    w = rest
  }
  if (writes) {
    for (v in path) if (l ~ ("\\$(\\{" v "[}:]|" v "([^A-Za-z_0-9]|$))")) uv[++nu] = v
    gsub(/\$\{[A-Za-z_0-9]+:-[^}]*\}/, "DEFAULT", l)
    for (c in chk) {
      w = l
      while (match(w, "\\$(" c "|\\{" c "\\})/\\.tmp/[^ \t;&|)]*")) {
        p = substr(w, RSTART, RLENGTH); w = substr(w, RSTART + RLENGTH); sub(/^[^\/]*\//, "", p)
        if (p !~ /[$?*]|XXXX/ && p !~ /^\.tmp\/tmp\/?$/ && !((p, "p") in said) && l !~ ("=\\$\\{?" c "\\}?/\\.tmp/")) { said[p, "p"] = 1; print FILENAME ":" FNR " " p }
      }
    }
  }
}
END { flush_file() }
