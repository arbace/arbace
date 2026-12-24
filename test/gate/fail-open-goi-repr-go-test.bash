#!/bin/bash
# goi's and repr-go's drops (fail-open-3-1222, the sweep's item 5; main's rule: every step of the final proof must be able to fail).
# - bin/goi check --list: an id in neither the run's programs nor the reference was dropped unsaid (missing_rows names only the
#   reference's); now an `unknown:` line, failing as a missing one.
# - repr-go native-check --only: an id of a run corpus with no dump (the helper's nor the loader's) was dropped unsaid; now a
#   MISSING result (arbace.repr.go.annotate/only-unheld).
# - goi annotations reused .tmp/repr-go/forms/CORPUS whenever it existed (another reader's forms, a failed read's part) and dropped
#   the std read's failure; now reused only under its key, else read again, a failure fatal (annotations_forms).
# The blocks of bin/goi, as written, on planted lists and a stub reader; only-unheld on stage 0.
# needs: exe (an Arbace executable: bin/gate-tests passes it as ARBACE_HOST_EXE)
# gate-tests: light (the essential step gate-tests-light, not gate-tests)
set -uo pipefail
here=$(cd "$(dirname "$0")/../.." && pwd)
export ARBACE_HOST_EXE=${ARBACE_HOST_EXE:-$here/target/seed/amd64/arbace}
[ -x "$ARBACE_HOST_EXE" ] || { echo "fail-open-goi-repr-go-test: no executable $ARBACE_HOST_EXE" >&2; exit 2; }
export TMPDIR=${TMPDIR:-$here/.tmp/tmp}; mkdir -p "$TMPDIR"
t=$(mktemp -d "$TMPDIR/fail-open-goi-repr-go-test.XXXXXX"); trap 'rm -rf "$t"' EXIT
n=0 fail=0
ok() { n=$((n + 1)); echo "ok   $1"; }
no() { n=$((n + 1)); fail=1; echo "FAIL $1"; }
g=$here/bin/goi
# --list: the run's programs a.go b.go; the reference's rows a.go c.go; the list a.go c.go z.go
B=$(awk 'index($0, "  # GT8.7: --list FILE, the ids") { on = 1 } on { print } on && /^  fi$/ { exit }' "$g")
printf 'a.go\nb.go\n' > "$t/programs"; printf '[\n ["a.go" :pass ""]\n ["c.go" :pass ""]\n]\n' > "$t/ref.edn"; printf '# ids\na.go\nc.go\nz.go\n' > "$t/ids"
out=$( list=$t/programs cwork=$t ref=$t/ref.edn listf=$t/ids unknown=""; eval "$B"; echo "LIST $(tr '\n' ' ' < "$list")"; printf '%s\n' "$unknown" )
grep -qx 'LIST a.go ' <<< "$out" && grep -qx '   unknown: z.go (in neither this run.s programs nor ref.edn)' <<< "$out" && ! grep -q 'unknown: c.go' <<< "$out" \
  && ok "goi --list: an id in neither the programs nor the reference is an unknown line; the reference's is missing_rows'" || no "goi --list: $out"
grep -q "sed -nE 's/^   (no result|missing|unknown): (\[^ :\]+) \\\\(.\*/\\\\2/p'" "$g" && grep -q 'missing=$(printf .%s\\n%s. "$missing" "$unknown"' "$g" \
  && ok "goi: an unknown id joins the missing lines and failing()" || no "goi: the unknown lines are not failing"
# annotations_forms with a stub reader
eval "$(sed -n '/^annotations_forms_key() {/,/^}/p;/^annotations_forms() {/,/^}/p' "$g")"
R=$t/root; mkdir -p "$R/.tmp/repr-go/forms" "$R/arbace/repr/go" "$R/bin/lib/repr-go" "$R/tools/godump"; echo a > "$R/arbace/repr/go.ae"; echo b > "$R/bin/repr-go"
G=$t/goroot; mkdir -p "$G"; echo go1.27.1 > "$G/VERSION"
cat > "$t/rg" <<X
#!/bin/bash
echo read >> "$t/reads"; mkdir -p "$R/.tmp/repr-go/forms/\$3"; echo forms > "$R/.tmp/repr-go/forms/\$3/p.ae"; exit \${STUB_FAIL:-0}
X
chmod +x "$t/rg"
af() { ( root=$R goroot=$G GOI_REPR_GO=$t/rg; annotations_forms "$1" ) > /dev/null 2>&1; echo $?; }
reads() { wc -l < "$t/reads" 2>/dev/null || echo 0; }
[ "$(af linux-test)" = 0 ] && [ "$(reads)" = 1 ] && af linux-test > /dev/null && [ "$(reads)" = 1 ] && ok "annotations_forms: read once, then reused under its key" || no "annotations_forms: reads $(reads)"
echo c > "$R/arbace/repr/go.ae"; af linux-test > /dev/null; [ "$(reads)" = 2 ] && ok "annotations_forms: the reader changed, read again" || no "annotations_forms: stale forms reused"
sleep 0.01; touch "$R/.tmp/repr-go/forms/linux-test/q.ae"; af linux-test > /dev/null; [ "$(reads)" = 3 ] && ok "annotations_forms: a write since its key, read again" || no "annotations_forms: a rewritten directory reused"
rm -f "$R/.tmp/repr-go/forms/linux-test.goi-key"; [ "$(STUB_FAIL=1 af linux-test)" = 1 ] && [ ! -f "$R/.tmp/repr-go/forms/linux-test.goi-key" ] \
  && [ "$(STUB_FAIL=0 af linux-test; reads)" = "0
5" ] && ok "annotations_forms: a failed read fails, keyless: its part read again, not reused" || no "annotations_forms: a failed read: $(reads)"
grep -q '\[ "$c" = linux-amd64 \] || annotations_forms linux-amd64 || exit 1' "$g" && ok "goi annotations: the std read's failure is fatal" || no "goi annotations: std's read status dropped"
# only-unheld
root=$here; . "$here/bin/lib/tools.bash"
(cd "$here" && arbace_tool -e "(do (require 'arbace.repr.go.annotate)
  (println \"OU\" (pr-str (mapv :key ((resolve 'arbace.repr.go.annotate/only-unheld) \"test\" #{\"test/a.go\" \"test/b.go\" \"test/c.go\" \"amd64/x\"} #{\"a.go\"} #{\"b.go\"}))))
  (println \"ON\" (pr-str ((resolve 'arbace.repr.go.annotate/only-unheld) \"test\" nil #{} #{}))))") > "$t/o" 2>&1
grep -qx 'OU \["c.go"\]' "$t/o" && grep -qx 'ON \[\]' "$t/o" && ok "native-check --only: an id of the corpus with no dump is missing; another corpus's, and a whole run, none" \
  || no "only-unheld: $(grep -E '^O[UN]|rror' "$t/o" | head -3)"
grep -q '(only-unheld nm only (set (keys helper)) jkeys)' "$here/arbace/repr/go/annotate.ae" && ok "check-corpus counts only-unheld's among its missing" || no "check-corpus: only-unheld not wired"
echo "fail-open-goi-repr-go-test: $n checks, $([ $fail = 0 ] && echo "all ok" || echo "FAILED")"
exit $fail
