# Sourced by the fma-checks (bin/lib/ci/fma-check, bin/oi, bin/si, bin/wai, bin/pyi, bin/repr-asm, bin/lib/jsi/fma.bash, bin/hsi): an
# executable's fused multiply-adds.
# fused_lines GO FUNCS EXE [dir]: "COUNT FILE:LINE" for each FMA instruction Go's objdump shows in EXE's functions named by the regular
# expression FUNCS (GO a GOROOT); with dir, "COUNT DIR/FILE:LINE", DIR the directory of the function's own file. Its status is not 0
# when objdump failed or EXE has no such function: then nothing was looked at, and an empty list says nothing (until 2027-01-01 the
# checks read it as "no FMA instruction"). test/gate/fail-open-fused-test.bash holds it to that.
fused_lines() (
  set -o pipefail
  "$1/bin/go" tool objdump -s "$2" "$3" | awk -v dir="${4:-}" -v what="$2 in $3" '
    /^TEXT /{ seen = 1; n = split($3, a, "/"); d = dir == "" ? "" : (n >= 2 ? a[n-1] : "-") "/"; next }
    tolower($0) ~ /[[:space:]]v?fn?m(add|sub)[0-9a-z]*[[:space:]]/ { print d $1 }
    END { if (!seen) { print "fused_lines: no function looked at: " what > "/dev/stderr"; exit 3 } }' | sort | uniq -c
)
