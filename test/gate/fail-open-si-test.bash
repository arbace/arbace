#!/bin/bash
# si's AOT check compares with interpreted runs of its own key (fail-open-1222, main's rule: every step of the final proof must be
# able to fail). The steps: si-essential (`bin/si check --only ...` then `bin/si check --aot --only ...`) and si-aot (`bin/si check
# --aot`). Until now --aot compared with whatever .tmp/si/runs held (an earlier check's, of another key or other programs) and,
# with no .tmp/si/runs, printed a line and passed. Now `bin/si check` stamps its runs (si_runs_stamp: the runs' key, the light
# driver's with programs.edn and scheme/lib, and the ids), and --aot takes them only when si_runs_of finds them of this key and
# holding its programs; else it makes the interpreted runs itself. Planted cases on a stamped directory, no run, no build.
# needs: exe (an Arbace executable: bin/gate-tests passes it as ARBACE_HOST_EXE)
# gate-tests: light (the essential step gate-tests-light, not gate-tests)
set -uo pipefail
here=$(cd "$(dirname "$0")/../.." && pwd)
export ARBACE_HOST_EXE=${ARBACE_HOST_EXE:-$here/target/seed/amd64/arbace}
[ -x "$ARBACE_HOST_EXE" ] || { echo "fail-open-si-test: no executable $ARBACE_HOST_EXE" >&2; exit 2; }
export TMPDIR=${TMPDIR:-$here/.tmp/tmp}; mkdir -p "$TMPDIR"
t=$(mktemp -d "$TMPDIR/fail-open-si-test.XXXXXX"); trap 'rm -rf "$t"' EXIT
# the key over a planted checkout: a file of each kind si_key and si_runs_key read, not the checkout's own (the test judges the
# stamp and what a change of a file does to it, not the drivers' sources)
root=$t/root
mkdir -p "$root"/{bin/lib/build-go,go/arbace/scm,arbace/build,arbace/repr/go,arbace/repr/scheme,test/scheme/si-driver,test/scheme/si,scheme/psyntax,scheme/lib/srfi}
for f in bin/build-go arbace/build/go.ae bin/repr-scheme bin/lib/build-go/a.bash go/arbace/scm.ae go/arbace/scm/a.ae arbace/repr/go.ae arbace/repr/go/a.ae \
  arbace/repr/scheme.ae arbace/repr/scheme/a.ae test/scheme/si-driver/a.ae scheme/psyntax/psyntax.pp.ae test/scheme/si/programs.edn \
  scheme/lib/srfi/a.sls; do echo "$f" > "$root/$f"; done
n=0 fail=0
ok() { n=$((n + 1)); echo "ok   $1"; }
no() { n=$((n + 1)); fail=1; echo "FAIL $1"; }
fn() { sed -n "/^$1() {/,/^}/p" "$2"; }
cp "$here/bin/lib/repr-go-host.bash" "$here/bin/lib/root-guard.bash" "$root/bin/lib/"; echo VERSION > "$root/VERSION" # the printer's part of the key
for f in si_key si_runs_key si_runs_stamp si_runs_of; do eval "$(fn $f "$here/bin/si")"; done

d=$t/runs; mkdir -p "$d"
si_runs_of "$d" a && no "si_runs_of: runs with no stamp taken" || ok "si_runs_of: runs with no stamp (an older check's, or none) are not taken"
si_runs_stamp "$d" a b
si_runs_of "$d" a && si_runs_of "$d" a b && ok "si_runs_of: this key's runs holding the programs are taken" || no "si_runs_of: a stamped run refused"
si_runs_of "$d" a c && no "si_runs_of: a program the runs lack taken" || ok "si_runs_of: a program the runs do not hold refuses them"
si_runs_of "$d" && no "si_runs_of: a part's runs taken for the whole" || ok "si_runs_of: a part's runs are not the whole's"
si_runs_stamp "$d"
si_runs_of "$d" && si_runs_of "$d" z && ok "si_runs_of: the whole list's runs (ALL) hold every program" || no "si_runs_of: ALL refused"
for f in scheme/lib/srfi/a.sls test/scheme/si/programs.edn arbace/repr/scheme/a.ae go/arbace/scm/a.ae test/scheme/si-driver/a.ae arbace/build/go.ae arbace/repr/go/a.ae; do
  echo changed >> "$root/$f"
  si_runs_of "$d" && no "si_runs_of: another key's runs taken ($f changed)" || ok "si_runs_of: runs of another key are not taken ($f changed)"
  si_runs_stamp "$d"
done
si_runs_of "$d" && ok "si_runs_of: stamped again, taken" || no "si_runs_of: runs stamped again refused"
# the wiring: check stamps its runs, --aot compares only with runs si_runs_of takes, else its own; no pass without runs
grep -q 'check_runs si "$root/.tmp/si/runs" ${only\[@\]+"${only\[@\]}"}; si_runs_stamp "$root/.tmp/si/runs"' "$here/bin/si" \
  && grep -q 'if ! si_runs_of "$sruns"' "$here/bin/si" && ! grep -q 'no interpreted runs to compare with' "$here/bin/si" \
  && ok "bin/si: check stamps its runs; --aot takes them by si_runs_of, else makes its own" || no "bin/si: the comparison's runs are not held to their key"

echo "fail-open-si-test: $n checks, $([ $fail = 0 ] && echo "all ok" || echo "FAILED")"
exit $fail
