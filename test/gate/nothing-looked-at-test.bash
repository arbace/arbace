#!/bin/bash
# gate-tests: light
# The text checks that passed when they looked at nothing (small-tools-1230): bin/markers-check with a git that fails or lists no file; the
# Makefile's check with no script named; bin/provenance-check with a hash missing on both sides, or no java.base pack; bin/records-check
# --hook with a git that fails; claude-md-test's `lacks` of a file that isn't there, and its loops over an empty list; core-inputs-test's
# and load-inputs-test's empty tables; bin/jrt deflate and the c2j-checks of a program that says nothing (2027-01-01). The scripts themselves, or their lines, on made-up trees (left under TMPDIR, a few KB).
# Usage: test/gate/nothing-looked-at-test.bash   (seconds, no executable)
set -u
here=$(cd "$(dirname "$0")/../.." && pwd)
export TMPDIR=${TMPDIR:-$here/.tmp/tmp}; mkdir -p "$TMPDIR"
t=$(mktemp -d "$TMPDIR/nothing-looked-at.XXXXXX") || exit 2
export GIT_CEILING_DIRECTORIES=$t # (a made-up tree is no part of the checkout around it)
bad_n=0
ok() { echo "ok   $*"; }
no() { bad_n=$((bad_n + 1)); echo "FAIL $*"; }
# is NAME WANT STATUS [TEXT]: WANT pass or fail; TEXT in the output, $t/out
is() {
  local g=pass; [ "$3" = 0 ] || g=fail
  if [ "$g" = "$2" ] && { [ -z "${4:-}" ] || grep -qF -- "$4" "$t/out"; }; then ok "$1: $2"
  else no "$1: $g, not $2${4:+ with \"$4\"}: $(tail -2 "$t/out" | tr '\n' ' ')"; fi
}

# ---- markers-check
m() { "$here/bin/markers-check" "$1" > "$t/out" 2>&1; }
mkdir -p "$t/none" "$t/empty" "$t/repo"; git -C "$t/empty" init -q; git -C "$t/repo" init -q; echo a > "$t/repo/a"; git -C "$t/repo" add a
m "$t/repo"; is "markers-check, a file with no marker" pass $?
m "$t/nowhere"; is "markers-check, no directory" fail $? "markers: FAIL"
m "$t/none"; is "markers-check, no git tree" fail $? "markers: FAIL"
m "$t/empty"; is "markers-check, no tracked file" fail $? "no tracked file"
printf '<<<<<<< x\n' > "$t/repo/a"; m "$t/repo"; is "markers-check, a marker" fail $? "markers: FAIL a:1:"

# ---- the Makefile's check
mkdir -p "$t/mk/bin"; printf '#!/bin/bash\n' > "$t/mk/bin/there"; chmod +x "$t/mk/bin/there"
mk() { { printf 'a:\n\t%s\n\n' "$1"; sed -n '/^check-makefile:/,/^$/p' "$here/Makefile"; } > "$t/mk/Makefile"; make -s -C "$t/mk" check-makefile > "$t/out" 2>&1; }
mk 'bin/there x'; is "check-makefile, a script that is there" pass $?
mk 'bin/gone x'; is "check-makefile, one that is not" fail $? "bin/gone"
mk 'true'; is "check-makefile, no script named" fail $? "nothing is looked at"

# ---- provenance-check: the reader's hash and the platform's pin made up
p=$t/prov; mkdir -p "$p/bin/lib/repr-java" "$p/jdk/javac" "$p/jdk/platform" "$p/test/java-fixtures" "$p/test/java/forms" "$p/arbace/repr/java"
cp "$here/bin/provenance-check" "$p/bin/"; cp "$here/bin/lib/tmpdir.bash" "$here/bin/lib/root-guard.bash" "$p/bin/lib/"; cp "$here/VERSION" "$p/"
printf 'repr_java_reader_hash() { echo "%s"; }\nrepr_java_platform() { echo "platform ab"; }\n' '$(cat "$root/hash")' > "$p/bin/lib/repr-java/host.bash"
h() { sha256sum | cut -c1-64; }
prov() { (cd "$p" && "$p/bin/provenance-check") > "$t/out" 2>&1; }
echo aa > "$p/hash"; echo edge > "$p/jdk/edge.edn"; echo pack > "$p/jdk/platform/java.base.decls"
echo 1 > "$p/arbace/repr/java/classfile.ae"; echo 2 > "$p/arbace/repr/java/platform.ae"
jb=$(echo base | h); echo "$jb  java.base" > "$p/jdk/javac/platform.sha256"
for f in jdk/provenance.edn test/java-fixtures/provenance.edn test/java/forms/provenance.edn; do echo '{:repr-java "aa" :jdk "platform ab"}' > "$p/$f"; done
echo "{:repr-java \"aa\" :jdk \"platform ab\" :jdk-edge \"$(h < "$p/jdk/edge.edn")\"}" > "$p/jdk/javac/provenance.edn"
strip=$(cd "$p" && sha256sum arbace/repr/java/classfile.ae arbace/repr/java/platform.ae | h)
pack="{:sha256 \"$(h < "$p/jdk/platform/java.base.decls")\"
 :jdk \"platform ab\"
 :strip \"$strip\"
 :java.base \"$jb\"}"
echo "$pack" > "$p/jdk/platform/provenance.edn"
prov; is "provenance-check, every hash as recorded" pass $?
cp "$p/jdk/javac/provenance.edn" "$t/javac.edn"
echo '{:repr-java "aa" :jdk "platform ab"}' > "$p/jdk/javac/provenance.edn"; mv "$p/jdk/edge.edn" "$t/edge.edn"
prov; is "provenance-check, no edge and none recorded" fail $? "jdk-edge none"
mv "$t/edge.edn" "$p/jdk/edge.edn"; cp "$t/javac.edn" "$p/jdk/javac/provenance.edn"
mv "$p/jdk/platform/provenance.edn" "$t/platform.edn"
prov; is "provenance-check, the pack's provenance gone" fail $? "no jdk/platform/provenance.edn"
mv "$t/platform.edn" "$p/jdk/platform/provenance.edn"; : > "$p/hash"
for f in jdk/provenance.edn test/java-fixtures/provenance.edn test/java/forms/provenance.edn; do echo '{:jdk "platform ab"}' > "$p/$f"; done
sed -i 's/:repr-java "aa" //' "$p/jdk/javac/provenance.edn"
prov; is "provenance-check, no reader's hash and none recorded" fail $? "nothing is compared"

# ---- records-check --hook where git has no repository
k=$t/hook; mkdir -p "$k/bin/lib"; cp "$here/bin/records-check" "$k/bin/"; cp "$here"/bin/lib/*.bash "$k/bin/lib/"; cp "$here/VERSION" "$k/"
(cd "$k" && "$k/bin/records-check" --hook) > "$t/out" 2>&1; is "records-check --hook, git fails" fail $? "nothing is looked at"

# ---- claude-md-test: its functions; its loops' lists, each held by `some`
f=$here/test/docs/claude-md-test.bash
{ grep '^at() ' "$f"; grep '^flat_of() ' "$f"; sed -n '/^lacks() {/,/}$/p' "$f"; grep '^some() ' "$f"; } > "$t/fns"
fns() { (here=$t/none claude=$t/none/CLAUDE.md layout=$t/none/LAYOUT.md fail=0; eval "$(cat "$t/fns")"; "$@"; exit $fail) > "$t/out" 2>&1; }
echo 'a text' > "$t/none/f"
fns lacks f gone; is "claude-md-test, lacks" pass $?
fns lacks f text; is "claude-md-test, lacks what is there" fail $? "still has"
fns lacks nofile text; is "claude-md-test, lacks of no file" fail $? "missing or empty"
fns some list "a b"; is "claude-md-test, a list" pass $?
fns some list ""; is "claude-md-test, an empty list" fail $? "nothing is looked at"
for v in excl tier weekly; do
  grep -qE "^some \"[^\"]+\" \"\\\$$v\"" "$f" && grep -qE "^for [a-z]+ in \\\$$v; do" "$f" && ok "claude-md-test, its loop over $v: held to be of something" || no "claude-md-test, its loop over $v: an empty list says nothing"
done

# ---- core-inputs-test's table, load-inputs-test's files: their lines
bad() { echo "FAIL $1"; fail=1; }
line() { # NAME WANT FILE TEXT: the line of FILE that holds TEXT, run
  local l; l=$(grep -F -- "$4" "$3"); fail=0
  [ -n "$l" ] || { no "$1: no such line in ${3#"$here/"}"; return; }
  (fail=0; here=$t/tab w=$t/tab; eval "$l"; exit $fail) > "$t/out" 2>&1; is "$1" "$2" $?
}
mkdir -p "$t/tab/test/gate"
ci=$here/test/bin/core-inputs-test.bash li=$here/test/bin/load-inputs-test.bash
echo ' {:name core-x}' > "$t/tab/test/gate/steps.edn"; echo a > "$t/tab/tracked"
line "core-inputs-test, a step" pass "$ci" "no step core-*"
line "load-inputs-test, a file" pass "$li" "no tracked file"
echo ' {:name x}' > "$t/tab/test/gate/steps.edn"; : > "$t/tab/tracked"
line "core-inputs-test, no core step" fail "$ci" "no step core-*"
line "load-inputs-test, no file" fail "$li" "no tracked file"

# ---- checks whose program says nothing (2027-01-01): bin/jrt deflate and the c2j-checks in a made-up root (its bin/ the checkout's), the
# host a script that prints what $t/says holds and ends 0, or what the real one would
r=$t/root; mkdir -p "$r/test/jrt" "$r/arbace/c" "$r/arbace/repr/c" "$r/arbace/scheme"; ln -s "$here/bin" "$r/bin"; cp "$here/VERSION" "$r/"
cat > "$t/host" <<'H'
#!/bin/bash
case "$*" in *--control*) cat "$SAYS.control" 2>/dev/null; exit "${SAYS_CONTROL:-0}" ;; esac
cat "$SAYS"; exit 0
H
chmod +x "$t/host"; export ARBACE_HOST_EXE=$t/host SAYS=$t/says
printf '[{:input "a" :sha "1"}\n {:input "b" :sha "2"}]\n' > "$r/test/jrt/deflate-jdk26.edn"
d() { SAYS_CONTROL=$1 "$r/bin/jrt" deflate "$t/host" > "$t/out" 2>&1; }
echo "deflate: 2 of 2 rows equal to the JDK's" > "$t/says"
printf '%s\n' "deflate: differs: a: want 2, got 1" "deflate: 0 of 2 rows equal to the JDK's (the control: crossed digests)" > "$t/says.control"
d 1; is "jrt deflate, every row and the control told" pass $?
d 139; is "jrt deflate, the control killed after its lines" fail $? "wasn't told"
: > "$t/says.control"; d 1; is "jrt deflate, a control that says nothing" fail $? "wasn't told"
echo "deflate: 1 of 1 rows equal to the JDK's" > "$t/says"; d 1; is "jrt deflate, half the rows" fail $? "all 2 rows"
: > "$t/says"; d 1; is "jrt deflate, a program that says nothing" fail $? "all 2 rows"
for f in c repr/c c/cinterp c/a repr/c/b; do echo "(ns x)" > "$r/arbace/$f.ae"; done
c() { "$r/bin/lib/ci/c2j-check" > "$t/out" 2>&1; }
echo "aot: 4 sources compiled, 9 classes; 0 failed" > "$t/says"; c; is "ci's c2j-check, every source" pass $? "ok (4 of 4 sources)"
echo "aot: 3 sources compiled, 9 classes; 0 failed" > "$t/says"; c; is "ci's c2j-check, a source short" fail $? "3 of 4 sources"
printf '%s\n' "aot: not loaded: arbace.c.a no such var" "aot: 4 sources compiled, 9 classes; 0 failed" > "$t/says"; c; is "ci's c2j-check, one not loaded" fail $? "1 not loaded"
: > "$t/says"; c; is "ci's c2j-check, a program that says nothing" fail $? "? of 4 sources"
echo "aot: 0 sources compiled, 0 classes; 0 failed" > "$t/says"; "$r/bin/lib/crops/c2j-check" scheme > "$t/out" 2>&1; is "the crops' c2j-check, its sources gone" fail $? "FAILED: no arbace/"
unset ARBACE_HOST_EXE SAYS
[ $bad_n = 0 ] && echo "nothing-looked-at-test: ok" || echo "nothing-looked-at-test: $bad_n failed"
[ $bad_n = 0 ]
