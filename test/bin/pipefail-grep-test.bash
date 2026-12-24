#!/bin/bash
# The quiet grep under pipefail (queue 734): `WRITER | grep -q PAT` (or `| head -3 | grep .`) under `set -o pipefail`
# takes the no-match branch when grep exits at its first match and the writer, still writing, dies of SIGPIPE (141).
# Each control below takes the guard's own text from the script that holds it (a function whole, or the statement found
# by its text), runs it under pipefail on fabricated input whose match comes first and is followed by more than the
# writer's buffer (2000 to 5000 lines), and checks the branch taken; a small or empty input checks the other branch.
# Against the files before 734's fixes the "overrun" cases fail. Since 746 also the early readers under set -e
# (`x=$(WRITER | head -N)`, whose 141 ends the script), the reasons' `{ grep -m1; grep -m1; } | head -1`, and the forms
# guards on grep's status 2; against the files before 746 those cases fail. Seconds, no build, no executable, no gate run.
# Usage: test/bin/pipefail-grep-test.bash
set -uo pipefail
here=$(cd "$(dirname "$0")/../.." && pwd)
root=$here; . "$here/bin/lib/tmpdir.bash"
T=$(mktemp -d "$TMPDIR/pipefail-grep-test.XXXXXX") || exit 2
[ -n "${KEEP:-}" ] || trap 'rm -rf "$T"' EXIT
n=0 bad=0
ok() { n=$((n + 1)); echo "ok   $*"; }
no() { n=$((n + 1)); bad=$((bad + 1)); echo "FAIL $*"; }
# line FILE TEXT: the one line of FILE holding TEXT (fixed string)
line() {
  local l; l=$(grep -F -- "$2" "$here/$1")
  [ "$(grep -c . <<< "$l")" = 1 ] || { echo "pipefail-grep-test: $1: not one line holds '$2'" >&2; exit 2; }
  printf '%s\n' "$l"
}
# span FILE START END: FILE's lines from the first matching the ERE START to the next matching the ERE END
span() {
  local s; s=$(S=$2 E=$3 awk 'f == 0 && $0 ~ ENVIRON["S"] {f = 1} f {print} f && $0 ~ ENVIRON["E"] {exit}' "$here/$1")
  [ -n "$s" ] || { echo "pipefail-grep-test: $1: no span from '$2'" >&2; exit 2; }
  printf '%s\n' "$s"
}
fn() { span "$1" "^$2\\(\\) \\{" '^}'; } # fn FILE NAME: a function's definition whole

# 1-3. the forms that name the checkout: bin/java-check --forms, test/java/frameworks.bash, test/java/runner-test.bash
leak=$T/the-checkout
forms() { # forms DIR N: N forms, each naming $leak on its second line, under long names
  mkdir -p "$1"; local i
  for ((i = 0; i < $2; i++)); do printf ';; x\n(ns a) ;; %s\n' "$leak" > "$1/form-with-a-rather-long-file-name-$i.ae"; done
}
forms "$T/many/forms-new" 3000; forms "$T/one/forms-new" 1; mkdir -p "$T/none/forms-new"; echo '(ns b)' > "$T/none/forms-new/b.ae"
eval "jc_guard() { local root=\$leak work=\$1 named
$(line bin/java-check 'java-check --forms: the forms above name the checkout')
return 0; }"
eval "fw_guard() { local root=\$leak t=$T/no-such out=\$1/forms-new named
$(line test/java/frameworks.bash 'frameworks: the forms above name the checkout')
return 0; }"
eval "rt_guard() { local root=\$leak named
$(line test/java/runner-test.bash 'runner-test: the forms above name the checkout')
return 0; }"
for g in jc fw rt; do
  case $g in jc) want=1 ;; *) want=2 ;; esac
  for c in many one none; do
    case $g in rt) "${g}_guard" "$T/$c/forms-new" > /dev/null 2>&1 ;; *) "${g}_guard" "$T/$c" > /dev/null 2>&1 ;; esac; st=$?
    [ $c = none ] && w=0 || w=$want
    [ $st = $w ] && ok "$g forms guard, $c naming the checkout: status $st" || no "$g forms guard, $c naming the checkout: status $st, not $w"
  done
done

# 4. bin/lib/gate-run.bash's judge_note: a producer's failed id first in a judge's log of 5000 failure lines
logs=$T/logs store=$T/store; mkdir -p "$logs/rotation" "$store"
. "$here/bin/lib/gate-run.bash" || { echo "pipefail-grep-test: bin/lib/gate-run.bash did not load" >&2; exit 2; }
rotation_note() { echo "$1 $2" >> "$T/noted"; }
printf 'failed-re\t^   (regression|in no class|missing): (t[0-9]+) .*$\nfailed-as\t\\2\nproducer\tjava-check\n' > "$logs/rotation/java-judge.judges"
: > "$logs/rotation/java-check.rot"; echo t00001 > "$logs/rotation/java-check.list"
{ echo "   regression: t00001 the first"; for ((i = 10000; i < 15000; i++)); do echo "   regression: t$i another"; done; } > "$logs/java-judge.log"
rm -f "$T/noted"; judge_note java-judge
[ "$(cat "$T/noted" 2>/dev/null)" = "java-check fail" ] && grep -q 'noted as its failure (judge_note)' "$logs/java-judge.log" \
  && ok "judge_note: the producer's id first of 5000 failure lines noted" || no "judge_note: the producer's id first of 5000 failure lines not noted"
echo "   regression: t20000 none of the list" > "$logs/java-judge.log"
rm -f "$T/noted"; judge_note java-judge
[ ! -e "$T/noted" ] && ok "judge_note: no id of the list, nothing noted" || no "judge_note: an id not in the list noted"

# 5. gate-run.bash's pass_reads: a keyword without its value early in a record of 250 KB is no pass. Its
# `tr '\n' ' ' | grep -qE` holds at any size (734's finding): tr makes the record one line, which grep reads whole
r=$T/pass/x.edn; mkdir -p "${r%/*}"; : > "${r%.edn}.log"   # (the log beside it, empty: a record without one is no pass)
{ echo "{:step \"x\" :key \"k\" :log-sha256 \"$(sha256sum < /dev/null | cut -c1-64)\""; echo " :oops :when \"v\""
  for ((i = 0; i < 3000; i++)); do echo " :f$i \"a value long enough to make the record grow past every writer's buffer: $i\""; done
  echo " :end 1}"; } > "$r"
pass_reads "$r"; st=$?
[ $st = 1 ] && ok "pass_reads: a malformed record of 250 KB is no pass" || no "pass_reads: a malformed record of 250 KB read as a pass ($st)"
{ echo "{:step \"x\" :key \"k\" :log-sha256 \"$(sha256sum < /dev/null | cut -c1-64)\""; echo " :when \"v\"}"; } > "$r"
pass_reads "$r" && ok "pass_reads: a well-formed record is a pass" || no "pass_reads: a well-formed record not a pass"

# 6. bin/cppi runtime-inputs: every row of 5000 written for another C target
eval "ri_guard() ( ri_out=\$1 ri_ct='\"mine\"' chost=c
$(span bin/cppi '^ *if .*"\$ri_out/inputs\.edn"' '^ *fi$')
exit 0 )"
mkdir -p "$T/ri/other" "$T/ri/mine"
for ((i = 0; i < 5000; i++)); do echo "[\"runtime/unit-$i.c\" \"0123456789abcdef\" {:ci-target \"other\"}]"; done > "$T/ri/other/inputs.edn"
for ((i = 0; i < 50; i++)); do echo "[\"runtime/unit-$i.c\" \"0123456789abcdef\" {:ci-target \"mine\"}]"; done > "$T/ri/mine/inputs.edn"
ri_guard "$T/ri/other" 2>/dev/null; st=$?
[ $st = 1 ] && ok "cppi runtime-inputs: 5000 rows of another C target refused" || no "cppi runtime-inputs: 5000 rows of another C target taken ($st)"
ri_guard "$T/ri/mine" 2>/dev/null && ok "cppi runtime-inputs: rows of this C target taken" || no "cppi runtime-inputs: rows of this C target refused"

# 7. bin/records-check --hook: a known file staged among 5000 names (git's names past its buffer)
g=$T/rc; mkdir -p "$g/test/x" "$g/zz"; git -C "$g" init -q
echo '[]' > "$g/test/x/known.edn"; for ((i = 0; i < 5000; i++)); do : > "$g/zz/a-file-of-a-big-commit-$i.txt"; done
git -C "$g" add -A
eval "rc_hook() ( cd \"\$1\" || exit 2
$(span bin/records-check '^ *--hook\)' '^ *exec "\$0"' | sed '1d;$d')
exit 3 )"
rc_hook "$g"; st=$?
[ $st = 3 ] && ok "records-check --hook: a known file among 5000 staged names runs the check" || no "records-check --hook: the check skipped ($st)"
git -C "$g" rm -q --cached test/x/known.edn
rc_hook "$g"; st=$?
[ $st = 0 ] && ok "records-check --hook: no record staged, the check skipped" || no "records-check --hook: no record staged, status $st"

# 8. bin/lib/repr-clojure/check --libs: 3000 .clj files left
eval "cl_guard() ( work=\$1
$(span bin/lib/repr-clojure/check '^ *if .*find "\$work/ae"' '^ *fi$')
exit 0 )"
mkdir -p "$T/cl/many/ae/x/y" "$T/cl/clean/ae"
for ((i = 0; i < 3000; i++)); do : > "$T/cl/many/ae/x/y/a-leftover-of-clojure-with-a-long-name-$i.clj"; done; : > "$T/cl/clean/ae/a.ae"
cl_guard "$T/cl/many" 2>/dev/null; st=$?
[ $st = 1 ] && ok "repr-clojure check: 3000 .clj files left refused" || no "repr-clojure check: 3000 .clj files left taken as clean ($st)"
cl_guard "$T/cl/clean" 2>/dev/null && ok "repr-clojure check: none left, clean" || no "repr-clojure check: none left, refused"

# 9. bin/tamago-vendor: the first of 3000 FAIL lines names a package that dumped
eval "tv_guard() ( work=\$1 a=arm64
fail() { echo \"\$*\" >&2; exit 1; }
$(span bin/tamago-vendor "^ *if .*grep '\\^FAIL' \"\\\$work/convert-goos" '^ *fi$')
exit 0 )"
mkdir -p "$T/tv"; echo pkg0 > "$T/tv/goos-ok-arm64.txt"
for ((i = 0; i < 3000; i++)); do echo "FAIL pkgs/pkg$i.edn did not convert"; done > "$T/tv/convert-goos-arm64.log"
tv_guard "$T/tv" 2>/dev/null; st=$?
[ $st = 1 ] && ok "tamago-vendor: a dumped package among 3000 FAIL lines fails" || no "tamago-vendor: a dumped package among 3000 FAIL lines passed ($st)"
echo "FAIL pkgs/other.edn did not convert" > "$T/tv/convert-goos-arm64.log"
tv_guard "$T/tv" 2>/dev/null && ok "tamago-vendor: no dumped package failed, passes" || no "tamago-vendor: a package that did not dump failed it"

# 10-11. bin/java-check's tool_test and classes_test: the API named first in a source of 20000 code lines
eval "$(line bin/java-check "tool_re='")"
eval "$(line bin/java-check "cf_re='")"
eval "$(fn bin/java-check tool_test)"; eval "$(fn bin/java-check classes_test)"
src_of() { echo "$1/$2"; }
p=$T/jt dir=$T/jt; mkdir -p "$p"; printf 'file\tA.java\tA.java\t\n' > "$p/plan.tsv"
{ echo 'import javax.tools.ToolProvider; import java.lang.classfile.ClassFile;'
  for ((i = 0; i < 20000; i++)); do echo "    int field$i = $i; // a code line"; done; } > "$p/A.java"
tool_test && ok "java-check tool_test: javax.tools first of 20000 lines" || no "java-check tool_test: javax.tools first of 20000 lines missed"
classes_test && ok "java-check classes_test: java.lang.classfile first of 20000 lines" || no "java-check classes_test: java.lang.classfile missed"
echo 'class A {}' > "$p/A.java"
! tool_test && ok "java-check tool_test: no API named" || no "java-check tool_test: a source naming no API taken"

# 12. bin/java-check compiled: a test's row in the first of 40 shards' results
eval "jcr() { local work=\$1 id=t00001 why=cut root=/no
$(line bin/java-check '\tcompiled\terror\t%s\n' | sed 's/^ *//')
}"
for ((s = 1; s <= 40; s++)); do mkdir -p "$T/jcr/j2g/s$s"
  for ((i = 0; i < 200; i++)); do printf 't%05d\tcompiled\tpass\t\n' $(( s == 1 && i == 0 ? 1 : s * 1000 + i )); done > "$T/jcr/j2g/s$s/results.tsv"; done
o=$(jcr "$T/jcr")
[ -z "$o" ] && ok "java-check compiled: the row in the first shard kept, no error row" || no "java-check compiled: an error row added: $o"
rm "$T/jcr/j2g/s1/results.tsv"; o=$(jcr "$T/jcr")
[ -n "$o" ] && ok "java-check compiled: no row, an error row" || no "java-check compiled: no row and no error row"

# 13-14. bin/rsi runtime-ci and bin/cppi runtime_ci: 500 units without their lowered C
frag() { # FILE TEXT: the loop of the line holding TEXT, without its leading || and trailing ; then
  line "$1" "$2" | sed -e 's/^ *|| //' -e 's/; then$//'
}
eval "rsi_missing() { local out=\$1 d; if $(frag bin/rsi '[ -f "$d/lowered.c" ] || echo missing'); then echo rebuild; else echo current; fi; }"
eval "cppi_missing() { local out=\$1 u; if $(frag bin/cppi '[ -f "$out/units/$u/lowered.c" ] || echo missing'); then echo rebuild; else echo current; fi; }"
mkdir -p "$T/rt/units"
for ((i = 0; i < 500; i++)); do printf 'u%d\tx\t%s\n' $i "$T/rt/units/u$i"; mkdir -p "$T/rt/units/u$i"; done > "$T/rt/lower.tsv"
cut -f1 "$T/rt/lower.tsv" > "$T/rt/units.tsv"
[ "$(rsi_missing "$T/rt")" = rebuild ] && ok "rsi runtime-ci: 500 units without lowered C rebuilt" || no "rsi runtime-ci: 500 units without lowered C taken as current"
[ "$(cppi_missing "$T/rt")" = rebuild ] && ok "cppi runtime_ci: 500 units without lowered C rebuilt" || no "cppi runtime_ci: 500 units without lowered C taken as current"
for ((i = 0; i < 500; i++)); do : > "$T/rt/units/u$i/lowered.c"; done
[ "$(rsi_missing "$T/rt")" = current ] && ok "rsi runtime-ci: every lowered C there, current" || no "rsi runtime-ci: every lowered C there, rebuilt"
[ "$(cppi_missing "$T/rt")" = current ] && ok "cppi runtime_ci: every lowered C there, current" || no "cppi runtime_ci: every lowered C there, rebuilt"

# 15. bin/jvmi aot-b2j: j2g's error naming the case first of 5000
eval "$(fn bin/jvmi aot_report_errors)"
aot_take_out() { echo "taken $2 $3 $4"; }
eval "jv_blame() { local s=\$1 id=t00001 pat='\\bt00001[./]' n=0 errs
$(span bin/jvmi '^ *if .*aot_report_errors "\$s/out/report.edn"' '^        fi$')
}"
mkdir -p "$T/jv/out"
{ echo '{:errors ["t00001/C does not translate"'; for ((i = 10000; i < 15000; i++)); do echo " \"t$i/C does not translate either\""; done; echo ' ]}'; } > "$T/jv/out/report.edn"
o=$(jv_blame "$T/jv")
case $o in "taken t00001 unbuilt j2g: "*t00001/C*) ok "jvmi aot-b2j: the case named first of 5000 errors taken out" ;;
  *) no "jvmi aot-b2j: the case named first of 5000 errors not taken out ($o)" ;; esac

# 16. bin/lib/repr-go/check --known: a known difference that now passes, first of 5000 results
eval "$(fn bin/lib/repr-go/check key_status)"
eval "rg_fixed() { local results=\$1 work=\$2 fixed
$(span bin/lib/repr-go/check '^ *fixed=\$\(comm ' 'done\)$')
printf '%s' \"\$fixed\"; }"
mkdir -p "$T/rg"; : > "$T/rg/known.failing"; echo "go p/a.go code" > "$T/rg/known.listed"
{ echo '{:results'; echo '  [:go "p/a.go" {:tree :pass :code :pass}]'
  for ((i = 0; i < 5000; i++)); do echo "  [:go \"p/b$i.go\" {:tree :pass :code :pass}]"; done; echo '}'; } > "$T/rg/results.edn"
[ "$(rg_fixed "$T/rg/results.edn" "$T/rg")" = "  go p/a.go code" ] && ok "repr-go check: a known difference that now passes reported" \
  || no "repr-go check: a known difference that now passes not reported"

# 17. the forms guards (1-3) when grep -rl prints names and exits 2 (a file it could not read): still a leak (746)
grep() { command grep "$@"; local s=$?; [ $s = 0 ] && return 2; return $s; } # names printed, status 2
for g in jc fw rt; do
  case $g in jc) want=1 ;; *) want=2 ;; esac
  case $g in rt) "${g}_guard" "$T/one/forms-new" > /dev/null 2>&1 ;; *) "${g}_guard" "$T/one" > /dev/null 2>&1 ;; esac; st=$?
  [ $st = $want ] && ok "$g forms guard, grep's status 2 with a name printed: status $st" || no "$g forms guard, grep's status 2 with a name printed: status $st, not $want"
done
unset -f grep

# The early readers under set -e (734 and 746): `x=$(WRITER | head -N)` is the writer's 141 once head has its lines, and
# errexit ends the script there. Each runs below in a subshell under set -euo pipefail; the match first, then past the pipe.
long=a-name-long-enough-to-make-the-writer-write-past-the-pipe-buffer-of-sixty-four-kilobytes-soon
# 18. bin/repr-haskell native_dump_corpus (live): an .hsc module first of 3000 in a package's module list (746)
eval "rh_hsc() { local live=1 files=\$1
if $(line bin/repr-haskell 'elif [ -n "$live" ] && ' | sed -e 's/^ *elif //' -e 's/; then$//'); then echo hsc; else echo none; fi; }"
files="A.hsc"; for ((i = 0; i < 3000; i++)); do files+=" Data/Module/With/A/Long/Name$i.hs"; done
[ "$(rh_hsc "$files")" = hsc ] && ok "repr-haskell live: an .hsc module first of 3000 goes through hsc2hs" || no "repr-haskell live: an .hsc module first of 3000 missed"
[ "$(rh_hsc "A.hs B.hs")" = none ] && ok "repr-haskell live: no .hsc module, none" || no "repr-haskell live: no .hsc module taken as one"

# 19. bin/hsi verify-libs: the 3 smallest of 5000 packages, and --sample N a number (746)
mkdir -p "$T/hs"
for ((i = 0; i < 5000; i++)); do printf 'pkg-%05d-%s/M.hi\tx\tx\t%d\n' $i $long $((i + 1)); done > "$T/hs/manifest"
eval "hs_pkgs() ( set -e; lpin=x n=\$1; oracle_manifest() { echo \"$T/hs/manifest\"; }
$(line bin/hsi 'pkgs=$(awk -F')
printf '%s' \"\$pkgs\" )"
o=$(hs_pkgs 3); st=$?
[ $st = 0 ] && [ "$o" = "pkg-00000-$long,pkg-00001-$long,pkg-00002-$long" ] && ok "hsi verify-libs --sample 3: the 3 smallest of 5000" || no "hsi verify-libs --sample 3: status $st, '${o:0:60}'"
eval "hs_opt() ( die() { echo \"hsi: \$*\" >&2; exit 1; }; n= pkgs=
while [ \$# -gt 0 ]; do
$(line bin/hsi '--sample) n=$2')
done; echo \"\$n\" )"
o=$(hs_opt --sample 12 2>/dev/null); st=$?
[ $st = 0 ] && [ "$o" = 12 ] && ok "hsi verify-libs --sample 12 taken" || no "hsi verify-libs --sample 12: status $st, '$o'"
hs_opt --sample twelve > /dev/null 2>&1 && no "hsi verify-libs --sample twelve taken" || ok "hsi verify-libs --sample twelve refused"

# 20. bin/lib/repr-haskell/lib-check: a module directory of 5000 modules at the root
eval "lc_root() ( set -e; nd=\$1
$(line bin/lib/repr-haskell/lib-check 'root_mods=$(cd "$nd" && find')
printf '%s' \"\$root_mods\" )"
mkdir -p "$T/lc/many" "$T/lc/none/lower"; for ((i = 0; i < 5000; i++)); do : > "$T/lc/many/M$i-$long.edn"; done
o=$(lc_root "$T/lc/many"); st=$?
[ $st = 0 ] && [ -n "$o" ] && ok "lib-check: 5000 modules at the root, one named" || no "lib-check: 5000 modules at the root: status $st, '$o'"
o=$(lc_root "$T/lc/none"); st=$?
[ $st = 0 ] && [ -z "$o" ] && ok "lib-check: no module at the root, none" || no "lib-check: no module at the root: status $st, '$o'"

# 21. bin/lib/repr-haskell/lib-stg --ifaces own: a plan naming 3000 paths of another checkout
eval "ls_foreign() ( set -e; own=\$1 root=\$2
$(line bin/lib/repr-haskell/lib-stg 'foreign=$(cut -f2- "$own/plan.txt"')
printf '%s\n' \"\$foreign\" )"
mkdir -p "$T/ls/other" "$T/ls/mine"
for ((i = 0; i < 3000; i++)); do printf 'm%d\t@/elsewhere/.tmp/repr-haskell/%s/m%d.o\n' $i $long $i; done > "$T/ls/other/plan.txt"
for ((i = 0; i < 30; i++)); do printf 'm%d\t@%s/.tmp/repr-haskell/m%d.o\n' $i "$T/ls" $i; done > "$T/ls/mine/plan.txt"
o=$(ls_foreign "$T/ls/other" "$T/ls"); st=$?
[ $st = 0 ] && [ "$(grep -c . <<< "$o")" = 3 ] && ok "lib-stg: 3 of a plan's 3000 foreign paths named" || no "lib-stg: a plan's 3000 foreign paths: status $st, $(grep -c . <<< "$o") named"
o=$(ls_foreign "$T/ls/mine" "$T/ls"); st=$?
[ $st = 0 ] && [ -z "$o" ] && ok "lib-stg: a plan of this checkout, none foreign" || no "lib-stg: a plan of this checkout: status $st, '$o'"

# 22-25. bin/repr-llvm: the stale pack rt (746), --only's unknown modules, the files not found (check, heldout-check)
eval "rl_stale() ( set -e; root=\$1 rt_ir=\$1
$(span bin/repr-llvm '^ *bad=\$\(awk .* -v hw=' '"\$rt_ir/rt\.tsv"')
printf '%s\n' \"\$bad\" )"
mkdir -p "$T/rl"; echo x > "$T/rl/m.ll"
for ((i = 0; i < 300; i++)); do printf 'stale-%d-%s\tcheckout:m.ll\tnot-its-hash\n' $i $long; done > "$T/rl/rt.tsv"
o=$(rl_stale "$T/rl"); st=$?
[ $st = 0 ] && [ "$(grep -c . <<< "$o")" = 5 ] && ok "repr-llvm: 5 of 300 stale rt modules named" || no "repr-llvm: 300 stale rt modules: status $st, $(grep -c . <<< "$o") named"
eval "rl_only() ( set -e; work=\$1
$(line bin/repr-llvm 'FILENAME == ARGV[1] { h[$1] = 1; next }')
printf '%s\n' \"\$bad\" )"
echo known > "$T/rl/rel.list"; for ((i = 0; i < 3000; i++)); do echo "unknown-$i-$long"; done > "$T/rl/only.ids"
o=$(rl_only "$T/rl"); st=$?
[ $st = 0 ] && [ "$(grep -c . <<< "$o")" = 3 ] && ok "repr-llvm check --only: 3 of 3000 unknown modules named" || no "repr-llvm check --only: 3000 unknown: status $st, $(grep -c . <<< "$o") named"
eval "rl_missing() ( set -e; work=\$1
$(line bin/repr-llvm "close(\$2) }' \"\$work/list\"")
printf '%s\n' \"\$missing\" )"
eval "rl_hmissing() ( set -e; work=\$1
$(line bin/repr-llvm "close(\$2) }' \"\$work/bases.list\"")
printf '%s\n' \"\$missing\" )"
for ((i = 0; i < 3000; i++)); do printf 'm%d-%s\t%s/no-such/m%d.ll\n' $i $long "$T" $i; done > "$T/rl/list"; cp "$T/rl/list" "$T/rl/bases.list"
o=$(rl_missing "$T/rl"); st=$?
[ $st = 0 ] && [ "$(grep -c . <<< "$o")" = 3 ] && ok "repr-llvm check: 3 of 3000 files not found named" || no "repr-llvm check: 3000 not found: status $st, $(grep -c . <<< "$o") named"
o=$(rl_hmissing "$T/rl"); st=$?
[ $st = 0 ] && [ "$(grep -c . <<< "$o")" = 3 ] && ok "repr-llvm heldout-check: 3 of 3000 bases not found named" || no "repr-llvm heldout-check: 3000 not found: status $st, $(grep -c . <<< "$o") named"

# 26. bin/repr-ocaml rt_types' negative control: the first typed files of 1000
eval "ro_c() ( set -e; w=\$1 list=\$1/list
$(line bin/repr-ocaml 'c1=$(while read -r f; do')
$(line bin/repr-ocaml 'c2=$(while read -r f; do')
echo \"\$c1 \$c2\" )"
mkdir -p "$T/ro/types/print" "$T/ro/types/orig"
for ((i = 0; i < 1000; i++)); do f=f$i-$long; echo "$f"; : > "$T/ro/types/print/$f.sig"; echo "$i" > "$T/ro/types/orig/$f.sig"; done > "$T/ro/list"
o=$(ro_c "$T/ro"); st=$?
[ $st = 0 ] && [ "$o" = "f0-$long f1-$long" ] && ok "repr-ocaml: the negative control's two files of 1000" || no "repr-ocaml: the negative control's files of 1000: status $st, '${o:0:40}'"

# 27. bin/repr-asm mc-x86-obj (746): a test of 3000 RUN lines
eval "ra_run() ( set -e; f=\$1
$(line bin/repr-asm 'r=$(grep ')
printf '%s' \"\$r\" )"
for ((i = 0; i < 3000; i++)); do echo "# RUN: llvm-mc -triple=x86_64 -filetype=obj %s $i $long"; done > "$T/ra.s"
o=$(ra_run "$T/ra.s"); st=$?
[ $st = 0 ] && [ "$(wc -w <<< "$o")" = 24 ] && ok "repr-asm: the first 3 of 3000 RUN lines" || no "repr-asm: 3000 RUN lines: status $st, $(wc -w <<< "$o") words"

# 28-32. the reasons of bin/java-check and bin/jvmi (746): `{ grep -m1 A | sed; grep -m1 B; } | head -1` is 1 when the
# second grep finds nothing (and 141 when head quits first): under errexit the read would end there, not record its reason
mkdir -p "$T/rs/dec"
printf 'FAILED %s/dec/A.java cannot convert\n' "$T/rs" > "$T/rs/x.log"; cp "$T/rs/x.log" "$T/rs/read.log"
printf 'diff -r a/x.edn %s/x.tmp/A.edn\n' "$T/rs" > "$T/rs/x.diff"
for v in 'forms.log|forms=$T/rs/x' 'nf.log|nf=$T/rs/x' 'f.log|f=$T/rs/x'; do
  eval "jc_reason() ( set -e; ${v#*|}
$(line bin/java-check "reason=\$( { grep -m1 '^FAILED ' \"\$${v%%|*}\"")
printf '%s' \"\$reason\" )"
  o=$(jc_reason); st=$?
  [ $st = 0 ] && [ "$o" = "cannot convert" ] && ok "java-check reason (\$${v%%|*}): FAILED alone, its reason" || no "java-check reason (\$${v%%|*}): status $st, '$o'"
done
eval "jc_d() ( set -e; nf=$T/rs/x forms=$T/rs/f
$(line bin/java-check "d=\$( { grep -m1 '^diff ' \"\$nf.diff\"")
printf '%s' \"\$d\" )"
o=$(jc_d); st=$?
[ $st = 0 ] && [ "$o" = "A.edn" ] && ok "java-check differ: a diff line alone, its file" || no "java-check differ: status $st, '$o'"
eval "jv_why() ( set -e; c=$T/rs
$(line bin/jvmi "why=\$( { grep -m1 '^FAILED ' \"\$c/read.log\"")
printf '%s' \"\$why\" )"
o=$(jv_why); st=$?
[ $st = 0 ] && [ "$o" = "A.java cannot convert" ] && ok "jvmi aot read: FAILED alone, its reason" || no "jvmi aot read: status $st, '$o'"

# 33-37. the counts (746): `WRITER | grep -c PAT > /dev/null` held only because GNU grep, seeing /dev/null, stops at
# the first match and then drains its stdin; a grep that stops without draining (ugrep does) leaves the writer 141. Here
# such a grep: -m1 added to each count (a stop at the first selected line, no drain); the count read from a pipe holds
grep() { local a; for a; do case $a in --*) ;; -*c*) command grep -m1 "$@"; return ;; esac; done; command grep "$@"; }
for ((i = 0; i < 500; i++)); do rm -f "$T/rt/units/u$i/lowered.c"; done
[ "$(rsi_missing "$T/rt")" = rebuild ] && ok "rsi runtime-ci, a grep that does not drain: 500 units without lowered C rebuilt" || no "rsi runtime-ci, a grep that does not drain: taken as current"
[ "$(cppi_missing "$T/rt")" = rebuild ] && ok "cppi runtime_ci, a grep that does not drain: 500 units without lowered C rebuilt" || no "cppi runtime_ci, a grep that does not drain: taken as current"
{ echo 'import javax.tools.ToolProvider; import java.lang.classfile.ClassFile;'
  for ((i = 0; i < 20000; i++)); do echo "    int field$i = $i; // a code line"; done; } > "$p/A.java"
tool_test && ok "java-check tool_test, a grep that does not drain: javax.tools first of 20000 lines" || no "java-check tool_test, a grep that does not drain: missed"
classes_test && ok "java-check classes_test, a grep that does not drain: java.lang.classfile first of 20000 lines" || no "java-check classes_test, a grep that does not drain: missed"
[ "$(rg_fixed "$T/rg/results.edn" "$T/rg")" = "  go p/a.go code" ] && ok "repr-go check, a grep that does not drain: a known difference that now passes reported" \
  || no "repr-go check, a grep that does not drain: a known difference that now passes not reported"
unset -f grep

echo "pipefail-grep-test: $((n - bad)) of $n passed"
[ $bad = 0 ]
