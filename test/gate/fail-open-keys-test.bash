#!/bin/bash
# A key is no key when a file it is made from cannot be read (gate-asked-0102): gate_key, gate_rest_key, reader_key (bin/arbace-go),
# the runtime's, the compiled namespaces' and javac's tool's (bin/lib/version.bash, javac-key.bash), bin/diffcheck's and the plan's. A find or a
# sha256sum that failed inside one was asked by nobody: the key was the hash of what was left, in the worst case of nothing. Each
# planted failure refuses with status 1, prints no key and names the file; the same functions without the question print a key.
# A toy checkout; the values where nothing fails are held by gate-key-crops-test and the builds' own tests.
# gate-tests: light (the essential step gate-tests-light, not gate-tests)
set -uo pipefail
here=$(cd "$(dirname "$0")/../.." && pwd)
export TMPDIR=${TMPDIR:-$here/.tmp/tmp}; mkdir -p "$TMPDIR"
t=$(mktemp -d "$TMPDIR/fail-open-keys-test.XXXXXX"); trap 'rm -rf "$t"' EXIT
n=0 fail=0
ok() { n=$((n + 1)); echo "ok   $1"; }
no() { n=$((n + 1)); fail=1; echo "FAIL $1"; }
r=$t/root
for f in arbace/core.ae arbace/lang/RT.ae arbace/repr/java.ae arbace/repr/java/x.ae go/arbace.ae overlay/go/x.ae overlay/jdk/x.ae overlay/jdk/javac/x.ae \
         jdk/edge.edn jdk/forms/x.ae jdk/javac/x.ae x509roots/x bin/lib/x.bash test/java-fixtures/x.ae tamago/goroot/x.ae tools/godump/main.go \
         scheme/psyntax/psyntax.pp.ae seed/arbace-seed-go.tar.xz.sha256 seed/goroot.sha256 bin/arbace-go bin/j2g bin/repr-go bin/build-go bin/jrt \
         bin/seed bin/goi bin/javac-vendor; do
  mkdir -p "$r/$(dirname "$f")"; echo "$f" > "$r/$f"
done
mkdir -p "$t/go" "$t/out" "$t/bin"; echo go-fake > "$t/go/VERSION"; echo arbace/core.ae > "$t/out/aot-reader.loaded"
# a sha256sum that cannot read the file $GONE names (one gone, or unreadable, between the listing and the reading)
real=$(command -v sha256sum)
cat > "$t/bin/sha256sum" <<X
#!/bin/bash
for a; do [ "\$a" != "\${GONE:-}" ] || { echo "sha256sum: \$a: planted" >&2; exit 1; }; done
exec $(printf %q "$real") "\$@"
X
chmod +x "$t/bin/sha256sum"
for f in gate_key gate_rest_key reader_key reader_key_base reader_guard; do sed -n "/^$f() {/,/^}/p" "$here/bin/arbace-go"; done > "$t/fns.bash"
# key NAME [GONE [FNS [VERSION_BASH [JAVAC_KEY_BASH]]]]: NAME's key on the toy checkout, its messages in t/err
key() (
  root=$r dir=$t/out PATH=$t/bin:$PATH GONE=${2:-}; export PATH GONE ARBACE_GOROOT="$t/go"; unset ARBACE_HOST_EXE ARBACE_C2J_CORE
  . "${4:-$here/bin/lib/version.bash}"; . "${5:-$here/bin/lib/javac-key.bash}"; . "${3:-$t/fns.bash}"
  case $1 in arbace_*) "$1" "$r" ;; *) "$1" ;; esac
) 2> "$t/err"
# refused NAME FILE WHAT: status not 0, nothing printed, FILE named
refused() {
  local k st; k=$(key "$1" "${4:-}"); st=$?
  if [ "$st" != 0 ] && [ -z "$k" ] && grep -qF -- "$2" "$t/err" && grep -q "$1: what it hashes could not be read" "$t/err"; then ok "$1: $3: refused, $2 named"
  else no "$1: $3: status $st, printed ${k:-nothing}: $(cat "$t/err")"; fi
}
keys="gate_key gate_rest_key reader_key arbace_runtime_key arbace_aot_key arbace_javac_key arbace_javac_rest_key"
for f in $keys; do k=$(key "$f") && [[ $k =~ ^[0-9a-f]{64}$ ]] && ok "$f: a key where every file is read" || no "$f: no key: $k $(cat "$t/err")"; done
# 1. sha256sum fails on one file of the list
for p in gate_key:go/arbace.ae gate_rest_key:x509roots/x reader_key:jdk/javac/x.ae arbace_runtime_key:jdk/forms/x.ae arbace_aot_key:arbace/core.ae \
         arbace_javac_key:jdk/javac/x.ae arbace_javac_rest_key:overlay/go/x.ae; do refused "${p%%:*}" "${p#*:}" "sha256sum fails on a file" "${p#*:}"; done
# (the loads' record is reader_key's alone, the runtime's key inside the two that hold it)
refused reader_key arbace/core.ae "sha256sum fails on a file of the loads" arbace/core.ae
refused reader_key go/arbace.ae "the runtime's key inside it refused" go/arbace.ae
refused arbace_aot_key go/arbace.ae "the runtime's key inside it refused" go/arbace.ae
# 2. find fails: a directory is gone
without() { mv "$r/$1" "$t/aside"; refused "$2" "${1##*/}" "find's directory gone"; mv "$t/aside" "$r/$1"; }
without tamago/goroot gate_key; without x509roots gate_rest_key; without overlay/jdk/javac reader_key; without go arbace_runtime_key
without tools/godump arbace_javac_key; without overlay arbace_javac_rest_key
# 3. a file named by itself, and the toolchain's VERSION, gone
without bin/jrt gate_key; without seed/goroot.sha256 gate_rest_key
mv "$t/go/VERSION" "$t/aside"; for f in gate_key gate_rest_key arbace_javac_key; do refused "$f" VERSION "the toolchain's VERSION gone"; done; mv "$t/aside" "$t/go/VERSION"
# control: the question taken out (the message's line answers 0): a key of what is left, as until then
sed 's/|| { echo "arbace-go: [a-z_]*: what it hashes.*/|| :/' "$t/fns.bash" > "$t/was.bash"
for f in gate_key gate_rest_key; do
  k=$(key $f bin/jrt "$t/was.bash"); [[ $k =~ ^[0-9a-f]{64}$ ]] && ok "control: $f without the question prints a key" || no "control: $f without the question: $k $(cat "$t/err")"
done
# 4. bin/diffcheck's key: the statement itself, on a toy of the files it names
d=$t/diff; for f in test/diffcheck/driver.ae test/diffcheck/gen.ae test/diffcheck/excluded.edn test/diffcheck/jforms-excluded.edn test/oracle/forms/x \
  test/oracle/driver.ae test/oracle/runner.ae test/j2g/fixtures/x test/j2g/fixtures.edn bin/diffcheck; do mkdir -p "$d/$(dirname "$f")"; echo "$f" > "$d/$f"; done
printf '#!/bin/bash\n[ -z "${NOKEY:-}" ] || { echo "arbace-go: gate_key: planted" >&2; exit 1; }\necho k\n' > "$d/bin/arbace-go"; chmod +x "$d/bin/arbace-go"
sed -n '/^key=\$(/,/^key=.*cut -c1-64)/p' "$here/bin/diffcheck" > "$t/diffkey.bash"
dkey() ( cd "$d" && exe=$d/bin/diffcheck slice='' PATH=$t/bin:$PATH; export PATH GONE="${1:-}" NOKEY="${2:-}"; . "$t/diffkey.bash"; echo "$key" ) 2> "$t/err"
[[ $(dkey) =~ ^[0-9a-f]{64}$ ]] && ok "diffcheck: a key where every file is read" || no "diffcheck: no key: $(cat "$t/err")"
if k=$(dkey test/oracle/runner.ae); then no "diffcheck: sha256sum fails on a file: $k"; else grep -q test/oracle/runner.ae "$t/err" && ok "diffcheck: sha256sum fails on a file: refused, the file named" || no "diffcheck: refused otherwise: $(cat "$t/err")"; fi
if k=$(dkey "" 1); then no "diffcheck: gate_key refused inside it: $k"; else ok "diffcheck: gate_key refused inside it: refused"; fi
rm -r "$d/test/j2g/fixtures"; if k=$(dkey); then no "diffcheck: find's directory gone: $k"; else ok "diffcheck: find's directory gone: refused"; fi
# 5. the planner's hosts.edn (bin/lib/gate-run.bash's plan_inputs): a key refused inside it, or a file it hashes gone, is no plan
g=$t/gr; for f in seed/arbace-seed-go.tar.xz.sha256 seed/goroot.sha256 bin/seed bin/lib/seed-go.bash test/oracle/frozen-jar.sha256; do mkdir -p "$g/$(dirname "$f")"; echo "$f" > "$g/$f"; done
mkdir -p "$g/test/gate" "$t/gov"; : > "$g/test/gate/ancestors-arbace-2026.txt"; echo v > "$t/gov/VERSION"
printf '#!/bin/bash\n[ -z "${NOREST:-}" ] || { echo planted >&2; exit 1; }\necho rest\n' > "$g/bin/arbace-go"; chmod +x "$g/bin/arbace-go"
sed -n '/^plan_inputs() {/,/^}/p; /^tree_find() {/,/^}/p' "$here/bin/lib/gate-run.bash" > "$t/plan.bash"
hosts() ( cd "$g" && set -o pipefail && export root=$g TMPDIR=$t NOREST="${1:-}" ARBACE_GOROOT=$t/gov ARBACE_FROZEN_JAVA_HOME=$t/nojdk; NOJ=${2:-}; gkey=g jkey=j GATE_EXE=$t/none GATE_JAVAC=$t/none
  gate_gcc_id() { echo none; }; arbace_javac_rest_key() { [ -z "$NOJ" ] && echo jrest; }; . "$t/plan.bash"; plan_inputs "$t/plan" ) 2> "$t/err"
hosts && grep -q ':prog-rest "rest"' "$t/plan/hosts.edn" && grep -q ':stage0 "[0-9a-f]\{64\}"' "$t/plan/hosts.edn" && ok "hosts.edn: written where every key is made" || no "hosts.edn: $(cat "$t/err")"
if hosts 1; then no "hosts.edn: gate_rest_key refused inside it: a plan"; else ok "hosts.edn: gate_rest_key refused inside it: no plan"; fi
if hosts "" 1; then no "hosts.edn: arbace_javac_rest_key refused inside it: a plan"; else ok "hosts.edn: arbace_javac_rest_key refused inside it: no plan"; fi
for f in "$g/bin/lib/seed-go.bash" "$g/test/oracle/frozen-jar.sha256" "$t/gov/VERSION"; do
  mv "$f" "$t/aside"; if hosts; then no "hosts.edn: ${f##*/} gone: a plan"; elif grep -q "${f##*/}" "$t/err"; then ok "hosts.edn: ${f##*/} gone: no plan, the file named"; else no "hosts.edn: ${f##*/}: $(cat "$t/err")"; fi; mv "$t/aside" "$f"
done
echo "fail-open-keys-test: $n checks, $([ $fail = 0 ] && echo "all ok" || echo "FAILED")"
exit $fail
