# c-options-cpp-1223 (main's rulings 1 and 2, built as recommended, not ruled by the user): the options a run test of the C++ run
# corpora is compiled with, as DejaGnu gives them, read by bin/lib/cppi/lists.bash's cppi_dg_rows. Each input line is
# ID<TAB>STD<TAB>PATH (STD the standard before the test's options: the corpus's default or its dg-do selector's); each output line
# ID<TAB>STD0<TAB>FLAGS0<TAB>STD1<TAB>FLAGS1<TAB>WORDS<TAB>PATH:
#   every `dg-options` and `dg-additional-options` directive of PATH in the file's order, its argument quoted ("..."), braced
#   ({...}) or one bare word (`dg-options -w`); dg-options replaces the flags so far (DejaGnu's dg.exp), dg-additional-options
#   appends to them (gcc-defs.exp, libstdc++'s dg-options.exp); a directive with a target selector counts only when the selector
#   holds on the reference host. FLAGS0 the flags with every undecidable directive left out, FLAGS1 with every one counted, the
#   undecidable selectors' unknown names in WORDS (empty when every selector was decided: FLAGS0 = FLAGS1). STD0 and STD1 the
#   standard after them: the last -std=X, or -ansi (g++'s -std=c++98), on the command line's order.
# A selector (DejaGnu's target list: `!`, `&&`, `||`, braces and parentheses, names side by side alternatives) is Kleene's:
# a name is c++ (true), c (false), c++NN / c++NN_only / c++NN_down at STD (target-supports.exp; c++98 and c++03 one dialect),
# a target triple's pattern matched against the reference host's triple (-v triple), or an effective target of -v atoms
# ("name=1 name=0 ...", test/cpp/dg-targets.edn's then test/c/dg-targets.edn's); any other name is unknown.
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

function tokenize(s,   t) {
  ntok = 0; pos = 1
  while (length(s) > 0) {
    if (match(s, /^[ \t]+/)) { s = substr(s, RLENGTH + 1); continue }
    if (match(s, /^(\|\||&&)/) || match(s, /^[!(){}]/) || match(s, /^[^ \t(){}!&|]+/)) {
      tok[++ntok] = substr(s, 1, RLENGTH); s = substr(s, RLENGTH + 1)
    } else { tok[++ntok] = substr(s, 1, 1); s = substr(s, 2) }
  }
  tok[ntok + 1] = ""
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

function glob(p,   r) {
  r = p; gsub(/\./, "\\.", r); gsub(/\+/, "\\+", r); gsub(/\*/, ".*", r); gsub(/\?/, ".", r)
  return triple ~ ("^" r "$")
}

function atomv(w,   v, sfx, y) {
  if (w == "c++") return 1
  if (w == "c") return 0
  if (w ~ /^c\+\+(98|03|0x|11|1y|14|1z|17|2a|20|2b|23|2c|26)(_only|_down)?$/) {
    sfx = w; sub(/^c\+\+[0-9a-z][0-9a-z]/, "", sfx); v = substr(w, 4, 2); y = year(v)
    if (sfx == "_only") return ystd == y
    if (sfx == "_down") return ystd <= y
    return ystd >= y
  }
  if (w ~ /[-*?]/) return glob(w) ? 1 : 0
  if (w in atom) return atom[w]
  unknown = unknown (unknown == "" ? "" : " ") w
  return 2
}

function un(   t, v) {
  t = tok[pos++]
  if (t == "") return 1
  if (t == "!") return knot(un())
  if (t == "(" || t == "{") { v = alt(); if (tok[pos] == ")" || tok[pos] == "}") pos++; return v }
  return atomv(t)
}
function conj(   v, w) {
  v = un()
  while (tok[pos] == "&&") { pos++; w = un(); v = kand(v, w) }
  return v
}
function alt(   v, w, t) {
  v = conj()
  while (1) {
    t = tok[pos]
    if (t == "||") { pos++; w = conj(); v = kor(v, w) }
    else if (pos <= ntok && t != ")" && t != "}" && t != "&&") { w = conj(); v = kor(v, w) }
    else break
  }
  return v
}

function stdof(flags, std,   n, i, a) {
  n = split(flags, a, /[ \t]+/)
  for (i = 1; i <= n; i++) {
    if (a[i] ~ /^-std=/) std = substr(a[i], 6)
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
      tokenize(substr(sel, 7)); v = alt()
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
