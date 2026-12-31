# What the core's round trips must have judged (judge-audit-1223): sourced by bin/lib/core/{haskell,ocaml,python,go}, functions
# alone; test/gate/judge-audit-test.bash holds each on planted rows.

# typer_verdict ST DUMP ERR: a program OCaml's typer gave no Lambda: no-dump, refused by the typer's own type error or its error
# form, or crash (a time limit, an exception of another kind); its two throwers of a type error: env.ae and fmt.ae (formats)
typer_verdict() {
  if [ "$1" != 124 ] && { grep -q '^(ocaml/error' "$2" 2> /dev/null || grep -q 'arbace\.repr\.ocaml\.typer\.\(env/type-error\|fmt/fail\) ' "$3" 2> /dev/null; }; then echo no-dump
  else echo crash; fi
}

# round_trip_whole CROP ROWS LIST [REC]: a round trip's rows (ID RESULT CLASS MS DETAIL) after its judge, whose status is 1 on a
# `fail` alone: 1 when
# - a unit of LIST (its first field) has no row, or two, or no unit is listed;
# - a row is refused as `lower` (the lowering threw, no class of its own), `not-read` or `crash` (the checker, the
#   printer or the typer threw), or `invalid` (python: the IR Arbace's own compiler made, refused by its own verifier): a fault, not
#   a refusal by name;
# - no unit passed;
# - REC (the record of a whole run, given for a whole run alone) counts other units, passes or refusals of a class
round_trip_whole() {
  local crop=$1 rows=$2 list=$3 rec=${4:-}
  [ -s "$list" ] || { echo "   FAIL core.$crop: no unit listed"; return 1; }
  [ -f "$rows" ] || { echo "   FAIL core.$crop: the judge left no rows"; return 1; }
  awk -F'\t' -v crop="$crop" -v rec="$rec" '
    function fail(s) { if (++bad <= 40) print "   FAIL core." crop ": " s }
    FILENAME == ARGV[1] { if ($1 != "" && !($1 in want)) { want[$1] = 1; n++ } next }
    { if (!($1 in want)) { fail("a row of no unit listed: " $1); next }
      if ($1 in got) { fail("a second row of " $1); next }
      got[$1] = 1; v[$2]++
      if ($2 == "refused") { c[$3]++; if ($3 == "lower" || $3 == "not-read" || $3 == "crash" || $3 == "invalid") fail($1 ": " $3 ", no refusal by name: " substr($5, 1, 160)) }
      else if ($2 != "pass" && $2 != "fail") fail($1 ": a row of no result: " $2) }
    END {
      for (i in want) if (!(i in got)) miss[++m] = i
      if (m) fail(m " of " n " units listed have no row: " miss[1])
      if (!v["pass"]) fail("no unit passed of " n)
      if (rec != "") {
        while ((getline l < rec) > 0) if (l !~ /^;/) t = t " " l
        r = t; if (sub(/^.*:pass /, "", r)) { if (r + 0 != v["pass"] + 0) fail(v["pass"] + 0 " pass, " r + 0 " recorded") } else fail("no :pass in " rec)
        r = t; sub(/^.*:refused \{/, "", r); sub(/\}.*/, "", r); k = split(r, a, /[ :]+/)
        for (i = 1; i < k; i++) if (a[i] ~ /^[a-z]/) { w[a[i]] = a[i + 1]; if (a[i + 1] + 0 != c[a[i]] + 0) fail(c[a[i]] + 0 " refused as " a[i] ", " a[i + 1] + 0 " recorded") }
        for (x in c) if (!(x in w)) fail(c[x] " refused as " x ", none recorded")
      }
      printf "core.%s: %d units listed, %d pass, %d fail, %d refused, %d with no row\n", crop, n, v["pass"], v["fail"], v["refused"], m
      exit bad > 0
    }' "$list" "$rows"
}

# record_kept WHO REC KEPT: a whole run that found no record REC was held to none: said, with KEPT, the file that holds what --record
# would have written (the runs take hours, and are not to be made again for it). Status 1: a run held to nothing is no pass, for the
# caller's count of failures.
record_kept() {
  echo "   FAIL $1: NO RECORD ${2#"$root/"}: this run was held to none; what --record would write is kept in ${3#"$root/"}"
  return 1
}
