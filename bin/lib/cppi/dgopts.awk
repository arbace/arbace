# c-options-cpp-1223 (main's rulings 1 and 2, built as recommended, not ruled by the user): the options a run test of the C++ run
# corpora is compiled with, as DejaGnu gives them, read by bin/lib/cppi/lists.bash's cppi_dg_rows. Each input line is
# ID<TAB>STD<TAB>PATH (STD the standard before the test's options: the corpus's default or its dg-do selector's); each output line
# ID<TAB>STD0<TAB>FLAGS0<TAB>STD1<TAB>FLAGS1<TAB>WORDS<TAB>PATH:
#   every `dg-options` and `dg-additional-options` directive of PATH in the file's order, its argument quoted ("..."), braced
#   ({...}) or one bare word (`dg-options -w`); dg-options replaces the flags so far (DejaGnu's dg.exp), dg-additional-options
#   appends to them (gcc-defs.exp, libstdc++'s dg-options.exp); a directive with a target selector counts only when the selector
#   holds on the reference host. FLAGS0 the flags with every undecidable directive left out, FLAGS1 with every one counted, the
#   undecidable selectors' unknown names in WORDS (empty when every selector was decided: FLAGS0 = FLAGS1). STD0 and STD1 the
#   standard after them: the last -std=X or --std=X (g++'s driver reads --std= as -std=), or -ansi (g++'s -std=c++98), on the
#   command line's order.
# A selector is read as target-supports-dg.exp's dg-process-target-1 reads it (gcc-15.2.0/gcc/testsuite/lib, 619-760), each
# value Kleene's (true, false, unknown): `target WORD` an effective-target keyword, `target {E}` E's selector_expression (`! A`,
# `A && B` or `A || B`, of two or three elements exactly, each operand one word or a braced expression; one braced word that
# word again, `target WORD`: the reader's CP1R), and any other list (`target A B`, `{ A B }`, `{ A && B && C }`) a target list,
# whose words are triples' patterns matched against the reference host's triple (-v triple), true when one matches, never a
# keyword. A keyword is c++ (true), c (false), c++NN,
# c++NN_only or c++NN_down at the flags so far (target-supports.exp's check-flags: the -std= words of the flags so far, neither
# -ansi nor --std=, else the run's own STD; c++98 and c++03 one dialect; c++NN when one of NN or later is there, _only when NN's
# is, _down when one of NN or earlier is), an effective target of -v atoms ("name=1 name=0 ...", test/cpp/dg-targets.edn's then
# test/c/dg-targets.edn's), or a word with a dash or a wildcard a triple's pattern; any other word is unknown.
# An error (a directive of another form, a selector that is not `target`) is printed as `ERROR<TAB>ID<TAB>WHY` for the caller.

function trim(s) { sub(/^[ \t]+/, "", s); sub(/[ \t]+$/, "", s); return s }

# the braced text starting at s's first character `{`, its braces matched: the text inside, its length in blen
function braced(s,   i, c, d) {
  d = 0
  for (i = 1; i <= length(s); i++) {
    c = substr(s, i, 1)
    if (c == "{") d++
    else if (c == "}") { d--; if (d == 0) { blen = i; return substr(s, 2, i - 2) } }
  }
  blen = -1; return ""
}

# a Tcl list's elements (DejaGnu's lindex and llength): whitespace apart, a braced element its text inside the matched braces, a
# quoted one its text inside the quotes; into el[d, 1..n] at depth d, their count returned
function elems(s, d,   n, c, k) {
  n = 0
  while (1) {
    sub(/^[ \t\n]+/, "", s)
    if (s == "") break
    c = substr(s, 1, 1)
    if (c == "{") { el[d, ++n] = braced(s); if (blen < 0) { el[d, n] = substr(s, 2); s = "" } else s = substr(s, blen + 1) }
    else if (c == "\"") { k = index(substr(s, 2), "\""); if (k == 0) { el[d, ++n] = substr(s, 2); s = "" } else { el[d, ++n] = substr(s, 2, k - 1); s = substr(s, k + 2) } }
    else { match(s, /^[^ \t\n]+/); el[d, ++n] = substr(s, 1, RLENGTH); s = substr(s, RLENGTH + 1) }
  }
  return n
}

function knot(v) { return v == 2 ? 2 : 1 - v }
function kand(a, b) { return (a == 0 || b == 0) ? 0 : ((a == 2 || b == 2) ? 2 : 1) }
function kor(a, b) { return (a == 1 || b == 1) ? 1 : ((a == 2 || b == 2) ? 2 : 0) }

function year(s) {
  if (s ~ /(98|03)$/) return 1998
  if (s ~ /(11|0x)$/) return 2011
  if (s ~ /(14|1y)$/) return 2014
  if (s ~ /(17|1z)$/) return 2017
  if (s ~ /(20|2a)$/) return 2020
  if (s ~ /(23|2b)$/) return 2023
  if (s ~ /(26|2c)$/) return 2026
  return -1
}

# DejaGnu's istarget: Tcl's string match of the pattern p against the reference host's triple (* and ? its wildcards)
function glob(p,   r, i, c) {
  r = ""
  for (i = 1; i <= length(p); i++) {
    c = substr(p, i, 1)
    if (c == "*") r = r ".*"
    else if (c == "?") r = r "."
    else if (c ~ /[A-Za-z0-9_-]/) r = r c
    else r = r "[" c "]"
  }
  return triple ~ ("^" r "$")
}

# the -std= years of the flags so far (check-flags reads -std= words alone: neither -ansi nor --std=), or the run's own
# standard's when they have none (g++-dg.exp's tool flags; cxx_default C++17)
function stdyears(flags,   n, i, a, s) {
  s = ""
  n = split(flags, a, /[ \t]+/)
  for (i = 1; i <= n; i++) if (a[i] ~ /^-std=/ && year(substr(a[i], 6)) > 0) s = s " " year(substr(a[i], 6))
  return s == "" ? " " ystd : s
}
# c++NN, c++NN_only and c++NN_down (target-supports.exp): c++NN_only when a -std= of NN's dialect is among the flags, c++NN when
# one of NN or later is, c++NN_down when one of NN or earlier is
function dialect(ys, y, sfx,   n, i, a) {
  n = split(ys, a, " ")
  for (i = 1; i <= n; i++) {
    if (sfx == "_only" && a[i] + 0 == y) return 1
    if (sfx == "_down" && a[i] + 0 <= y) return 1
    if (sfx == "" && a[i] + 0 >= y) return 1
  }
  return 0
}

# an effective-target keyword's operand (dg-process-target-1): c++ (true), c (false), c++NN at the flags so far (both
# countings: unknown when they differ), the atoms' table; a word no table names is a target triple when it has a wildcard or
# a dash, else unknown
function word(w,   v, sfx, y, a, b) {
  if (w == "c++") return 1
  if (w == "c") return 0
  if (w ~ /^c\+\+(98|03|0x|11|1y|14|1z|17|2a|20|2b|23|2c|26)(_only|_down)?$/) {
    sfx = w; sub(/^c\+\+[0-9a-z][0-9a-z]/, "", sfx); y = year(substr(w, 4, 2))
    a = dialect(ys0, y, sfx); b = dialect(ys1, y, sfx)
    if (a == b) return a
    unknown = unknown (unknown == "" ? "" : " ") w
    return 2
  }
  if (w in atom) return atom[w]
  if (w ~ /[-*?]/) return glob(w) ? 1 : 0
  unknown = unknown (unknown == "" ? "" : " ") w
  return 2
}
# a target list (selector_list: `target WORDS` handed back to dg-process-target-1): one word a keyword (word); two or more
# DejaGnu's own dg-process-target's, each word a triple's pattern, never a keyword (the reader's CP1R)
function tlist(s, d,   n, i) {
  n = elems(s, d)
  if (n == 1) return word(el[d, 1])
  for (i = 1; i <= n; i++) if (glob(el[d, i])) return 1
  return 0
}
# selector_opd: one word is dg-process-target-1's (a keyword, else a triple), several a braced expression
function opd(op, d) {
  op = trim(op)
  if (op ~ /[ \t\n]/) return sexpr(op, d + 1)
  if (op == "") return tlist(op, d + 1)
  return word(op)
}
# selector_expression (target-supports-dg.exp): `! A`, `A && B` and `A || B` of two or three elements, any-opts and no-opts
# (the flags', unknown here); any other list a target list
function sexpr(e, d,   n, a, b, o) {
  n = elems(e, d)
  if (n >= 2 && (el[d, 1] == "any-opts" || el[d, 1] == "no-opts")) { unknown = unknown (unknown == "" ? "" : " ") el[d, 1]; return 2 }
  if (n == 2 && el[d, 1] == "!") return knot(opd(el[d, 2], d))
  if (n == 3 && (el[d, 2] == "&&" || el[d, 2] == "||")) {
    o = el[d, 2]; b = el[d, 3]; a = opd(el[d, 1], d)
    return o == "&&" ? kand(a, opd(b, d)) : kor(a, opd(b, d))
  }
  return tlist(e, d)
}
# dg-process-target-1's `target REST`: one word a keyword (or a triple), a braced REST its first element's expression, any other
# REST a target list
function selector(rest) {
  rest = trim(rest)
  if (rest !~ /[ \t\n]/ && rest !~ /^\{/) return rest == "" ? 0 : word(rest)
  if (rest ~ /^\{/ && rest ~ /\}$/) { elems(rest, 0); return sexpr(el[0, 1], 1) }
  return tlist(rest, 0)
}

function stdof(flags, std,   n, i, a) {
  n = split(flags, a, /[ \t]+/)
  for (i = 1; i <= n; i++) {
    if (a[i] ~ /^--?std=/) { std = a[i]; sub(/^--?std=/, "", std) }
    else if (a[i] == "-ansi") std = "c++98"
  }
  return std
}

BEGIN {
  FS = "\t"
  n = split(atoms, as, " ")
  for (i = 1; i <= n; i++) { split(as[i], kv, "="); if (!(kv[1] in atom)) atom[kv[1]] = kv[2] + 0 }
}

{
  id = $1; std = $2; path = $3; ystd = year(std)
  f0 = ""; f1 = ""; words = ""; err = ""
  while ((getline line < path) > 0) {
    gsub(/\t/, " ", line)
    if (!match(line, /\{[ ]*dg-(additional-)?options([ ]|$)/)) continue
    rest = substr(line, RSTART + RLENGTH)
    add = (substr(line, RSTART, RLENGTH) ~ /additional/)
    rest = trim(rest)
    # the argument: quoted, braced or one bare word
    if (substr(rest, 1, 1) == "\"") {
      k = index(substr(rest, 2), "\""); if (k == 0) { err = "an unterminated option string: " line; break }
      arg = substr(rest, 2, k - 1); rest = substr(rest, k + 2)
    } else if (substr(rest, 1, 1) == "{") {
      arg = braced(rest); if (blen < 0) { err = "an unterminated option list: " line; break }
      rest = substr(rest, blen + 1)
    } else {
      match(rest, /^[^ }]*/); arg = substr(rest, 1, RLENGTH); rest = substr(rest, RLENGTH + 1)
    }
    rest = trim(rest)
    v = 1
    if (substr(rest, 1, 1) == "{") {
      sel = trim(braced(rest)); if (blen < 0) { err = "an unterminated selector: " line; break }
      if (sel !~ /^target([ {]|$)/) { err = "a selector that is not a target list: " line; break }
      unknown = ""
      ys0 = stdyears(f0); ys1 = stdyears(f1); v = selector(substr(sel, 7))
      if (v == 2) words = words (words == "" ? "" : " ") unknown
    } else if (rest !~ /^\}/) { err = "a directive of another form: " line; break }
    arg = trim(arg)
    if (v == 1 || v == 2) { if (add) f1 = f1 (f1 == "" ? "" : " ") arg; else f1 = arg }
    if (v == 1) { if (add) f0 = f0 (f0 == "" ? "" : " ") arg; else f0 = arg }
  }
  close(path)
  if (err != "") { print "ERROR\t" id "\t" err; next }
  print id "\t" stdof(f0, std) "\t" f0 "\t" stdof(f1, std) "\t" f1 "\t" words "\t" path
}
