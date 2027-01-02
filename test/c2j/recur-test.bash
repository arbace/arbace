#!/bin/bash
# needs: exe
# A recur to a method's parameters keeps its loop wherever it stands (c2j-recur-1231): the fixture test/c2j/recur/arbace/recur_fx.ae,
# a recur in clause j of a case of k clauses for every j <= k <= 7 (28 places) in twelve shapes, compiled by c2j, its Java forms
# analyzed as j2g analyzes them (arbace.c2j.check) and run in the REPL's Java forms: what each fn gives compiled is what it gives
# evaluated. On ARBACE_HOST_EXE (stage 0), one process at a time, 1 GiB; a minute and a half (MEASURED 2026-12-31 on one core of the arm64
# host: 96 s).
#   (1) c2j's      no class refused, every line of answers the evaluated one's
#   (2) the core's the same with the units taken from the core (ARBACE_C2J_CORE)
#   (3) the fault  the method's loop asked for before its body is realized (c2j's until 2026-12-31: a case's clauses are a lazy seq, the
#                  first four of them realized): exactly the classes of a recur past the fourth clause are refused, "recur/continue
#                  outside a loop"; c2j itself counts none failed
#   (4) the judge  an answer changed on the evaluated side is seen, by its fn's name
#   (5) the rest   (1)'s classes run by the interpreter of the Java forms without arbace.classes.interp/variadic-code (until
#                  c2j-variadic-1231): each fn that calls a variadic one answers an ArityException of -1, the others as before
# Who met it (927 of arbace/'s 938 namespaces through c2j, 2026-12-31; the 11 others need javac's classes or a JVM's): four functions of ours lost their loop, all compiled only in a
# program of bin/arbace-go --build-program. The kernel tools' (bin/lib/core/kernel-exe), with arith! of native.obj-i386 and eval-body's
# ev of passes, fell at its start. arbace.jvm.b2j.types/field-type-end and arbace.kernel.nativediff/gen-loop met nobody: no base embeds
# them, no program our scripts make holds them (the attached crops', the Rust front's, the kernel tools'), and bin/b2j, bin/jvmi and
# native-diff evaluate them from the checkout. A program directory of somebody's own whose src/ holds a copy of arbace/jvm/ would have:
# built with status 0, "j2g: analysis failure arbace/jvm/b2j/types$field_type_end" in its output, then, as the namespace loads,
# UnsupportedOperationException "class ... was refused by j2g: analysis: recur/continue outside a loop".
# In the weekly step c2j-tests, or by hand; KEEP=1 keeps its directory.
set -uo pipefail
root=$(cd "$(dirname "$0")/../.." && pwd)
export TMPDIR=${TMPDIR:-$root/.tmp/tmp}; mkdir -p "$TMPDIR"
. "$root/bin/lib/host.bash"
exe=${ARBACE_HOST_EXE:-$(arbace_host_exe)}
fx=$root/test/c2j/recur
W=$(mktemp -d "$TMPDIR/recur-test.XXXXXX") || exit 1
echo "recur-test: $W"
fail=0
ok() { echo "ok   $*"; }
bad() { echo "FAIL $*"; fail=1; }

cat > "$W/compile.ae" <<'A'
(require 'arbace.recur-fx 'arbace.c2j.main)
(let [r (arbace.c2j.main/run (System/getenv "RECUR_TEST_TREE") ["arbace/recur_fx.ae"])]
  (println "recur-test:" (count (:compiled r)) "compiled," (count (:failed r)) "failed" (pr-str (:failed r)))
  (shutdown-agents) (System/exit (if (seq (:failed r)) 1 0)))
A
# compile NAME PATH [env...]: c2j over the fixture into W/NAME, PATH before the checkout; a file a class (ARBACE_AOT_FILE_CHARS), which
# the check and the REPL read
compile() {
  local n=$1 p=$2; shift 2
  (cd "$root" && env ARBACE_COMPILE=1 ARBACE_NO_AOT=1 ARBACE_NO_IMAGE=1 ARBACE_PATH_FIRST=1 ARBACE_PATH="$p$fx:$root" ARBACE_AOT_ROOT="$root" \
     ARBACE_PREPARE="$W/$n.image" ARBACE_AOT_FILE_CHARS=1000000000 ARBACE_C2J_UNITS= RECUR_TEST_TREE="$W/$n" "$@" "$exe" "$W/compile.ae") > "$W/$n.log" 2>&1 \
    && grep -q '^recur-test: 1 compiled, 0 failed' "$W/$n.log" || { bad "$n: c2j failed ($W/$n.log)"; tail -3 "$W/$n.log" | cut -c1-300; exit 1; }
}
# answers NAME [TREE [PATH]]: the answers of the source, or of TREE's Java forms, in W/NAME.txt, PATH before the checkout
answers() {
  (cd "$root" && env ${2:+RECUR_TEST_TREE="$2"} RECUR_TEST_OUT="$W/$1.txt" ARBACE_PATH="$([ -n "${2:-}" ] || echo "$fx:")${3:-}$root" "$exe" "$fx/answers.ae") > "$W/$1.log2" 2>&1
}
places=$((28 * 12))
answers evaluated && grep -q "^answers: {:evaluated $places}" "$W/evaluated.log2" && [ "$(wc -l < "$W/evaluated.txt")" = $places ] \
  || { bad "the evaluated side: not $places fns' answers ($W/evaluated.log2)"; exit 1; }

judge() { # REFERENCE NAME: the fns whose answers differ, one a line
  diff <(cat "$1") "$W/$2.txt" | sed -n 's/^[<>] \([^ ]*\) .*/\1/p' | sort -u
}
side() { # N NAME WHAT
  if answers "$2" "$W/$2" && grep -q "^answers: {:compiled $places}" "$W/$2.log2" && [ -z "$(judge "$W/evaluated.txt" "$2")" ]; then
    ok "($1) $3: $places fns' answers compiled are the evaluated ones ($(wc -c < "$W/evaluated.txt") bytes compared)"
  else bad "($1) $3: refused $(wc -l < "$W/$2.txt.refused") classes, differing: $([ ! -f "$W/$2.txt" ] || judge "$W/evaluated.txt" "$2" | head -5 | tr '\n' ' ') ($W/$2.log2)"; fi
}
compile c2j ""
side 1 c2j "c2j's"
compile core "" ARBACE_C2J_CORE=arbace/recur_fx.ae
grep -q '^aot: the core: [1-9][0-9]* units of 1 sources from it, 0 c2j' "$W/core.log" || bad "(2) not every unit is the core's ($W/core.log)"
side 2 core "the core's"

# (3)
mkdir -p "$W/mut/arbace/c2j"
sed 's/^        body (deep body)$/        asked @rec/; s/^        body (if @rec$/        body (if asked/' "$root/arbace/c2j/emit.ae" > "$W/mut/arbace/c2j/emit.ae"
[ "$(diff "$root/arbace/c2j/emit.ae" "$W/mut/arbace/c2j/emit.ae" | grep -c '^>')" = 2 ] || bad "(3) the fault was not planted"
compile fault "$W/mut:"
answers fault "$W/fault" && bad "(3) the fault was not seen"
# 6 places past the fourth clause: one class in each of eight shapes, two in in-try; nested and in-loop have the recur's case (or a second
# recur) in an outer case's fifth clause, so all 28. (words' clauses
# come in the order of their hashes, 6 of its 28 past the fourth all the same; the first class refused is told by the namespace's name.)
want=$((6 * 10 + 28 * 2))
n=$(grep -c "	analysis	recur/continue outside a loop" "$W/fault.txt.refused"); all=$(wc -l < "$W/fault.txt.refused")
early=$(cut -f1 "$W/fault.txt.refused" | grep -v 'nested\|in_loop\|words' | grep -c '[-_][1-4][-_]of[-_]')
[ "$n" = $want ] && [ "$all" = $want ] && [ "$early" = 0 ] \
  && ok "(3) the loop asked for too early: $n classes refused, those of a recur past the fourth clause" \
  || bad "(3) the loop asked for too early: $all classes refused, $n outside a loop ($want expected), $early of the first four clauses ($W/fault.txt.refused)"

# (4)
sed '/^plain-6-of-7 /s/:end/:fin/' "$W/evaluated.txt" > "$W/changed.txt"
[ "$(judge "$W/changed.txt" c2j)" = plain-6-of-7 ] && ok "(4) an answer changed on the evaluated side is seen: plain-6-of-7" || bad "(4) a changed answer: $(judge "$W/changed.txt" c2j | tr '\n' ' ')"

# (5)
mkdir -p "$W/rest/arbace/classes"
sed 's/(map variadic-code forms)/forms/' "$root/arbace/classes/interp.ae" > "$W/rest/arbace/classes/interp.ae"
cmp -s "$root/arbace/classes/interp.ae" "$W/rest/arbace/classes/interp.ae" && bad "(5) the fault was not planted"
answers rest "$W/c2j" "$W/rest:"
want=$(cut -d' ' -f1 "$W/evaluated.txt" | grep '^rest-args-'); n=$(grep -c '^rest-args-.*Wrong number of args (-1)' "$W/rest.txt")
[ "$(judge "$W/evaluated.txt" rest)" = "$(sort <<< "$want")" ] && [ "$n" = 28 ] \
  && ok "(5) a variadic fn's code a class of Object's again: the $n fns of rest arguments, and no other, answer an ArityException of -1" \
  || bad "(5) a variadic fn's code a class of Object's: $n of 28 answer an ArityException of -1 ($W/rest.txt, $W/rest.log2)"

[ "$fail" = 0 ] && [ -z "${KEEP:-}" ] && rm -rf "$W"
exit $fail
