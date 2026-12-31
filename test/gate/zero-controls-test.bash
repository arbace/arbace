#!/bin/bash
# gate-tests: light
# A check whose list of negative controls is empty shows nothing and must fail (bin/lib/tools.bash's controls_listed, one function for
# every such check):
#  1. the function: a list with a control passes; one gone, empty, of notes and blank lines, or of `_check/` twins alone fails by name
#  2. the callers, by their text: every loop of bin/ and test/asm/rv64i-go over a list of controls is followed or preceded in its file by a
#     call on the same list whose failure is taken (`||`); a loop that is held otherwise stands in the table below with the way
#  3. the reader of 2 itself: a file with such a loop and no call, and one whose call's status is dropped, are told
# Usage: test/gate/zero-controls-test.bash   (seconds, no executable)
set -u
here=$(cd "$(dirname "$0")/../.." && pwd)
mkdir -p "${TMPDIR:-$here/.tmp/tmp}"
t=$(mktemp -d "${TMPDIR:-$here/.tmp/tmp}/zero-controls.XXXXXX") || exit 2
trap 'rm -rf "${t:?}"' EXIT
bad=0
ok() { echo "ok   $*"; }
no() { bad=$((bad + 1)); echo "FAIL $*"; }

# ---- 1. the function, under the callers' options
f=$here/bin/lib/tools.bash
grep -q '^controls_listed() {' "$f" || { echo "FAIL bin/lib/tools.bash has no controls_listed"; exit 1; }
{ echo 'set -euo pipefail'; echo "root=$t"; sed -n '/^controls_listed() {/,/^}/p' "$f"; echo 'controls_listed "a check" "$1"'; } > "$t/run"
listed() {  # WANT NAME: the list $t/NAME
  local want=$1 out st=0
  out=$(bash "$t/run" "$t/$2" 2>&1) || st=$?
  if [ "$want" = 0 ]; then [ "$st" = 0 ] && [ -z "$out" ] && ok "$2: passes, nothing said" || no "$2: status $st: $out"
  elif [ "$st" = 1 ] && grep -qF "   FAIL a check: $2 lists no negative control" <<< "$out"; then ok "$2: fails by name"
  else no "$2: status $st: $out"; fi
}
printf '# a note\n\n_control/x a b\n' > "$t/one"
printf '; a note\nx\ty\tz' > "$t/no-line-end"
printf '  {:id "_control/x"}\n' > "$t/edn-line"
: > "$t/empty"
printf '# a note\n\n  ; another\n \t\n' > "$t/notes"
printf '# a note\n_check/x a self\n  _check/y b self\n' > "$t/twins"
listed 0 one; listed 0 no-line-end; listed 0 edn-line; listed 1 empty; listed 1 notes; listed 1 twins; listed 1 gone
st=0; bash "$t/run" <(printf 'x y\n') || st=$?; [ "$st" = 0 ] && ok "a process substitution with a control passes" || no "a process substitution: status $st"

# ---- 2. the callers. FILE LIST WAY: a loop held otherwise
held='bin/java-check "$work/controls.ids" refused when empty where it is written
bin/repr-asm "$root/test/asm/a64m/controls.txt" the controls held by name in the script
bin/lib/hsi/check "$root/test/haskell/hsi-controls.txt" its count of controls run
bin/lib/hsi/prim "$dir/controls.tsv" its count of controls run
bin/lib/jsi/aot.bash "$root/test/js/controls-aot.txt" fails without a line of controls.tsv'
# unheld ROOT FILE...: FILE<TAB>LIST of each loop over a list of controls (`done < LIST`, or `done < <(... "LIST" ...)`) without a call
# `controls_listed WHO LIST ||` in the same file; LIST any quoted word whose last part, or whose variable, says controls or ctl
unheld() {
  local r=$1 f l; shift
  for f; do
    grep -oE 'done < .*' "$r/$f" | grep -oE '"[^" ]*(controls|ctl)[^"/ ]*"' | sort -u | while IFS= read -r l; do
      case $l in *'$('*) continue ;; esac
      grep -qE '\|\|( |$)' <<< "$(grep -F 'controls_listed "' "$r/$f" | grep -F -- "$l")" || printf '%s\t%s\n' "$f" "$l"
    done
  done
}
mapfile -t files < <(cd "$here" && grep -rlE 'done < .*(controls|ctl)' bin test/asm/rv64i-go | LC_ALL=C sort)
[ ${#files[@]} -ge 25 ] && ok "${#files[@]} files with a loop over controls read" || no "only ${#files[@]} files with a loop over controls found"
unheld "$here" "${files[@]}" > "$t/unheld"
while IFS=$'\t' read -r f l; do
  grep -qF -- "$f $l " <<< "$held" || no "$f: its loop over $l runs no control and says nothing when the list is empty (controls_listed)"
done < "$t/unheld"
while IFS= read -r line; do
  f=${line%% *} l=${line#* }; l=${l%%\" *}\"
  grep -qxF -- "$f"$'\t'"$l" "$t/unheld" || no "$f: the table's $l is no such loop any more"
done <<< "$held"
[ $bad = 0 ] && ok "every loop over a list of controls held"

# ---- 3. the reader
mkdir -p "$t/m"
printf 'while read -r c; do x; done < "$root/a/controls.txt"\n' > "$t/m/none"
printf 'while read -r c; do x; done < "$controls"\ncontrols_listed "x" "$controls"\n' > "$t/m/dropped"
printf 'while read -r c; do x; done < <(grep -v ^# "$root/a/controls.list")\ncontrols_listed "x" "$other_controls" || bad=1\n' > "$t/m/other"
printf 'while read -r c; do x; done < "$ctl"\ncontrols_listed "x" "$ctl" || bad=1\n' > "$t/m/good"
got=$(unheld "$t/m" none dropped other good | cut -f1 | tr '\n' ' ')
[ "$got" = "none dropped other " ] && ok "the reader tells a loop without a call, with a dropped status, with another list's call" || no "the reader told: $got"

[ $bad = 0 ] && echo "zero-controls-test: ok" || echo "zero-controls-test: $bad failed"
[ $bad = 0 ]
