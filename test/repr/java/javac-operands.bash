#!/bin/bash
# javac on Arbace's operands (overlay/jdk/javac/jdk.compiler/jdk/internal/jrt/javac/Main.java; the user's ruling of 2026-12-18,
# test/java/divergences.edn's :javac-operand-directory retired by it): an operand that is neither a .java file nor a class name
# (javac's Option.SOURCEFILE) is javac's invalid flag, a .java operand that is no regular file javac's "not a file", each
# reported as javac's Arguments reports a bad command line (the error, then javac's usage: status 2, nothing compiled), on
# javac's tool executable (bin/repr-java javac, REPR_JAVA_EXE). Its failing-first control is the tool before the ruling: "//"
# reached the file manager, whose PathFileObject refused the directory with an uncaught IllegalArgumentException ("directories
# not supported", status 1). Run by bin/repr-java check (bin/lib/repr-java/check, step 6); writes only under TMPDIR.
# Usage: test/repr/java/javac-operands.bash   (exit 0 when every case passes)
set -u
src=$(cd "$(dirname "$0")/../../.." && pwd)
mkdir -p "${TMPDIR:-$src/.tmp/tmp}"
t=$(mktemp -d "${TMPDIR:-$src/.tmp/tmp}/javac-operands.XXXXXX") || exit 2
[ -n "${KEEP:-}" ] || trap 'rm -rf "$t"' EXIT
cd "$t" || exit 2
mkdir -p dir.java out
printf 'class T { }\n' > T.java
printf 'notes\n' > my-notes.txt
n=0 bad=0
ok() { n=$((n + 1)); echo "ok   $*"; }
no() { n=$((n + 1)); bad=$((bad + 1)); echo "FAIL $*"; }
empty_arg= # javac's message for "": the flag's text, none, after "invalid flag: "
usage='Usage: javac <options> <source files>
use --help for a list of possible options'

# case NAME WANT-STATUS WANT-STDERR ARGS...: javac's run in $t, its status and stderr (every line) as javac's command line gives
case_() {
  local name=$1 want=$2 err=$3 st; shift 3
  rm -rf out; mkdir out
  "$src/bin/repr-java" javac -d out "$@" > "$name.out" 2> "$name.err"; st=$?
  if [ "$st" = "$want" ] && [ "$(cat "$name.err")" = "$err" ]; then ok "$name: status $st"
  else no "$name: status $st (want $want), stderr: $(head -3 "$name.err" | tr '\n' '|')"; fi
}
case_ slashes 2 "error: invalid flag: //
$usage" T.java //
[ ! -e out/T.class ] && ok "slashes: nothing compiled" || no "slashes: out/T.class written (javac stops at the command line)"
case_ text-file 2 "error: invalid flag: my-notes.txt
$usage" my-notes.txt
case_ empty 2 "error: invalid flag: ${empty_arg}
$usage" ""
case_ directory 2 "error: not a file: dir.java
$usage" dir.java
case_ source 0 "" T.java
[ -f out/T.class ] && ok "source: out/T.class" || no "source: no out/T.class"

echo "javac-operands: $((n - bad)) of $n passed"
[ "$bad" = 0 ]
