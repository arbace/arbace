#!/bin/bash
# The callees of each body, rust-front's beside rustc's MIR's (core.callees; doc/core/SPEC.md §15.5, a method by the traits in scope).
# By hand: it asks the pinned rustc. rust-traits-1223, after the review's driver.
#
#   test/core/k2/probes/callees.bash FILE.rs...   paths from the checkout; the front's data in K2_DIR/front, as run.bash stages it
#   RUSTC=PATH   the pinned rustc (default the main checkout's .tmp/rust-1.99.1's); a `// rf: edition N` line is the program's edition
set -uo pipefail
root=$(cd "$(dirname "$0")/../../../.." && pwd); cd "$root"
. bin/lib/tmpdir.bash
. bin/lib/tools.bash
. bin/lib/repr-rust/front-records.bash
main=$(cd "$(git rev-parse --path-format=absolute --git-common-dir)/.." && pwd)
rustc=${RUSTC:-$main/.tmp/rust-1.99.1/root/usr/bin/rustc}
[ -x "$rustc" ] || { echo "callees: no rustc at $rustc (bin/repr-rust rustc)" >&2; exit 1; }
w=${K2_DIR:-$root/.tmp/k2probe/callees}; rm -rf "$w/mir"; mkdir -p "$w/mir" "$w/front"
std=$(rfr_stage std) || exit 1; ln -sf "$std/std-names.edn" "$std/std-iface.edn" "$w/front/"
for f in "$@"; do
  n=$(basename "$f" .rs); ed=$(sed -n 's|^// rf: edition ||p' "$f" | head -1)
  RUSTC_BOOTSTRAP=1 "$rustc" --edition "${ed:-2024}" -A warnings -C overflow-checks=on -C panic=abort -Zmir-opt-level=0 -Ztrim-diagnostic-paths=no \
    --emit=mir -o "$w/mir/$n.mir" "$f" > /dev/null 2> "$w/mir/$n.err" || rm -f "$w/mir/$n.mir"
done
RF_SRC_ROOT=$root arbace_tool -p "$root/test" -m core.callees "$w/front" "$w/mir" "$@" 2>&1 | grep -v -E '^Reflection warning|recur arg|^Auto-boxing'
