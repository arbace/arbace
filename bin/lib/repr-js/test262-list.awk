# test262's file list with each file's metadata (bin/repr-js corpus list test262; JS0): reads the files named on the command line
# (paths relative to the corpus root, `-v` nothing), writes one TSV row a file:
#   path kind goals neg-phase neg-type async features flags
# kind: test, fixture (*_FIXTURE.js), harness (harness/*). goals: sloppy and strict by default (the test runs twice), strict
# (onlyStrict), sloppy (noStrict), module, raw; "-" for a fixture or a harness file. neg-phase, neg-type: the front matter's
# negative: block, "-" when none. async: "async" or "-". features and flags: comma lists, "-" when none.
# A file whose front matter cannot be parsed is written with goals "?" and one line on the file named by -v bad=FILE:
#   path TAB reason          (no guess: the row says nothing of what it could not read)
# The front matter is the text between a line starting `/*---` and the next line holding `---*/` (INTERPRETING.md): YAML in the
# subset test262 uses: `key: scalar`, `key: [a, b]` (also over several lines), `key:` with `- item` lines, a block scalar (| or >)
# whose indented lines are skipped, and negative:'s `phase:` and `type:` (also as {phase: P, type: T}). POSIX awk (busybox's).

function trim(s) { sub(/^[ \t\r]+/, "", s); sub(/[ \t\r]+$/, "", s); return s }
function unq(s) { s = trim(s); if (s ~ /^".*"$/ || s ~ /^'.*'$/) s = substr(s, 2, length(s) - 2); return s }
function fail(why) { if (reason == "") reason = why }
function additem(key, item) {
  item = unq(item)
  if (item == "") return
  if (key == "flags") {
    if (!(item in okflag)) { fail("unknown flag " item); return }
    flagset[item] = 1; nflags++
    flaglist = flaglist (flaglist == "" ? "" : ",") item
  } else if (key == "features") {
    featlist = featlist (featlist == "" ? "" : ",") item
  }
}
function flowitems(key, txt,    n, a, i) {
  sub(/^\[/, "", txt); sub(/\].*$/, "", txt)
  n = split(txt, a, ",")
  for (i = 1; i <= n; i++) additem(key, a[i])
}
function setneg(k, v) {
  v = unq(v)
  if (k == "phase") { negphase = v } else if (k == "type") { negtype = v }
}
function flowneg(txt,    n, a, i, kv) {
  sub(/^\{/, "", txt); sub(/\}.*$/, "", txt)
  n = split(txt, a, ",")
  for (i = 1; i <= n; i++) {
    kv = trim(a[i])
    if (match(kv, /^[A-Za-z]+[ \t]*:/)) setneg(trim(substr(kv, 1, RLENGTH - 1)), substr(kv, RLENGTH + 1))
    else if (kv != "") fail("bad negative entry " kv)
  }
}

function parse(    i, line, key, val, collecting, buf, tk) {
  cur = ""; collecting = ""
  for (i = 1; i <= nmeta; i++) {
    line = meta[i]
    if (collecting != "") {            # inside a flow list or map that has not closed
      buf = buf " " trim(line)
      if (index(line, collecting == "[" ? "]" : "}") > 0) {
        if (collecting == "[") flowitems(cur, buf); else flowneg(buf)
        collecting = ""
      }
      continue
    }
    if (line ~ /^[ \t\r]*$/ || line ~ /^[ \t]*#/) continue
    if (line !~ /^[ \t]/) {            # a top-level key
      if (!match(line, /^[A-Za-z0-9_-]+:/)) { fail("unparsed line: " trim(line)); cur = ""; continue }
      key = substr(line, 1, RLENGTH - 1); val = trim(substr(line, RLENGTH + 1)); cur = key
      sub(/[ \t]+#.*$/, "", val)
      if (key == "flags" || key == "features" || key == "includes" || key == "locale") {
        if (val == "") continue
        if (val ~ /^\[/) {
          if (val ~ /\]/) flowitems(key, val); else { collecting = "["; buf = val }
        } else if (key == "flags") fail("flags is not a list: " val)
        else if (key == "features") fail("features is not a list: " val)
      } else if (key == "negative") {
        if (val == "") continue
        if (val ~ /^\{/) {
          if (val ~ /\}/) flowneg(val); else { collecting = "{"; buf = val }
        } else fail("negative is not a block: " val)
      }
      continue
    }
    # an indented line: belongs to cur
    if (cur == "flags" || cur == "features" || cur == "includes" || cur == "locale") {
      if (match(line, /^[ \t]+-[ \t]*/)) additem(cur, substr(line, RLENGTH + 1))
      else fail("unparsed line under " cur ": " trim(line))
    } else if (cur == "negative") {
      if (match(line, /^[ \t]+(phase|type)[ \t]*:/)) {
        tk = trim(substr(line, 1, RLENGTH - 1)); setneg(tk, substr(line, RLENGTH + 1))
      } else fail("unparsed line under negative: " trim(line))
    }                                   # any other key: a block scalar's or a mapping's line, skipped
  }
  if (collecting != "") fail("unterminated " collecting " in " cur)
}

function flush(    kind, goals, async, neg, p, t, f, ft) {
  if (path == "") return
  kind = (path ~ /^harness\//) ? "harness" : ((path ~ /_FIXTURE\.js$/) ? "fixture" : "test")
  reason = ""; flaglist = ""; featlist = ""; negphase = ""; negtype = ""; delete flagset; nflags = 0
  if (state == 2) {
    parse()
  } else if (state == 1) {
    fail("front matter not closed (no ---*/)")
  } else if (kind == "test") {
    fail("no front matter")
  }
  if (reason == "" && kind == "test") {
    if (negphase != "" && negphase !~ /^(parse|resolution|runtime)$/) fail("unknown negative phase " negphase)
    if ((negphase == "") != (negtype == "")) fail("negative needs both phase and type")
    if (("onlyStrict" in flagset) && ("noStrict" in flagset)) fail("onlyStrict and noStrict")
  }
  if (kind != "test" && reason == "") goals = "-"
  else if (reason != "") goals = "?"
  else if ("module" in flagset) goals = "module"
  else if ("raw" in flagset) goals = "raw"
  else if ("onlyStrict" in flagset) goals = "strict"
  else if ("noStrict" in flagset) goals = "sloppy"
  else goals = "sloppy,strict"
  async = ("async" in flagset) ? "async" : "-"
  if (reason != "") {
    if (bad != "") print path "\t" reason >> bad
    print path "\t" kind "\t?\t-\t-\t-\t-\t-"
  } else {
    print path "\t" kind "\t" goals "\t" (negphase == "" ? "-" : negphase) "\t" (negtype == "" ? "-" : negtype) "\t" async "\t" (featlist == "" ? "-" : featlist) "\t" (flaglist == "" ? "-" : flaglist)
  }
}

BEGIN {
  n = split("onlyStrict noStrict module raw async generated CanBlockIsFalse CanBlockIsTrue non-deterministic", fl, " ")
  for (i = 1; i <= n; i++) okflag[fl[i]] = 1
}
FNR == 1 {
  flush()
  path = FILENAME; state = 0; nmeta = 0; delete meta
}
state == 0 && /^\/\*---/ { state = 1; sub(/^\/\*---/, ""); if ($0 !~ /^[ \t\r]*$/) meta[++nmeta] = $0; next }
state == 1 {
  if (index($0, "---*/") > 0) { state = 2; nextfile }
  meta[++nmeta] = $0; next
}
END { flush() }
