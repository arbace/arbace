#!/bin/bash
# The fma-checks never say "no FMA instruction" of an executable nobody looked at (gate-asked-0102). Until 2027-01-01 each read Go's
# objdump through `| grep … | sort | uniq -c > fma.txt || true`: an objdump that failed left an empty list, and an empty list passed
# (c-check-essential, oi-, si-, wasm- and asm-amd64-essential, pyi-fma-check, jsi-fma-check). Now tools/fmacheck/fused.bash's
# fused_lines lists the instructions and fails when objdump does, or when no function was shown. A stand-in for Go's objdump.
# gate-tests: light (the essential step gate-tests-light, not gate-tests)
set -uo pipefail
here=$(cd "$(dirname "$0")/../.." && pwd)
export TMPDIR=${TMPDIR:-$here/.tmp/tmp}; mkdir -p "$TMPDIR"
t=$(mktemp -d "$TMPDIR/fail-open-fused-test.XXXXXX"); trap 'rm -rf "$t"' EXIT
n=0 fail=0
ok() { n=$((n + 1)); echo "ok   $1"; }
no() { n=$((n + 1)); fail=1; echo "FAIL $1"; }
mkdir -p "$t/bin"
printf '#!/bin/bash\ncat "%s/said"; exit "$(cat "%s/status")"\n' "$t" "$t" > "$t/bin/go"; chmod +x "$t/bin/go"
text='TEXT arbace/ci.add(SB) /print/ci/call.go
  call.go:7	0x1000	1f420000	FADDD F0, F1, F2	
TEXT arbace/crt.fma(SB) /print/crt/call.go
  call.go:9	0x2000	1f420000	FMADDD F0, F1, F2, F3	
  call.go:9	0x2004	1f420000	VFNMSUB231SD X0, X1, X2	
  call.go:11	0x2008	94000000	CALL arbace/crt.fmadd(SB)	'
said() { printf '%s' "${1:+$1$'\n'}" > "$t/said"; echo "$2" > "$t/status"; }
# judge [SED]: the cases of fused.bash, or of its text changed by SED; a line "missed: CASE" for each that does not hold
judge() (
  . "$here/tools/fmacheck/fused.bash"
  [ -z "${1:-}" ] || eval "$(sed "$1" "$f")"
  said "$text" 0; out=$(fused_lines "$t" F E 2> "$t/err") && [ "$(echo $out)" = "2 call.go:9" ] || echo "missed: the FMA lines, each with its count"
  out=$(fused_lines "$t" F E dir 2> "$t/err") && [ "$(echo $out)" = "2 crt/call.go:9" ] || echo "missed: the lines with their package's directory"
  said "${text%%$'\n'TEXT arbace/crt*}" 0; out=$(fused_lines "$t" F E 2> "$t/err") && [ -z "$out" ] || echo "missed: functions without an FMA instruction pass, an empty list"
  said "" 1; fused_lines "$t" F E > "$t/out" 2> "$t/err" && echo "missed: an objdump that failed at once"
  said "${text%%$'\n'TEXT arbace/crt*}" 137; fused_lines "$t" F E > "$t/out" 2> "$t/err" && echo "missed: an objdump killed half-way"
  said "" 0; fused_lines "$t" F E > "$t/out" 2> "$t/err" && echo "missed: an executable without such a function"
  true
)
set +o pipefail   # (fused_lines sets it itself: a caller may not)
f=$here/tools/fmacheck/fused.bash
m=$(judge); [ -z "$m" ] && ok "fused_lines: the lines counted, a failed or killed objdump and no function refused" || no "fused_lines: $m"
# controls: without pipefail, or without the count of functions, the cases are missed
for c in 's/^  set -o pipefail$//:killed half-way' 's/if (!seen)/if (0)/:without such a function'; do
  sed "${c%:*}" "$f" > "$t/mutant.bash"
  m=$(judge "${c%:*}")
  if cmp -s "$f" "$t/mutant.bash"; then no "control: nothing changed by ${c%:*}"
  elif [[ $m == *"${c##*:}"* ]]; then ok "control ${c%:*}: found"; else no "control ${c%:*}: not found"; fi
done
# no script of bin/ reads objdump's silence itself
if h=$(grep -rnE 'tool objdump .*\|' "$here/bin" | grep -v ':[0-9]*: *#' | grep -v '(go tool objdump)'); then no "a script pipes Go's objdump itself: $h"
else ok "every fused instruction is asked through fused_lines ($(grep -rlE '^ *fused_lines ' "$here/bin" | wc -l) scripts)"; fi
echo "fail-open-fused-test: $n checks, $([ $fail = 0 ] && echo "all ok" || echo "FAILED")"
exit $fail
