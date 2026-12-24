#!/bin/bash
# repr/go's round trip judge (bin/lib/repr-go/check, under bin/repr-go roundtrip) held to queue 871's rules
# (test/judges/lib.bash), with a stub Go (goroot/bin/go: its build copies the stub gocmp, its list names three packages) and a
# stub gocmp whose results the case sets (a result per package, or `die`: it kills the worker that ran it, which then prints no
# line). Rule 2: every corpus entry has its line. Rule 3: a known level names the status it expects (decision (f), the user
# 2026-12-21: {LEVEL STATUS}, :fail or :error; the form before, a vector of levels, excuses nothing and fails the run, and so
# does a level or status the check does not know), and a level recorded non-pass in the reference keeps its status; the text
# level's known rows {:status S :reason R} (a bare reason excuses nothing). Rule 1 does not apply: gocmp's
# tree level parses both sides (an empty file does not parse: an error), and the text level compares the print with the
# source. JUDGES_BASE=REV: REV's bin/lib/repr-go/check and arbace/repr/go.ae. The review's F2: a run whose first worker
# died has no row at all, and fails as any other entry with no line.
here=$(cd "$(dirname "$0")/../.." && pwd)
. "$here/test/judges/lib.bash"
d=$scratch/go; mkdir -p "$d/goroot/bin" "$d/goroot/src/p1" "$d/goroot/src/p2" "$d/goroot/src/p3" "$d/cand" "$d/out" "$d/r/bin/lib/repr-go" "$d/r/tools/gocmp"
cp "$(base_file bin/lib/repr-go/check)" "$d/r/bin/lib/repr-go/check"; cp "$here/bin/lib/renamed-env.bash" "$here/bin/lib/atomic-build.bash" "$here/bin/lib/root-guard.bash" "$d/r/bin/lib/"; : > "$d/r/VERSION"
cat > "$d/goroot/bin/go" <<'X'
#!/bin/bash
g=$(cd "$(dirname "$0")/.." && pwd)
case $1 in
  build) while [ $# -gt 0 ]; do [ "$1" = -o ] && { mkdir -p "$(dirname "$2")"; cp "$g/../gocmp" "$2"; chmod +x "$2"; }; shift; done ;;
  env) echo go1.27.1 ;;
  list) for p in p1 p2 p3; do echo "$p $g/src/$p"; done ;;
esac
X
cat > "$d/gocmp" <<'X'
#!/bin/bash
a=${@: -2:1}; p=$(basename "$a")
r=$(cat "$STUB_OUT/$p" 2> /dev/null || echo "tree=pass export=pass code=pass")
if [ "$r" = die ]; then kill -9 $PPID; exit 9; fi
echo "RESULT $r"
X
chmod +x "$d/goroot/bin/go" "$d/gocmp"
run() { # STUB-RESULTS [CHECK-OPTION...]: the check's exit status; STUB-RESULTS "P=RESULT;..."
  rm -f "$d/out"/*; local x
  IFS=';' read -ra xs <<< "$1"; for x in "${xs[@]}"; do [ -n "$x" ] && echo "${x#*=}" > "$d/out/${x%%=*}"; done
  STUB_OUT=$d/out ARBACE_GOROOT=$d/goroot "$d/r/bin/lib/repr-go/check" --goos linux --arch amd64 -j 1 --no-tests "${@:2}" "$d/cand" > "$d/log" 2>&1
  echo $?
}
cat > "$d/reference.edn" <<'X'
{:config {:goos "linux" :goarch "amd64" :go "go1.27.1"}
 :levels [:tree :export :code]
 :results
 [
  [:package "p1" {:tree :fail :export :pass :code :pass} "x"]
  [:package "p2" {:tree :pass :export :pass :code :pass} ""]
  [:package "p3" {:tree :pass :export :pass :code :pass} ""]
 ]}
X
printf '{:known\n [\n  [:package "p1" {:tree :fail} "the reason"]\n ]}\n' > "$d/known.edn"
judge "rule 2: p2's comparison dies before its line (p3 never runs)" "$([ "$(run 'p2=die')" != 0 ]; echo $?)"
# the review's F2: the first worker dies, so the run has no row at all (the rows' file is empty)
printf '{:known\n [\n ]}\n' > "$d/known-empty.edn"
judge "rule 2: p1's comparison dies first, the run has no row" "$([ "$(run 'p1=die')" != 0 ]; echo $?)"
judge "rule 2: p1's comparison dies first, the run has no row (--known)" "$([ "$(run 'p1=die' --known "$d/known-empty.edn")" != 0 ]; echo $?)"
rm -f "$d/recorded.edn"
judge "rule 2: p1's comparison dies first, --record writes no reference" "$([ "$(run 'p1=die' --record "$d/recorded.edn")" != 0 ] && [ ! -e "$d/recorded.edn" ]; echo $?)"
judge "rule 3: p1's tree recorded :fail in the reference, now an error" "$([ "$(run 'p1=tree=error export=pass code=pass' --reference "$d/reference.edn")" != 0 ]; echo $?)"
judge "rule 3: p1's tree known as a failure, now an error" "$([ "$(run 'p1=tree=error export=pass code=pass' --known "$d/known.edn")" != 0 ]; echo $?)"
judge "control: p1's tree fails as recorded and known" "$([ "$(run 'p1=tree=fail export=pass code=pass' --reference "$d/reference.edn" --known "$d/known.edn")" = 0 ]; echo $?)"
printf '{:known\n [\n  [:package "p1" {:tree :error} "the reason"]\n ]}\n' > "$d/known-error.edn"
judge "control: p1's tree known as an error ({:tree :error}), an error" "$([ "$(run 'p1=tree=error export=pass code=pass' --known "$d/known-error.edn")" = 0 ]; echo $?)"
# decision (f) with (b) (queue 871's round 3): the form before, a vector of levels, names no status and fails the run, its
# misspelling :tree/fial with it (inert before: no level of that name, never reported); a level or status the check does not
# know fails the run (a misspelled map excused nothing, silently)
kn() { printf '{:known\n [\n  [:package "p1" %s "the reason"]\n ]}\n' "$1" > "$d/known-f.edn"; }
kn '[:tree]'
judge "(f): p1's tree known in the form before ([:tree]) excuses nothing" "$([ "$(run 'p1=tree=fail export=pass code=pass' --known "$d/known-f.edn")" != 0 ] && grep -q 'no status (a vector of levels' "$d/log"; echo $?)"
kn '[:tree/fial]'
judge "(f): the misspelling [:tree/fial] in the form before fails the run" "$([ "$(run '' --known "$d/known-f.edn")" != 0 ]; echo $?)"
kn '{:tree :fial}'
judge "(f): a misspelled status {:tree :fial} fails the run" "$([ "$(run '' --known "$d/known-f.edn")" != 0 ] && grep -q 'the status :fial is no failing status' "$d/log"; echo $?)"
kn '{:tre :fail}'
judge "(f): a misspelled level {:tre :fail} fails the run" "$([ "$(run '' --known "$d/known-f.edn")" != 0 ] && grep -q 'the level :tre is no level' "$d/log"; echo $?)"
judge "control: every package passes" "$([ "$(run '')" = 0 ]; echo $?)"
# the text level (arbace/repr/go.ae, bin/repr-go roundtrip --text): a known row names its status; at REV before 871 its
# judgment was the expression of go.ae's `unknown` binding, taken from REV's file
textj() { # KNOWN DIFFER: the count of the differences the known rows do not expect
  if [ -n "${JUDGES_BASE:-}" ] && ! grep -q '^(defn text-unknown' "$(base_file arbace/repr/go.ae)"; then
    local x; x=$(grep -F 'unknown (remove (fn [[k _]] (contains? known k)) differ)' "$(base_file arbace/repr/go.ae)" | sed 's/^ *unknown //')
    ae -e "(prn (count (let [known $1 differ $2] $x)))" 2>&1 | tail -1
  else # a REV that has text-unknown: its go.ae (textj runs in a subshell, so the overlay is the case's alone)
    judges_overlay arbace/repr/go.ae
    ae -e "(require 'arbace.repr.go) (prn (count (arbace.repr.go/text-unknown $1 $2)))" 2>&1 | tail -1
  fi
}
judge "rule 3: the text level's src/a.go known as a difference, now not printed" "$([ "$(textj '{"src/a.go" {:status :differs :reason "r"}}' '[["src/a.go" :missing]]')" = 1 ]; echo $?)"
judge "control: the text level's src/a.go known as a difference, differs at line 12" "$([ "$(textj '{"src/a.go" {:status :differs :reason "r"}}' '[["src/a.go" 12]]')" = 0 ]; echo $?)"
judge "(b) and (f): the text level's src/a.go known by a bare reason (the form before) excuses nothing" "$([ "$(textj '{"src/a.go" "r"}' '[["src/a.go" 12]]')" = 1 ]; echo $?)"
s=$( (judges_overlay arbace/repr/go.ae; ae -e "(require 'arbace.repr.go) (prn (mapv first (arbace.repr.go/text-known-bad {\"src/a.go\" {:status :mising :reason \"r\"} \"src/b.go\" \"r\" \"src/c.go\" {:status :missing :reason \"r\"}})))" 2>&1 | tail -1) )
judge "(f): the text level's misspelled status :mising and a bare reason are rows it cannot hold ($s)" "$([ "$s" = '["src/a.go" "src/b.go"]' ]; echo $?)"
# memo-sweep-1224: goi's kept escape tags follow the forms of the package's imports, and no fault is kept (its mutant)
ARBACE_PATH=$here/test:$apath "$exe" -m repr.go.escape-tags-test "$d/escape" > "$d/out.escape" 2>&1; rc=$?; grep '^FAIL' "$d/out.escape"
judge "goi's kept escape tags are those of the forms they are read for (repr.go.escape-tags-test)" "$rc"
judges_end
