#!/bin/bash
# test/js/census.bash [T262]: the eval level's census (doc/js/SPEC.md §12.3; JS5.9, queue 663). From the corpus, not from
# bin/lib/jsi/check.bash's plan: every file of test262's test/language, test/built-ins, test/annexB and test/harness at the pin
# (T262, default the checkout's test262 at test/js/features.edn's :pin, bin/lib/repr-js/corpora.bash) is a row of
# test/js/check-eval.edn (test262:PATH, and test262-strict:PATH too when the file runs in both modes: no flag raw, noStrict,
# onlyStrict or module), or is outside by a named rule, the first that applies:
#   not-a-test       not a .js file (test262's runners take *.js: JSON modules, binary and text fixtures, and one test file
#                    upstream left without its extension,
#                    language/statements/using/initializer-disposed-at-end-of-each-iteration-of-forofstatementjs: out by the
#                    user's ruling JSS52 (a), as test262's own runners leave it)
#   fixture          a *_FIXTURE.js file (input to its tests)
#   out-of-scope     a feature of test/js/features.edn's :out-of-scope (stage 3, JSS7 (a))
#   pending-NAME     a feature of its :pending, none since JS6T.5 (doc/js/SPEC.md §15.2): Temporal (JSS35 (b)) left it then, its files
#                    rows since JS6T.1 and all run since JS6T.4
#   CanBlockIsFalse  the flag (jsi's main agent can block, JSS39 (a))
# (JS6.4 retired the rule Date, built-ins/Date and annexB/built-ins/Date outside until Date was built: their files are rows.)
# test/intl402 and test/staging are outside whole (§12.3, JSS36 (a)) and counted. Its front matter read by its own reader
# (features and flags, inline or as a list). It prints a table by directory and the files it finds missing (a file in scope
# without its rows) or stray (a test262 row naming no such file, or a row too many); it fails when there is either. Reads
# only; writes nothing.
set -euo pipefail
root=$(cd "$(dirname "$0")/../.." && pwd)
if [ $# -ge 1 ]; then t262=$1
else
  declare -F jscorp_root >/dev/null || . "$root/bin/lib/repr-js/corpora.bash"
  t262=$(jscorp_root test262)
fi
[ -d "$t262/test" ] || { echo "census: no test262 at $t262" >&2; exit 2; }
oos=$(sed -n '/:out-of-scope/,/:pending/p' "$root/test/js/features.edn" | grep -o '^ *{\{0,1\} *"[^"]*"' | tr -d ' {"' | paste -sd, -)
pend=$(sed -n '/:pending/,$p' "$root/test/js/features.edn" | grep -o '{ *"[^"]*"\|^ *"[^"]*"' | tr -d ' {"' | paste -sd, -)
ids=$(mktemp "${TMPDIR:-/tmp}/census.XXXXXX")
trap 'rm -f "$ids"' EXIT
grep -o '^\["test262[^"]*"' "$root/test/js/check-eval.edn" | sed 's/^\["//; s/"$//' > "$ids"
cd "$t262"
{ find test/language test/built-ins test/annexB test/harness test/intl402 test/staging -type f | LC_ALL=C sort; } |
  awk -v oos="$oos" -v pend="$pend" -v IDS="$ids" '
    function fm(path,   line, inf, key, s, n, i, a) {      # FEAT and FLAGS of a file, from its front matter
      FEAT = ""; FLAGS = ""; inf = 0; key = ""
      while ((getline line < path) > 0) {
        sub(/\r$/, "", line)
        if (line ~ /\/\*---/) { inf = 1; continue }
        if (line ~ /---\*\//) break
        if (!inf) continue
        if (line ~ /^(features|flags):/) {
          key = (line ~ /^features/) ? "f" : "l"; s = line; sub(/^[a-z]+: */, "", s)
          if (s ~ /^\[/) { gsub(/\[|\]| /, "", s); add(key, s); key = "" }
          continue
        }
        if (key != "" && line ~ /^ *- /) { s = line; sub(/^ *- */, "", s); gsub(/ /, "", s); add(key, s); continue }
        if (line ~ /^[A-Za-z]/) key = ""
      }
      close(path)
    }
    function add(k, s) { if (k == "f") FEAT = FEAT (FEAT == "" ? "" : ",") s; else FLAGS = FLAGS (FLAGS == "" ? "" : ",") s }
    function has(list, x,   n, i, a) { n = split(list, a, ","); for (i = 1; i <= n; i++) if (a[i] == x) return 1; return 0 }
    function dir(p,   a) { split(p, a, "/"); return a[1] "/" a[2] }
    BEGIN { n = split(oos, o, ","); for (i = 1; i <= n; i++) OOS[o[i]] = 1
            n = split(pend, o, ","); for (i = 1; i <= n; i++) PEND[o[i]] = 1
            nr = split("outside whole,not-a-test,fixture,out-of-scope", RULES, ",")
            for (i = 1; i <= n; i++) RULES[++nr] = "pending-" o[i]
            RULES[++nr] = "CanBlockIsFalse"
            while ((getline id < IDS) > 0) { if (id in ROW) DUP[id] = 1; ROW[id] = 1; NROWS++ } }
    { p = $0; d = dir(p); FILES[d]++
      if (d == "test/intl402" || d == "test/staging") { OUT[d, "outside whole"]++; next }
      why = ""
      if (p !~ /\.js$/) why = "not-a-test"
      else if (p ~ /_FIXTURE\.js$/) why = "fixture"
      if (why == "") {
        fm(p); nf = split(FEAT, fs, ",")
        for (i = 1; i <= nf && why == ""; i++) if (fs[i] in OOS) why = "out-of-scope"
        for (i = 1; i <= nf && why == ""; i++) if (fs[i] in PEND) why = "pending-" fs[i]
        if (why == "" && has(FLAGS, "CanBlockIsFalse")) why = "CanBlockIsFalse"
      }
      if (why != "") { OUT[d, why]++; if (why == "not-a-test" && p !~ /_FIXTURE/ && p ~ /\/[^\/.]+js$/) print "census: not a .js file, out by JSS52 (a) (test262 runs only *.js): " p > "/dev/stderr"; next }
      one = has(FLAGS, "raw") || has(FLAGS, "noStrict") || has(FLAGS, "onlyStrict") || has(FLAGS, "module")
      want1 = "test262:" p; want2 = "test262-strict:" p
      ok = (want1 in ROW) && (one ? !(want2 in ROW) : (want2 in ROW))
      if (ok) { INF[d]++; NR1[d] += one ? 1 : 2; SEEN[want1] = 1; if (!one) SEEN[want2] = 1 }
      else { MISS[d]++; nmiss++; print "census: missing: " p " (" (one ? "one run" : "two runs") "; rows:" ((want1 in ROW) ? " sloppy" : "") ((want2 in ROW) ? " strict" : "") ")"
             if (want1 in ROW) SEEN[want1] = 1; if (want2 in ROW) SEEN[want2] = 1 }
    }
    END {
      for (id in ROW) if (!(id in SEEN)) { nstray++; print "census: stray row: " id }
      for (id in DUP) { nstray++; print "census: duplicate row: " id }
      printf "%-20s %7s %7s %7s %7s  %s\n", "directory", "files", "in", "rows", "missing", "outside (rule: files)"
      split("test/language test/built-ins test/annexB test/harness test/intl402 test/staging", D, " ")
      for (k = 1; k <= 6; k++) { d = D[k]; s = ""
        for (r = 1; r <= nr; r++) if ((d, RULES[r]) in OUT) s = s (s == "" ? "" : ", ") RULES[r] ": " OUT[d, RULES[r]]
        printf "%-20s %7d %7d %7d %7d  %s\n", d, FILES[d], INF[d], NR1[d], MISS[d], s
        tf += FILES[d]; ti += INF[d]; tr += NR1[d]; tm += MISS[d] }
      printf "%-20s %7d %7d %7d %7d\n", "all", tf, ti, tr, tm
      printf "census: %d test262 rows in the record, %d of them the files above, %d stray; %d file(s) missing\n", NROWS, tr, nstray + 0, nmiss + 0
      exit (nmiss + nstray > 0) ? 1 : 0
    }'
