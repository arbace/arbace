#!/bin/bash
# gate-tests: light
# A whole run of a core check that finds no record says so and keeps what --record would have written (bin/lib/core/judged.bash's
# record_kept), so that a run of hours isn't made again for its record, and ends with status 1: held to nothing is no pass. Until
# 2026-12-30 it passed without a word.
#  1. bin/lib/core/go's run_go, whole, on made-up rows with a stand-in for the judge: no record: the file kept is what --record then
#     writes; a part of the corpus: nothing kept; with the record: nothing kept; a unit that gave no row: nothing kept, the run fails
#  2. bin/lib/core/haskell-run's hs_record the same, and a run without its record still fails
#  3. the others by their text, whose runs need a corpus: haskell, ocaml, go-run call record_kept; c, c2r and cgo hand --keep to their judge
# Usage: test/gate/first-record-test.bash   (a second, no executable)
set -u
here=$(cd "$(dirname "$0")/../.." && pwd)
mkdir -p "${TMPDIR:-$here/.tmp/tmp}"
t=$(mktemp -d "${TMPDIR:-$here/.tmp/tmp}/first-record.XXXXXX") || exit 2
trap 'rm -rf "${t:?}"' EXIT
bad=0
ok() { echo "ok   $*"; }
no() { bad=$((bad + 1)); echo "FAIL $*"; }
r=$t/root; mkdir -p "$r/bin/lib" "$r/test/core/kernel" "$t/goroot/test" "$t/work"
cp -r "$here/bin/lib/core" "$r/bin/lib/"; cp "$here"/bin/lib/*.bash "$r/bin/lib/"; cp "$here/VERSION" "$r/"

# ---- 1. go: three programs, one refused
printf 'ok\ta.go\nok\tb.go\nok\tc.go\n' > "$t/forms.tsv"
go_run() {  # [ARGS]: the status in $st, the output in $t/out; ROWS the judge's rows
  st=0
  (set +e; root=$r work=$t/work GO_CORE_FORMS=$t/forms ARBACE_GOROOT=$t/goroot
   arbace_tool() { printf '%b' "$ROWS" > "$work/go/rows.tsv"; }
   . "$r/bin/lib/core/go"; run_go "$@") > "$t/out" 2>&1 || st=$?
}
rec=$r/test/core/kernel/go-results.edn kept=$t/work/go/go-results.edn
ROWS='a\tpass\t-\t1\t\nb\trefused\tload\t1\tx\nc\tpass\t-\t1\t\n'
go_run
[ $st = 1 ] && grep -q 'FAIL core.kernel go: NO RECORD test/core/kernel/go-results.edn: this run was held to none; what --record would write is kept' "$t/out" && [ -s "$kept" ] \
  && ok "go, no record: fails by name, and the record kept" || no "go, no record: status $st: $(tail -3 "$t/out" | tr '\n' ' ')"
cp "$kept" "$t/first" 2> /dev/null || : > "$t/first"
go_run --step 2; [ ! -e "$kept" ] && ! grep -q 'NO RECORD' "$t/out" && ok "go --step 2: nothing kept" || no "go --step 2 kept a part's record"
ROWS='a\tpass\t-\t1\t\nb\trefused\tload\t1\tx\n' go_run
[ $st = 1 ] && [ ! -e "$kept" ] && ok "go, a unit with no row: fails, nothing kept" || no "go, a unit with no row: status $st, kept: $(ls "$kept" 2>&1)"
go_run --record; cmp -s "$rec" "$t/first" && [ $st = 0 ] && ok "go --record writes what the first run kept" || no "go --record: status $st, another text than the kept one"
go_run; [ $st = 0 ] && [ ! -e "$kept" ] && ok "go, with its record: held to it, nothing kept" || no "go, with its record: status $st: $(tail -2 "$t/out" | tr '\n' ' ')"

# ---- 2. haskell --run's record
w=$t/work/hs; mkdir -p "$w"
printf 's/a\tequal\tx\tx\tx\tx\tx\t-\tx\t-\t0\ns/b\trefused\t-\tx\tx\tx\tx\tcover:noaot y\tx\t-\t0\n' > "$w/rows.tsv"
hs() { st=0; (set +e; root=$r; . "$r/bin/lib/root-guard.bash"; eval "$(sed -n '/^hs_record() {/,/^}/p' "$r/bin/lib/core/haskell-run")"; hs_record "$w" samples "$@") > "$t/out" 2>&1 || st=$?; }
rec=$r/test/core/kernel/haskell-run-results.edn kept=$w/haskell-run-results.edn
hs "" ""; [ $st = 1 ] && [ ! -e "$kept" ] && grep -q 'NOTHING JUDGED: no record' "$t/out" && ok "haskell --run, a part, no record: fails, nothing kept" || no "haskell --run, a part: status $st: $(cat "$t/out")"
hs "" whole; [ $st = 1 ] && [ -s "$kept" ] && grep -q 'NO RECORD' "$t/out" && ok "haskell --run, whole, no record: fails, the slice's record kept" || no "haskell --run, whole: status $st: $(cat "$t/out")"
[ -e "$rec" ] && no "haskell --run wrote the record without --record"
hs 1 whole; [ $st = 0 ] && cmp -s "$rec" "$kept" && ok "haskell --run --record writes what the first run kept" || no "haskell --run --record: status $st, another text than the kept one"
rm -f "$kept"; hs "" whole; [ $st = 0 ] && [ ! -e "$kept" ] && ok "haskell --run, with its record: nothing kept" || no "haskell --run, with its record: status $st: $(cat "$t/out")"

# ---- 3. the others' text
c=$here/bin/lib/core
for f in haskell ocaml go-run; do grep -q 'record_kept "core.*|| rc=1' "$c/$f" && ok "$f keeps a first run's record and fails" || no "$f: a whole run without a record passes"; done
grep -q 'record:-\$keep' "$here/bin/core-kernel" && grep -q '"--keep"' "$here/arbace/kernel/c.ae" && ok "c keeps a first run's record" || no "c: a first run's record is not kept"
for f in c2r cgo; do grep -q 'record:-\$keep' "$c/$f" && grep -q '"--keep"' "$here/test/core/$f.ae" && grep -q 'NO RECORD' "$here/test/core/$f.ae" \
  && grep -qF '(if (or (seq fails) kept) 1 0)' "$here/test/core/$f.ae" && ok "$f keeps a first run's record and fails" || no "$f: a whole run without a record passes"; done
# python: --record alone runs all its record holds, so a corpus whole fails and keeps nothing, a sample says it (its branch, run)
sed -n '/^  else # (no run but/,/^  fi$/p' "$c/python" | sed '1d;$d' > "$t/py"
py() { which=$1 step=$2 rc=0; . "$t/py" > "$t/out"; }
[ -s "$t/py" ] || no "python: no branch for a missing record"
py aot 1; [ $rc = 1 ] && grep -q 'FAIL core.kernel python: NO RECORD' "$t/out" && ok "python, a corpus whole, no record: fails by name" || no "python, a corpus whole: rc $rc: $(cat "$t/out")"
for a in 'essential 1' 'aot 5'; do py $a; [ $rc = 0 ] && grep -q 'NO RECORD' "$t/out" && ok "python, a sample ($a), no record: said" || no "python ($a): rc $rc: $(cat "$t/out")"; done
[ $bad = 0 ] && echo "first-record-test: ok" || echo "first-record-test: $bad failed"
[ $bad = 0 ]
