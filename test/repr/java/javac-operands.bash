#!/bin/bash
# javac on Arbace's command line (overlay/jdk/javac/jdk.compiler/jdk/internal/jrt/javac/Main.java; the user's ruling of
# 2026-12-18, test/java/divergences.edn's :javac-operand-directory retired by it), on javac's tool executable (bin/repr-java
# javac, REPR_JAVA_EXE):
# - an operand that is neither a .java file nor a class name (javac's Option.SOURCEFILE) is javac's invalid flag, a .java
#   operand that is no regular file javac's "not a file", one that does not exist
#   javac's "file not found", each reported as javac's Arguments reports a bad command line
#   (the error, then javac's usage: status 2, nothing compiled);
# - an option's value is never an operand (java-javac-1220's second round: the wrapper's option sets are javac's Option
#   table's 45 names that take the next argument, a --NAME also as --NAME=VALUE, none left javac's req.arg): -h and -s
#   served, javac's file manager's options the wrapper does not serve (-processorpath, -bootclasspath, ...) refused as
#   "unsupported on Arbace", javac's other options (--module) handed to javac with their value;
# - an option javac does not know (Option.lookup's none) is javac's invalid flag in the command line's order, and an option
#   javac's API refuses is reported once, as javac's command line reports it, its usage after (java-javac-1220's fix round:
#   before it, "-foo // T.java" named "//", and "-foo T.java" printed "error: error: invalid flag: -foo" with no usage);
# - the fix round's lows: -Xstdout FILE served (the diagnostics to FILE), -d, -s or -h naming a file javac's "not a
#   directory", a missing operand named by its normalized path, --module with no operand handed to javac.
# Its failing-first control is the tool before the ruling: "//" reached the file manager, whose PathFileObject refused the
# directory with an uncaught IllegalArgumentException ("directories not supported", status 1), and before the second round
# -h DIR's DIR was an operand. Run by bin/repr-java check (bin/lib/repr-java/check, step 6); writes only under TMPDIR.
# Usage: test/repr/java/javac-operands.bash   (exit 0 when every case passes)
set -u
src=$(cd "$(dirname "$0")/../../.." && pwd)
mkdir -p "${TMPDIR:-$src/.tmp/tmp}"
t=$(mktemp -d "${TMPDIR:-$src/.tmp/tmp}/javac-operands.XXXXXX") || exit 2
[ -n "${KEEP:-}" ] || trap 'rm -rf "$t"' EXIT
cd "$t" || exit 2
mkdir -p dir.java out lib
printf 'class T { }\n' > T.java
printf 'class N { native void f(); }\n' > N.java
printf 'public class L { }\n' > L.java
printf 'class UsesL { L l; }\n' > UsesL.java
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
  rm -rf out hdr gen; mkdir out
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
case_ missing 2 "error: file not found: Missing.java
$usage" T.java Missing.java

# the options' values (javac's Option table): -h DIR and -s DIR served (no header for a class without native methods, one
# for N's), never an operand
case_ header-dir 0 "" -h hdr T.java
[ -f out/T.class ] && [ ! -e hdr/T.h ] && ok "header-dir: out/T.class, no header" || no "header-dir: $(ls -R out hdr 2>&1 | tr '\n' ' ')"
case_ header-native 0 "" -h hdr N.java
[ -f hdr/N.h ] && grep -q 'Java_N_f' hdr/N.h && ok "header-native: hdr/N.h declares Java_N_f" || no "header-native: no hdr/N.h with Java_N_f"
case_ source-dir 0 "" -s gen T.java
[ -f out/T.class ] && ok "source-dir: out/T.class" || no "source-dir: no out/T.class"
# javac's file manager's options the wrapper does not serve: refused, the value with them
case_ processorpath 2 "error: unsupported on Arbace: -processorpath pp" -processorpath pp T.java
case_ bootclasspath 2 "error: unsupported on Arbace: -bootclasspath bcp" -bootclasspath bcp T.java
case_ processor-path-eq 2 "error: unsupported on Arbace: --processor-path pp" --processor-path=pp T.java
# --NAME=VALUE of an option the wrapper parses: the class path lib (L compiled into it first)
"$src/bin/repr-java" javac -d lib L.java > lib.out 2>&1 && [ -f lib/L.class ] || no "class-path-eq: L.java not compiled into lib: $(head -2 lib.out | tr '\n' '|')"
case_ class-path-eq 0 "" --class-path=lib UsesL.java
# javac's --module with its value, handed to javac: javac's own check of -m (the API's status, 1 and its count, where javac's
# command line exits 2: the first line judged)
rm -rf out; mkdir out
"$src/bin/repr-java" javac -d out --module m T.java > module.out 2> module.err; st=$?
if [ "$st" != 0 ] && [ "$(head -1 module.err)" = "error: module source path must be specified if -m option is used" ] && ! grep -q 'invalid flag' module.err
then ok "module: status $st, javac's -m check"; else no "module: status $st, stderr: $(head -3 module.err | tr '\n' '|')"; fi
# an option's value missing (javac's req.arg, its primary name)
case_ no-value 2 "error: --class-path requires an argument
$usage" T.java -cp

# an option javac does not know: javac's invalid flag, judged before the arguments after it (Arguments.doProcessArgs)
case_ unknown-first 2 "error: invalid flag: -foo
$usage" -foo // T.java
case_ unknown 2 "error: invalid flag: -foo
$usage" -foo T.java
[ ! -e out/T.class ] && ok "unknown: nothing compiled" || no "unknown: out/T.class written (javac stops at the command line)"
# an argument starting with '-' that Option.SOURCEFILE matches is a source file (Option.lookup over every option)
case_ dash-source 2 "error: file not found: -x.java
$usage" -x.java
# an option javac's API refuses (a bad value: Option.SOURCE's InvalidValueException): the error once, then the usage
case_ api-refusal 2 "error: invalid source release: 99
$usage" -source 99 T.java
# -Xstdout FILE: javac's Log writes to FILE from there on (Option.XSTDOUT), nothing to stderr
rm -f log.txt
case_ xstdout 2 "" -Xstdout log.txt //
[ "$(cat log.txt 2>&1)" = "error: invalid flag: //
$usage" ] && ok "xstdout: log.txt holds the error and the usage" || no "xstdout: log.txt: $(head -3 log.txt 2>&1 | tr '\n' '|')"
rm -f log.txt
case_ xstdout-compiles 0 "" -Xstdout log.txt T.java
[ -f out/T.class ] && [ -f log.txt ] && ok "xstdout-compiles: out/T.class, log.txt made" || no "xstdout-compiles: $(ls out log.txt 2>&1 | tr '\n' ' ')"
# a FILE that cannot be opened: javac's error.writing.file and the usage (the IOException's text is the runtime's: the first
# line's head judged)
rm -rf out; mkdir out
"$src/bin/repr-java" javac -d out -Xstdout nodir/log.txt T.java > xstdout-bad.out 2> xstdout-bad.err; st=$?
if [ "$st" = 2 ] && head -1 xstdout-bad.err | grep -q '^error: error writing nodir/log\.txt; ' && [ "$(tail -2 xstdout-bad.err)" = "$usage" ]
then ok "xstdout-bad: status 2, error writing nodir/log.txt"; else no "xstdout-bad: status $st, stderr: $(head -3 xstdout-bad.err | tr '\n' '|')"; fi
# -d, -s or -h naming an existing file that is no directory: javac's checkDirectory, no usage (a later -d replaces case_'s)
case_ d-file 2 "error: not a directory: T.java" -d T.java T.java
case_ s-file 2 "error: not a directory: T.java" -s T.java T.java
case_ h-file 2 "error: not a directory: T.java" -h T.java T.java
# a missing operand named as javac names it, Paths.get's normalized path
case_ missing-normalized 2 "error: file not found: sub/Missing.java
$usage" sub//Missing.java
# --module with no operand: javac gathers the module's files itself (Arguments.validate's isEmpty allows it), so javac's own
# -m check speaks, not "no source files" (the first line judged, as module's)
rm -rf out; mkdir out
"$src/bin/repr-java" javac -d out --module m > module-alone.out 2> module-alone.err; st=$?
if [ "$st" != 0 ] && [ "$(head -1 module-alone.err)" = "error: module source path must be specified if -m option is used" ]
then ok "module-alone: status $st, javac's -m check"; else no "module-alone: status $st, stderr: $(head -3 module-alone.err | tr '\n' '|')"; fi

# javac's options that print and stop (Option's INFO group; the wrapper before java-left-1222 said "error: no source
# files" for each, status 2): their text on standard output, whose first line and number of lines are java 26's, status
# 0 with no source file; with one, it is compiled
# info NAME WANT-STATUS WANT-STDERR LINES FIRST-LINE ARGS...
info() {
  local name=$1 want=$2 err=$3 lines=$4 first=$5 st; shift 5
  "$src/bin/repr-java" javac "$@" > "$name.out" 2> "$name.err"; st=$?
  if [ "$st" = "$want" ] && [ "$(cat "$name.err")" = "$err" ] && [ "$(wc -l < "$name.out")" = "$lines" ] && [[ $(head -1 "$name.out") = $first ]]
  then ok "$name: status $st, $lines lines"
  else no "$name: status $st (want $want), $(wc -l < "$name.out") lines (want $lines): $(head -2 "$name.out" "$name.err" | tr '\n' '|')"; fi
}
help='Usage: javac <options> <source files>'
release=$(sed -n 's/.*\["release" "\([^"]*\)"\].*/\1/p' "$src/jdk/javac/forms/com/sun/tools/javac/resources/version.ae")
info version 0 "" 1 "javac ${release:-?}" -version
info version-long 0 "" 1 'javac 26*' --version
info full-version 0 "" 1 'javac full version "26*"' --full-version
info help 0 "" 83 "$help" --help
info help-extra 0 "" 62 '  --add-exports <module>/<package>=*' -X
info help-lint 0 "" 49 'The supported keys for -Xlint are:' --help-lint
info no-arguments 2 "" 83 "$help"
info version-then-bad 2 "error: invalid flag: -foo
$usage" 1 'javac 26*' -version -foo
# an option refused before --version stops the line, one after it is said and leaves status 0 (javac's own quirk: a refused
# value is no counted error)
info bad-value-then-version 2 "error: invalid source release: 99
$usage" 0 '' -source 99 -version
info version-then-bad-value 0 "error: invalid source release: 99
$usage" 1 'javac 26*' -version -source 99
info version-twice 0 "" 1 'javac 26*' -version --version
: > empty.txt
info empty-argument-file 2 "error: no source files" 0 '' @empty.txt
info version-missing 0 "error: file not found: Missing.java
$usage" 1 'javac 26*' -version Missing.java
rm -rf out; mkdir out
info version-compiles 0 "" 1 'javac 26*' -version -d out T.java
[ -f out/T.class ] && ok "version-compiles: out/T.class" || no "version-compiles: no out/T.class"
# the same line through ToolProvider (JavacToolProvider's variant; until java-left-1222 a line with --version went to javac's
# launcher there, which printed it and could not read T.java)
exe=${REPR_JAVA_EXE:-$(root=$src; . "$src/bin/lib/host.bash"; echo "$src/target/arbace-go/$(arbace_host_arch)/arbace-javac")}
printf '%s\n' '(System/setProperty "jdk.internal.jrt.javac.platform" (first *command-line-args*))' \
  '(let [w (fn [s] (java.io.PrintWriter. ^java.io.OutputStream s true))]' \
  '  (System/exit (.run (com.sun.tools.javac.main.JavacToolProvider.) (w System/out) (w System/err) (into-array String (rest *command-line-args*)))))' > tool.ae
rm -rf out; mkdir out
"$exe" tool.ae "$("$src/bin/repr-java" platform-dir)" -version -d out T.java > tool.out 2> tool.err; st=$?
if [ "$st" = 0 ] && [ "$(cat tool.out)" = "javac ${release:-?}" ] && [ -f out/T.class ]; then ok "tool-provider: status 0, out/T.class"
else no "tool-provider: status $st (want 0), $(head -2 tool.out tool.err | tr '\n' '|')$(ls out)"; fi
# no source file: said once the options are judged, as Arguments.validate says it
case_ no-files 2 "error: no source files" -g:none
case_ no-files-bad-value 2 "error: invalid source release: 99
$usage" -source 99
case_ no-files-processing 2 "error: no source files or class names" -proc:only

echo "javac-operands: $((n - bad)) of $n passed"
[ "$bad" = 0 ]
