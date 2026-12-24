#!/bin/bash
# The core verbs' control lists against their sources (core-lists-1223, doc/core/SPEC.md §37.6; bin/lib/core/control-list.bash):
# each verb's --controls-list-only on the checkout passes, then on a scratch copy of the drivers and the sources they read, each
# mutant must fail by its name: a control the source defines and the list lacks (an arm added to the source, a name dropped from
# the list), a listed one the source lacks, and a mention of the control the reader's patterns do not read (the reader's own
# test). Seconds, no executable, no tool run (the tools' host is a stub that says it ran).
# Usage: test/gate/control-lists-test.bash
# gate-tests: light (the essential step gate-tests-light, not gate-tests)
set -uo pipefail
here=$(cd "$(dirname "$0")/../.." && pwd)
export TMPDIR=${TMPDIR:-$here/.tmp/tmp}
mkdir -p "$TMPDIR"
T=$TMPDIR/control-lists-test
rm -rf "$T"; mkdir -p "$T"
fail=0
ok() { echo "ok   $*"; }
bad() { echo "FAIL $*"; fail=1; }
printf '#!/bin/bash\necho ran >> "%s"\n' "$T/ran" > "$T/host"; chmod +x "$T/host"
verbs="java-klass java-emit bound-sample managed-sample"
srcs="arbace/kernel/javaklass.ae arbace/kernel/java.ae arbace/kernel/jvmeval.ae arbace/kernel/javaemit.ae arbace/kernel/javaemit_j2g.ae
      arbace/kernel/javaemit_check.ae $(cd "$here" && ls tools/boundrun/*.go tools/managedrun/*.go)"

# ROOT VERB: its comparison alone, the output in $T/out, its status
list() { rm -f "$T/ran"; ARBACE_HOST_EXE=$T/host bash "$1/bin/lib/core/$2" --controls-list-only > "$T/out" 2>&1; }

for v in $verbs; do
  list "$here" "$v"; st=$?
  if [ $st = 0 ] && [ ! -e "$T/ran" ] && grep -q "^ok   $v's control list: " "$T/out" && grep -q "^ok   control $v-list: fails by name" "$T/out"
  then ok "$v --controls-list-only: $(sed -n "s/^ok   $v's control list: //p" "$T/out" | cut -c1-110)"
  else bad "$v --controls-list-only: status $st: $(grep -m1 FAIL "$T/out" || head -1 "$T/out")"; fi
done

# the scratch tree: bin/ and the sources, fresh for each mutant
S=$T/tree
fresh() {
  rm -rf "$S"; mkdir -p "$S/bin"; cp -r "$here/bin/lib" "$S/bin/"; : > "$S/VERSION"
  local f; for f in $srcs; do mkdir -p "$S/$(dirname "$f")"; cp "$here/$f" "$S/$f"; done
}
# NAME VERB WANT FILE EDIT...: FILE of the tree edited by sed (EDIT) must make VERB's comparison fail with the line WANT
mutant() {
  local name=$1 v=$2 want=$3 f=$4; shift 4
  fresh; sed -i "$@" "$S/$f"
  if cmp -s "$here/$f" "$S/$f"; then bad "mutant $name: the edit changed nothing"; return; fi
  list "$S" "$v"; local st=$?
  if [ $st = 0 ]; then bad "mutant $name: $v passed"
  elif grep -qF -- "$want" "$T/out"; then ok "mutant $name: $v fails by name ($(grep -m1 -F -- "$want" "$T/out" | cut -c1-110))"
  else bad "mutant $name: $v failed, not by name: $(grep -m1 FAIL "$T/out")"; fi
}
src="arbace.kernel.javaklass's ctl? (and arbace.kernel.java's klass-refuse:KIND)"
mutant klass-arm java-klass "FAIL control klass:zz-new: defined in $src but not in java-klass's list" arbace/kernel/javaklass.ae \
  -e '$a (defn- zz [] (ctl? "zz-new"))'
mutant klass-listed java-klass "FAIL control klass:vtable: in java-klass's list but not defined in $src" arbace/kernel/javaklass.ae \
  -e 's/(ctl? "vtable")/(ctl? "vtable2")/g'
mutant klass-unread java-klass "FAIL java-klass's reader: arbace/kernel/javaklass.ae:" arbace/kernel/javaklass.ae -e '$a (defn- zz [x] (ctl? x))'
mutant klass-unread-beside java-klass "FAIL java-klass's reader: arbace/kernel/javaklass.ae:" arbace/kernel/javaklass.ae \
  -e '$a (defn- zz [x] (or (ctl? "vtable") (ctl? x)))'
mutant klass-jvm-eval java-klass "FAIL control klass:forname: defined in $src but not in java-klass's list" arbace/kernel/jvmeval.ae \
  -e '/^ *"klass:forname" \[/d'
mutant klass-dropped java-klass "FAIL control klass:serial-kind: defined in $src but not in java-klass's list" bin/lib/core/java-klass \
  -e 's/ serial-site serial-kind"$/ serial-site"/'
src="arbace.kernel.javaemit's ctl? (and its j2g's and check's tests of *control*)"
mutant emit-arm java-emit "FAIL control emit:zz-new: defined in $src but not in java-emit's list" arbace/kernel/javaemit.ae \
  -e '$a (defn- zz [] (ctl? "zz-new"))'
mutant emit-unread java-emit "FAIL java-emit's reader: arbace/kernel/javaemit_j2g.ae:" arbace/kernel/javaemit_j2g.ae \
  -e 's/(= "store-name" je\/\*control\*)/(#{"store-name"} je\/*control*)/'
mutant emit-dropped java-emit "FAIL control emit:unread: defined in $src but not in java-emit's list" bin/lib/core/java-emit \
  -e '/^unread \^failed/d'
mutant emit-listed java-emit "FAIL control emit:zz-listed: in java-emit's list but not defined in $src" bin/lib/core/java-emit \
  -e 's/^emit_world_store="store door store-name"$/emit_world_store="store door store-name zz-listed"/'
src="tools/managedrun's MANAGEDRUN_CONTROL switch"
mutant managed-arm managed-sample "FAIL control zz-new: defined in $src but not in managed-sample's list" tools/managedrun/main.go \
  -e 's/^\tcase "wind-up":$/\tcase "zz-new":\n&/'
mutant managed-dropped managed-sample "FAIL control wind-up: defined in $src but not in managed-sample's list" bin/lib/core/managed-sample \
  -e 's/^managed_ctls="\(.*\) wind-up /managed_ctls="\1 /'
mutant managed-unread managed-sample "FAIL managed-sample's reader: tools/managedrun/main.go:" tools/managedrun/main.go \
  -e '$a func zz() bool { return os.Getenv("MANAGEDRUN_CONTROL") == "zz" }'
src="tools/boundrun's tests of CORE_BOUND_CONTROL"
mutant bound-eq bound-sample "FAIL control zz-new: defined in $src but not in bound-sample's list" tools/boundrun/duo.go \
  -e '$a func zz(ctl string) bool { return ctl == "zz-new" }'
mutant bound-case bound-sample "FAIL control zz-case: defined in $src but not in bound-sample's list" tools/boundrun/duo.go \
  -e 's/^\tcase "pass-reentry":$/\tcase "zz-case":\n&/'
mutant bound-unread bound-sample "FAIL bound-sample's reader: tools/boundrun/duo.go:" tools/boundrun/duo.go \
  -e '$a func zz(ctl string) bool { return strings.HasPrefix(ctl, "zz") }'
mutant bound-dropped bound-sample "FAIL control hs-lost-root: defined in $src but not in bound-sample's list" bin/lib/core/bound-sample \
  -e 's/ hs-recursive hs-lost-root hs-lost-export"$/ hs-recursive hs-lost-export"/'
mutant bound-listed bound-sample "FAIL control zz-listed: in bound-sample's list but not defined in $src" bin/lib/core/bound-sample \
  -e 's/ main-twice js-static js-dynamic"$/ main-twice js-static js-dynamic zz-listed"/'
mutant bound-family bound-sample "FAIL control depth-*: defined in $src but not in bound-sample's list" bin/lib/core/bound-sample \
  -e 's/^bound_ctls_duo="pass-escape pass-reentry depth-20 /bound_ctls_duo="pass-escape pass-reentry /'

# the helper's results: a listed control with no result fails by its name, every one with its result passes
out=$(root=$here; . "$here/bin/lib/core/control-list.bash"; ctl_results verb "a b c" " a c"; echo "status $?")
if grep -qxF "FAIL control b: in verb's list and run to no result" <<< "$out" && grep -qx 'status 1' <<< "$out"; then ok "ctl_results: a listed control run to no result fails by its name"
else bad "ctl_results: a listed control with no result: $(tr '\n' ' ' <<< "$out")"; fi
out=$(root=$here; . "$here/bin/lib/core/control-list.bash"; ctl_results verb "a b" "b x a"; echo "status $?")
if grep -qx 'status 0' <<< "$out" && ! grep -q FAIL <<< "$out"; then ok "ctl_results: each listed control with its result passes"
else bad "ctl_results: every result there: $(tr '\n' ' ' <<< "$out")"; fi
# the planted control's own: under a comparison that passes whatever the lists, the plant must fail (it judges, not echoes)
out=$(root=$here; . "$here/bin/lib/core/control-list.bash"; ctl_compare() { echo "ok   blind"; return 0; }; ctl_planted verb src "a b" "a b"; echo "status $?")
if grep -qxF "FAIL control verb-list: the list without a passed" <<< "$out" && grep -qxF "FAIL control verb-list: the list with ctl-planted-nowhere passed" <<< "$out" \
   && grep -qx 'status 1' <<< "$out"; then ok "ctl_planted: a comparison that judges nothing fails both plants by name"
else bad "ctl_planted under a blind comparison: $(tr '\n' ' ' <<< "$out")"; fi

rm -rf "$T"
[ $fail = 0 ] && echo "control-lists-test: ok" || echo "control-lists-test: FAIL"
exit $fail
