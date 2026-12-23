#!/bin/bash
# Two `bin/core-kernel managed-compile js run` at once each run their own program, and what they made goes with them (leftovers-1222
# row 41): bin/lib/core/managed-js built every run in .tmp/core-js/mc/prog.d as .tmp/core-js/mc/prog, so that a second run removed the
# first's units under it, or was the program the first then ran. The script as written, in a checkout of stubs: the lowering, the compiler,
# the printer and Go each carry the source's text along, and the program made prints it; run A, linked, waits until run B has ended.
# MANAGED_JS: another copy of the script (main's before the cure, which this test fails). No Arbace executable, seconds.
set -uo pipefail
here=$(cd "$(dirname "$0")/../.." && pwd)
export TMPDIR=${TMPDIR:-$here/.tmp/tmp}; mkdir -p "$TMPDIR"
t=$(mktemp -d "$TMPDIR/managed-js-runs-test.XXXXXX"); trap 'rm -rf "$t"' EXIT
n=0 fail=0
ok() { n=$((n + 1)); echo "ok   $1"; }
no() { n=$((n + 1)); fail=1; echo "FAIL $1"; }
R=$t/root; mkdir -p "$R/bin/lib/core" "$R/bin/lib/repr-js" "$R/goroot/bin" "$R/.tmp/core-js/mod"
cp "${MANAGED_JS:-$here/bin/lib/core/managed-js}" "$R/bin/lib/core/managed-js"; chmod +x "$R/bin/lib/core/managed-js"
: > "$R/bin/lib/tmpdir.bash"; : > "$R/bin/lib/host.bash"
# managed-js sources bin/lib/core/named.bash (judges-named-1223), whose root guard asks for a checkout: its VERSION
cp "$here/bin/lib/root-guard.bash" "$R/bin/lib/"; cp "$here/bin/lib/core/named.bash" "$R/bin/lib/core/"; : > "$R/VERSION"
cat > "$R/bin/lib/tools.bash" <<'X'
arbace_tool() { # -m NS emit ROOT SRC LIST: SRC holds the units' texts; main: nothing
  case $3 in emit) mkdir -p "$5"; cut -f1 "$6" | xargs cat > "$5/text"; sed 's#.*#arbace/jsmc/m1\t1#' "$6" ;; esac
}
X
echo 'jscorp_root() { return 1; }; jscorp_goroot() { echo "$root/goroot"; }' > "$R/bin/lib/repr-js/corpora.bash"
echo 'jsi_exe() { echo none; }; jsi_dir=$root/.tmp' > "$R/bin/lib/repr-js/build.bash"
cat > "$R/bin/lib/core/js" <<'X'
js_goal() { echo sloppy; }; js_shards() { :; }
X
cat > "$R/bin/lib/core/js-run" <<'X'
js_run_units() { cut -f3 "$3" | sed 's/$/\tsloppy\tcore/' > "$1/index.tsv"; : > "$1/imports.missing"; : > "$1/units.tsv"; : > "$1/s/0.lower"; }
js_run_index() { :; }
js_run_clean() { # called where a run starts its program: A waits for B's end
  [ "${WHO:-}" != a ] || { : > "$T/a.linked"; for _ in $(seq 300); do [ ! -f "$T/b.done" ] || break; sleep 0.1; done; }
}
X
cat > "$R/bin/build-go" <<'X'
#!/bin/bash
while [ $# -gt 1 ]; do [ "$1" != --work ] || w=$2; shift; done
mkdir -p "$w/mod/jsmc/prog"; cp "$1/text" "$w/mod/jsmc/prog/"
X
cat > "$R/goroot/bin/go" <<'X'
#!/bin/bash
while [ "$1" != -o ]; do shift; done
{ echo '#!/bin/bash'; echo "echo 'the program of $(cat "$3/text")'"; } > "$2"; chmod +x "$2"
X
chmod +x "$R/bin/build-go" "$R/goroot/bin/go"
echo a > "$t/a.js"; echo b > "$t/b.js"
js() { T=$t WHO=${1:?} MANAGED_JS_NOBUILD=1 MANAGED_JS_JOBS=1 timeout 60 "$R/bin/lib/core/managed-js" "${@:2}"; }
js a run "$t/a.js" > "$t/a.out" 2>&1 & pid=$!
for _ in $(seq 300); do [ ! -f "$t/a.linked" ] || break; sleep 0.1; done
[ -f "$t/a.linked" ] && ok "run A is linked and about to start" || no "run A did not come to its program: $(tail -2 "$t/a.out" | tr '\n' ' ')"
st=0; js b run "$t/b.js" > "$t/b.out" 2>&1 || st=$?
: > "$t/b.done"; wait "$pid"; ast=$?
[ "$st" = 0 ] && [ "$(cat "$t/b.out")" = "the program of b" ] && ok "run B, inside A: its own program" || no "run B: status $st, $(tail -2 "$t/b.out" | tr '\n' ' ')"
[ "$ast" = 0 ] && [ "$(cat "$t/a.out")" = "the program of a" ] && ok "run A, after B: its own program" || no "run A: status $ast, $(tail -2 "$t/a.out" | tr '\n' ' ')"
left=$(ls "$R/.tmp/core-js/mc" | grep -v '^js-build.log$' | tr '\n' ' ')
[ -z "$left" ] && ok "nothing of the two runs is left" || no "left: $left"
js c -o mine "$t/a.js" > "$t/c.out" 2>&1 && [ "$("$R/.tmp/core-js/mc/mine")" = "the program of a" ] && ok "a build: .tmp/core-js/mc/NAME" || no "a build: $(tail -2 "$t/c.out" | tr '\n' ' ')"
echo "managed-js-runs-test: $n checks, $([ $fail = 0 ] && echo "all ok" || echo "FAILED")"
exit $fail
