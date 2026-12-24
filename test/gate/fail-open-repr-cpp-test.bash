#!/bin/bash
# repr-cpp's pp-check never judges an earlier run's reference (fail-open-1222, the sweep's: main's rule, every step of the final proof
# must be able to fail). The steps cpp-read-essential, cpp-pp's parts and cpp-ppref's fidelity run the own reference (tools/ppref)
# into WORK/ID/ref/NAME.{pp,lex}[.status], which arbace.repr.cpp.ppcheck's judge reads; a run without --record cleared WORK/ID/port
# and files.tsv only, and a chunk the reference failed on is only echoed, so the earlier run's outputs were judged. Now each
# corpus's ref/ is cleared before the reference's lists are made. The clearing block run alone on a planted work directory.
# gate-tests: light (the essential step gate-tests-light, not gate-tests)
set -uo pipefail
here=$(cd "$(dirname "$0")/../.." && pwd)
export TMPDIR=${TMPDIR:-$here/.tmp/tmp}; mkdir -p "$TMPDIR"
t=$(mktemp -d "$TMPDIR/fail-open-repr-cpp-test.XXXXXX"); trap 'rm -rf "$t"' EXIT
n=0 fail=0
ok() { n=$((n + 1)); echo "ok   $1"; }
no() { n=$((n + 1)); fail=1; echo "FAIL $1"; }
f=$here/bin/lib/repr-cpp/pp-check
line=$(grep -n '^  for id in "${ids\[@\]}"; do rm -rf "${work:?}/$id/ref"; done$' "$f" | cut -d: -f1)
lists=$(grep -n 'arbace_tool -m arbace.repr.cpp.ppcheck ref-lists' "$f" | cut -d: -f1)
[ -n "$line" ] && [ -n "$lists" ] && [ "$line" -lt "$lists" ] && ok "pp-check: ref/ cleared before the reference's lists" || no "pp-check: ref/ not cleared before ref-lists ($line, $lists)"
work=$t/w ids=(cpp-lexical gxx-dg)
mkdir -p "$work/cpp-lexical/ref/a" "$work/gxx-dg/ref" "$work/ref/predef"
echo 0 > "$work/cpp-lexical/ref/a/x.cpp.pp.status"; echo stale > "$work/gxx-dg/ref/y.C.lex"; echo keep > "$work/ref/has.tsv"
eval "$(sed -n "${line}p" "$f")"
[ ! -e "$work/cpp-lexical/ref" ] && [ ! -e "$work/gxx-dg/ref" ] && ok "a corpus's earlier reference outputs are gone" || no "an earlier reference output kept"
[ -f "$work/ref/has.tsv" ] && ok "the shared WORK/ref (has.tsv, predef) is left to ref-lists" || no "WORK/ref removed"
echo "fail-open-repr-cpp-test: $n checks, $([ $fail = 0 ] && echo "all ok" || echo "FAILED")"
exit $fail
