#!/bin/bash
# The quiet grep under pipefail (queue 734) in the core's run slices (bin/lib/core/*-run): `WRITER | grep -q PAT` under
# `set -o pipefail` takes the no-match branch when grep exits at its first match and the writer, still writing, dies of
# SIGPIPE (141). Each control takes the guard's own text from the slice (a function whole, or the statement found by its
# text), runs it under pipefail on fabricated input whose match comes first and is followed by 5000 more lines, and checks
# the branch taken; a clean input checks the other branch. Against the files before 734's fixes the overrun cases fail.
# Since 746 the counts also with a grep that stops at its first match without draining its input; against the files
# before 746 those cases fail.
# Seconds, no build, no executable.
# Usage: test/bin/pipefail-grep-core-test.bash
set -uo pipefail
here=$(cd "$(dirname "$0")/../.." && pwd)
root=$here; . "$here/bin/lib/tmpdir.bash"
T=$(mktemp -d "$TMPDIR/pipefail-grep-core-test.XXXXXX") || exit 2
[ -n "${KEEP:-}" ] || trap 'rm -rf "$T"' EXIT
n=0 bad=0
ok() { n=$((n + 1)); echo "ok   $*"; }
no() { n=$((n + 1)); bad=$((bad + 1)); echo "FAIL $*"; }
# line FILE ERE: the one line of FILE matching ERE
line() {
  local l; l=$(grep -E -- "$2" "$here/$1")
  [ "$(grep -c . <<< "$l")" = 1 ] || { echo "pipefail-grep-core-test: $1: not one line matches '$2'" >&2; exit 2; }
  printf '%s\n' "$l"
}
# span FILE START END: FILE's lines from the first matching the ERE START to the next matching the ERE END
span() {
  local s; s=$(S=$2 E=$3 awk 'f == 0 && $0 ~ ENVIRON["S"] {f = 1} f {print} f && $0 ~ ENVIRON["E"] {exit}' "$here/$1")
  [ -n "$s" ] || { echo "pipefail-grep-core-test: $1: no span from '$2'" >&2; exit 2; }
  printf '%s\n' "$s"
}
goi_log() { # FILE FIRST: FIRST, then 5000 goi lines of regions no tree took
  { echo "$2"; for ((i = 0; i < 5000; i++)); do echo "goi main.init.$i var-init -"; done
    echo "core main.main 1"; } > "$1"
}

# 1. go-run's go --run: a function on goi first of 5000 goi lines makes the program refused, not core
eval "$(span bin/lib/core/go-run '^go_log_class\(\) \{' '^}')"
go_class() { local cls det; IFS=$'\t' read -r cls det <<< "$(go_log_class "$1/core.out.log")"; echo "$cls"; }
mkdir -p "$T/g1" "$T/g2"; echo out > "$T/g1/core.out"; echo out > "$T/g2/core.out"
goi_log "$T/g1/core.out.log" "goi main.f main.f(x) goi-only"
goi_log "$T/g2/core.out.log" "goi main.init var-init main.w"
c=$(go_class "$T/g1"); [ "$c" != core ] && ok "go-run: a goi function first of 5000 goi lines classed $c" || no "go-run: a goi function first of 5000 goi lines classed core"
c=$(go_class "$T/g2"); [ "$c" = core ] && ok "go-run: only initializers on goi, core" || no "go-run: only initializers on goi classed $c"

# 2. go-run's go_sample_run: the same log fails the sample
eval "$(span bin/lib/core/go-run '^go_sample_run\(\) \{' '^}')"
go_one() { echo "0 0.01"; } # the runs' files fabricated beside
go_channels() { echo same; }
exe=none
for s in s1 s2; do mkdir -p "$T/gs/$s"; echo out > "$T/gs/$s/core.out"; echo out > "$T/gs/$s/goi.out"; done
goi_log "$T/gs/s1/core.out.log" "goi main.f main.f(x) goi-only"
goi_log "$T/gs/s2/core.out.log" "goi main.init var-init -"
o=$(go_sample_run "$T/gs" s1 f ns u); st=$?
[ $st = 1 ] && [[ $o == *"not wholly on the evaluator"* ]] && ok "go-run sample: a goi function first of 5000 goi lines fails" || no "go-run sample: a goi function first of 5000 goi lines passed ($st: $o)"
o=$(go_sample_run "$T/gs" s2 f ns u); st=$?
[ $st = 0 ] && ok "go-run sample: only initializers on goi passes" || no "go-run sample: only initializers on goi failed ($st: $o)"

# 3. python-run's py_report --lib-test: 3000 different modules (awk's writes past its buffer) before 2000 equal ones
eval "py_rc() { local w=\$1 rc=0
$(line bin/lib/core/python-run '"\$w/lt\.tsv".*&& rc=1$')
echo \$rc; }"
mkdir -p "$T/py/d" "$T/py/e"
{ for ((i = 0; i < 3000; i++)); do printf 'module.number%d\tdifferent\tx\ty\tpass\n' $i; done
  for ((i = 1; i <= 2000; i++)); do printf 'm%d\tequal\tok\tok\tpass\n' $i; done; } > "$T/py/d/lt.tsv"
for ((i = 1; i <= 50; i++)); do printf 'm%d\tequal\tok\tok\tpass\n' $i; done > "$T/py/e/lt.tsv"
[ "$(py_rc "$T/py/d")" = 1 ] && ok "python-run --lib-test: 3000 different modules fail" || no "python-run --lib-test: 3000 different modules passed"
[ "$(py_rc "$T/py/e")" = 0 ] && ok "python-run --lib-test: every module equal passes" || no "python-run --lib-test: every module equal failed"

# 4-5. wasm-run's run-sample: a row that does not pass first of 5000, in the sample and in the speed run
eval "wasm_rows() { local w=\$1
if $(line bin/lib/core/wasm-run '^  if .*grep -v .*"\$w/rows\.core" \|' | sed -e 's/^ *if //' -e 's/; then$//'); then echo bad; else echo good; fi; }"
eval "wasm_speed() { local w=\$1 fails=0
$(line bin/lib/core/wasm-run '"\$w/speed/rows\.core" \| grep -[a-z]+ ' | sed 's/^ *//') > /dev/null
echo \$fails; }"
rows() { # FILE FIRST
  { echo "$2"; for ((i = 0; i < 5000; i++)); do echo "[\"testsuite/wasm-run-sample.wast:$i\" :pass \"\"]"; done; } > "$1"
}
mkdir -p "$T/wa/b/speed" "$T/wa/g/speed"
rows "$T/wa/b/rows.core" '["testsuite/wasm-run-sample.wast:0" :fail "a trap"]'; cp "$T/wa/b/rows.core" "$T/wa/b/speed/rows.core"
rows "$T/wa/g/rows.core" '["valid/x" :fail "valid rows are not judged here"]'; cp "$T/wa/g/rows.core" "$T/wa/g/speed/rows.core"
[ "$(wasm_rows "$T/wa/b")" = bad ] && ok "wasm-run sample: a failing row first of 5000 fails" || no "wasm-run sample: a failing row first of 5000 passed"
[ "$(wasm_rows "$T/wa/g")" = good ] && ok "wasm-run sample: every judged row passing passes" || no "wasm-run sample: every judged row passing failed"
[ "$(wasm_speed "$T/wa/b")" = 1 ] && ok "wasm-run speed: a failing row first of 5000 fails" || no "wasm-run speed: a failing row first of 5000 passed"
[ "$(wasm_speed "$T/wa/g")" = 0 ] && ok "wasm-run speed: every judged row passing passes" || no "wasm-run speed: every judged row passing failed"

# 6-9. the counts (746): `WRITER | grep -vc PAT > /dev/null` held only because GNU grep, seeing /dev/null, stops at the
# first match and then drains its stdin; a grep that stops without draining (ugrep does) leaves the writer 141. Here such
# a grep: -m1 added to each count (a stop at the first selected line, no drain); the count read from a pipe holds
grep() { local a; for a; do case $a in --*) ;; -*c*) command grep -m1 "$@"; return ;; esac; done; command grep "$@"; }
c=$(go_class "$T/g1"); [ "$c" != core ] && ok "go-run, a grep that does not drain: a goi function first of 5000 goi lines classed $c" || no "go-run, a grep that does not drain: classed core"
o=$(go_sample_run "$T/gs" s1 f ns u); st=$?
[ $st = 1 ] && ok "go-run sample, a grep that does not drain: a goi function first of 5000 goi lines fails" || no "go-run sample, a grep that does not drain: passed ($st)"
[ "$(wasm_rows "$T/wa/b")" = bad ] && ok "wasm-run sample, a grep that does not drain: a failing row first of 5000 fails" || no "wasm-run sample, a grep that does not drain: passed"
[ "$(wasm_speed "$T/wa/b")" = 1 ] && ok "wasm-run speed, a grep that does not drain: a failing row first of 5000 fails" || no "wasm-run speed, a grep that does not drain: passed"
unset -f grep

echo "pipefail-grep-core-test: $((n - bad)) of $n passed"
[ $bad = 0 ]
