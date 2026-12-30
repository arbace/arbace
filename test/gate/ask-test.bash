#!/bin/bash
# out_has, out_lacks and sift (bin/lib/core/ask.bash): each question beside the pipe and the here-string they replace; and that the
# library is in no executable's key. Seconds, no build.
# gate-tests: light
# Usage: test/gate/ask-test.bash [N]   N tries of the race (200)
set -uo pipefail
root=$(cd "$(dirname "$0")/../.." && pwd)
. "$root/bin/lib/tmpdir.bash"
. "$root/bin/lib/core/ask.bash"; N=${1:-200}
T=$(mktemp -d "$TMPDIR/ask-test.XXXXXX") || exit 2; trap 'rm -rf "$T"' EXIT
n=0 bad=0
is() { n=$((n + 1)); if [ "$2" = "$3" ]; then echo "ok   $1"; else bad=$((bad + 1)); echo "FAIL $1: $3, want $2"; fi; }
st() { local s_=0; "$@" 2> "$T/err" || s_=$?; echo $s_; }
none() { :; }; one() { echo; }; big() { seq 1 200000; }; dies() { echo a; return 7; }; lost() { false | cat; }; two() { printf 'a\nb\n'; }; nonl() { printf 'a\nb'; }
kept() { printf 'a # x\nb\n' | grep -v x; }; nothing() { echo ax | grep -v x; }; sifted() { echo ax | sift -v x; }; badsift() { echo a | sift -E '('; }
is "a match at the start of a long output"      "0 1" "$(st out_has -x 5 -- big) $(st out_lacks -x 5 -- big)"
is "a match at its last line"                   "0 1" "$(st out_has -x 200000 -- big) $(st out_lacks -x 200000 -- big)"
is "no match"                                   "1 0" "$(st out_has -x 5x -- big) $(st out_lacks -x 5x -- big)"
is "a last line without its newline"            "0 1" "$(st out_has -x b -- nonl) $(st out_lacks -x b -- nonl)"
is "nothing written: no line, not an empty one" "1 1 1" "$(st out_has -v X -- none) $(st out_has '' -- none) $(st out_has -E '^a?$' -- none)"
is "one empty line written: one"                "0 0" "$(st out_has -x '' -- one) $(st out_has -v X -- one)"
is "two lines are two, no third empty one"      "1 0" "$(st out_has -x '' -- two) $(st out_lacks -x '' -- two)"
is "a writer that fails: no answer, both ways"  "3 3" "$(st out_has a -- dies) $(st out_lacks z -- dies)"
st out_lacks z -- dies > "$T/o"; is "  and said"    "out_lacks: no answer: status 7 of the writer: dies" "$(cat "$T/err")"
is "a stage of the writer fails"                "3 3" "$(st out_has a -- lost) $(st out_lacks a -- lost)"
is "a command that is not there"                "3 3" "$(st out_has a -- "$T/no") $(st out_lacks a -- "$T/no")"
is "a file that is not there"                   "3 3" "$(st out_has a -- cat "$T/no") $(st out_lacks a -- cat "$T/no")"
is "a bad expression: no answer, both ways"     "3 3 3" "$(st out_has -E '(' -- two) $(st out_lacks -E '(' -- two) $(st out_lacks -E '(' -- none)"
is "no writer, no pattern: refused"             "3 3 3 3" "$(st out_has a) $(st out_lacks a --) $(st out_lacks -- two) $(st out_lacks)"
is "a -- of the writer's own"                   "0" "$(st out_has -x -e --x -- printf '%s\n' -- --x)"
is "a grep that selects nothing: sift"          "3 0 3" "$(st out_lacks a -- nothing) $(st out_lacks a -- sifted) $(st out_lacks a -- badsift)"
is "under errexit, in an ||"                    "on" "$(set -e; out_has 5 -- big || echo off; out_lacks 5x -- big || echo off; echo on)"
st=7; seen() { echo "$st"; }
is "a writer sees the caller's variables, st too" "0 0" "$(st out_has -x 7 -- seen) $(st out_lacks -x 0 -- seen)"
is "standard input is the writer's"             "0" "$(printf 'a\nb\n' | st out_has 'a b' -- tr '\n' ' ')"
is "in a child of bash -c, exported"            "0" "$(export -f out_has out_lacks ask_whole sift; bash -c 'out_lacks z -- echo a; echo $?')"
is "the caller without pipefail"                "3" "$(set +o pipefail; st out_lacks a -- lost)"
# the forms it replaces, each failing where it does not
is "control: the pipe says no to a line that is there"        1 "$(! big | grep -qx 5 && echo 1 || echo 0)"
is "control: the pipe behind ! passes a writer that fails"    1 "$(! dies | grep -q z && echo 1 || echo 0)"
is "control: the here-string passes a writer that fails"      1 "$(! grep -q z <<< "$(dies)" && echo 1 || echo 0)"
is "control: the here-string says yes to -v X of nothing"     1 "$(grep -qv X <<< "$(none)" && echo 1 || echo 0)"
# the race: a writer of three small writes, the match in the first
w() { awk 'BEGIN { for (i = 1; i <= 3; i++) print "f" i "\trefused" }'; }
a=0 b=0; for ((i = 0; i < N; i++)); do out_has -E '^f1	' -- w || a=$((a + 1)); w | grep -qE '^f1	' || b=$((b + 1)); done
is "the race: of $N tries wrong (the pipe: $b)" 0 $a
# the keys (bin/lib/version.bash): the crops' paths, which no executable is built from, hold the library, and a library beside them not
. "$root/bin/lib/version.bash"
keyed() { (cd "$root" && find bin/lib -type f "${arbace_not_crops[@]}"); }
is "the library is in no executable's key"                    "0" "$(st out_lacks -xF bin/lib/core/ask.bash -- keyed)"
is "control: bin/lib/tmpdir.bash is in one"                   "0" "$(st out_has -xF bin/lib/tmpdir.bash -- keyed)"
echo "ask-test: $n checks, $bad failed"; [ $bad = 0 ]
