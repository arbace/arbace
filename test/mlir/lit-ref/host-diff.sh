#!/usr/bin/env bash
# By hand, never in a gate: the lit tools ported from llvm/utils (split-file, count) against the host's LLVM 23.1.7 builds of them
# (the pin is 23.1.5; the sources read are the pin's). usage: test/mlir/lit-ref/host-diff.sh WORK. Prints `same CASE` per split-file case
# and mode, DIFF with both sides otherwise, then count's summary. doc/mlir/LIT.md, "23.1.7 against the pin".
set -euo pipefail
here=$(cd "$(dirname "$0")" && pwd); root=$(cd "$here/../../.." && pwd)
work=${1:?usage: host-diff.sh WORK}; mkdir -p "$work"; work=$(cd "$work" && pwd)
python3 -I - "$work" <<'PY'
import sys
w = sys.argv[1]
cases = {
 'basic': "hdr\n#--- a.txt\none\ntwo\n//--- b/c.txt\nthree\n", 'lead': "x\ny\n#--- a\nA\n#--- b\nB\n",
 'empty-part': "#--- a\n#--- b\nB\n", 'dup': "#--- a\n1\n#--- a\n2\n", 'none': "no markers here\n", 'semi': ";--- a\nA\n;--- b\nB\n",
 'bad-name': "#--- ../x\nA\n", 'abs-name': "#--- /abs\nA\n", 'nonl': "#--- a\nA", 'crlf': "#--- a\r\nA\r\n#--- b\r\nB\r\n",
 'space': "#---  a \nA\n", 'dir-as-file': "#--- a/b\nX\n#--- a\nY\n", 'dotdot-inside': "#--- a/../b\nX\n",
 'trailing-marker': "#--- a\nA\n#---\nB\n", 'noname': "#--- \nA\n", 'prefix-text': "#--- a\nA\nfoo #--- b\nnot a marker\n",
 'long-sep': "#---- a\nA\n", 'two-char-comment': "//--- a\nA\n// --- b\nB\n", 'asm-comment': "@--- a\nA\n", 'xml': "<!--- a\nA\n",
}
for k, v in cases.items():
    open(w + '/' + k + '.in', 'w', newline='').write(v)
PY
# shellcheck source=/dev/null
. "$root/bin/lib/tmpdir.bash"; . "$root/bin/lib/tools.bash"
LIT_DIFF_DIR=$work arbace_tool "$here/split-file-diff.ae"
arbace_tool "$here/count-diff.ae"
