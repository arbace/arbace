#!/bin/bash
# bin/'s help against its header (queue 729, beside core-kernel-help-test, queue 727): every script that prints its help with
# a sed of its own header (`sed -n '2,...p' "$0"`: bin/ and bin/lib/, found by grep) prints the header whole and nothing past
# it: line 2 to the first line that is not a comment, comment marks stripped (a script may leave the `# ` marks on its lines:
# both sides are stripped before they are compared). The fragility this replaced: `sed -n '2,NNp'`, a range every edit of a
# header left short (llvmi, wai, ...) or past it (it printed code), found by hand. Then the controls, each a copy of
# bin/gate-policy with its marker range changed to a fixed one short of the header, or past it, which must be refused.
# About 2 s (the scripts' -h, each under a 15 s timeout), no executable, no build. Run by the gate's makefile step (test/gate/steps.edn),
# out of test/gate/ so that gate-tests neither runs it nor keys on bin/.
# Excluded by name, with the reason:
#   bin/repr-python  prints chosen parts of its header on purpose (two sed prints, not the whole header)
#   bin/pyi          prints up to its "# Environment:" line, the header goes on past it (a marker of its own, not a range)
# Usage: test/bin/help-header-test.bash
set -uo pipefail
here=$(cd "$(dirname "$0")/../.." && pwd)
export TMPDIR=${TMPDIR:-$here/.tmp/tmp}
mkdir -p "$TMPDIR"
T=$TMPDIR/help-header-test
rm -rf "$T"; mkdir -p "$T"
fail=0
ok() { echo "ok   $*"; }
bad() { echo "FAIL $*"; fail=1; }

# judge SCRIPT [ARG...]: SCRIPT's help (stdout and stderr) against its header; status 1 when they differ, the line counts said
judge() {
  local s=$1; shift
  awk 'NR == 1 { next } !/^#/ { exit } { sub(/^# ?/, ""); print }' "$s" > "$T/header"
  (cd "$here" && timeout 15 "$s" "$@" > "$T/help.raw" 2>&1 < /dev/null)
  sed 's/^# \{0,1\}//' "$T/help.raw" > "$T/help"
  cmp -s "$T/help" "$T/header" ||
    { echo "-h prints $(wc -l < "$T/help") lines, the header is $(wc -l < "$T/header") (line 2 to its first non-comment line)"; return 1; }
}

n=0
while IFS= read -r f; do
  case $f in bin/repr-python|bin/pyi) continue ;; esac
  [ -x "$here/$f" ] || continue
  # bin/heavy-lock and bin/oi take -h as a command: their help is the no-argument one
  case $f in bin/heavy-lock|bin/oi) args=() ;; *) args=(-h) ;; esac
  n=$((n + 1))
  if out=$(judge "$here/$f" "${args[@]}"); then :; else bad "$f: $out"; fi
done < <(cd "$here" && grep -rlE "sed -n '2,[^']*p' \"\\\$0\"" bin | sort)
[ $fail = 0 ] && ok "$n scripts: -h prints the header whole"
[ $n -ge 60 ] || bad "only $n scripts found with a sed of their header (60 expected at least)"

# the controls: gate-policy's help (it reads nothing for -h) by a fixed range
F=$T/tree
mkdir -p "$F/bin"
control() { # NAME RANGE: gate-policy printing sed -n '2,RANGEp' must be refused
  sed "s|sed -n '2,/^set -/p'|sed -n '2,$2p'|" "$here/bin/gate-policy" > "$F/bin/gate-policy"; chmod +x "$F/bin/gate-policy"
  if cmp -s "$here/bin/gate-policy" "$F/bin/gate-policy"; then bad "control $1: the edit changed nothing"
  elif out=$(judge "$F/bin/gate-policy" -h); then bad "control $1: passed"
  else ok "control $1: refused ($out)"; fi
}
if judge "$here/bin/gate-policy" -h > /dev/null; then
  control short-range 5
  control past-range 40
else bad "the control's base, bin/gate-policy, fails"; fi

rm -rf "$T"
[ $fail = 0 ] && echo "help-header-test: ok" || echo "help-header-test: FAIL"
exit $fail
