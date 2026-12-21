#!/bin/bash
# repr/rust's round-trip judges held to queue 871's rules (test/judges/lib.bash; after-tag 213 and 214): the tree and
# interface levels (compare-file, compare-crate: 861's F1 cure, the same lines), native-check --trees (bin/repr-rust's
# same_trees), the behaviour level (compare-run) and the lowered and code levels (compare-code), whose rows come from jobs
# (bin/lib/repr-rust/run-program, code-unit) and are held to the plan. rustc's helper stands in as empty files and
# fabricated rows. JUDGES_BASE=REV: the cases against REV's arbace/repr/rust.ae and bin/repr-rust.
here=$(cd "$(dirname "$0")/../.." && pwd)
. "$here/test/judges/lib.bash"
judges_overlay arbace/repr/rust.ae
script=$(base_file bin/repr-rust)
d=$scratch/rs; mkdir -p "$d/o/c" "$d/c/c" "$d/ref" "$d/nat"
for f in o/F.tree c/F.tree o/F.lines c/F.lines o/c/c.json c/c/c.json ref/F.rs.tree ref/F.rs.lines nat/F.rs.tree nat/F.rs.lines; do : > "$d/$f"; done
st() { ae -e "(require 'arbace.repr.rust) (prn (:status $1))" 2>&1 | tail -1; }
# rule 1: two empty sides
s=$(st "(arbace.repr.rust/compare-file \"$d/o/F.tree\" \"$d/c/F.tree\" \"$d/o/F.lines\" \"$d/c/F.lines\")")
judge "rule 1, the tree level: two empty trees and lines are $s" "$([ "$s" != :ok ]; echo $?)"
s=$(st "(arbace.repr.rust/compare-crate \"$d/o\" \"$d/c\" \"c\")")
judge "rule 1, the interface level: two empty JSON are $s" "$([ "$s" != :ok ]; echo $?)"
# native-check --trees: the comparison as the script has it (the base's inline cmp -s, the tip's same_trees)
if grep -q '^same_trees()' "$script"; then
  eval "$(sed -n '/^same_trees()/,/^}/p' "$script")"
else
  grep -q 'if cmp -s "$nc/ref/$i/$f.tree" "$nc/native/$i/$f.tree" && cmp -s "$nc/ref/$i/$f.lines" "$nc/native/$i/$f.lines"' "$script" || exit 2
  same_trees() { cmp -s "$1.tree" "$2.tree" && cmp -s "$1.lines" "$2.lines"; }
fi
same_trees "$d/ref/F.rs" "$d/nat/F.rs"; s=$?
judge "rule 1, native-check --trees: two empty trees and lines (helper's and native) are $([ $s = 0 ] && echo equal || echo refused)" "$([ $s != 0 ]; echo $?)"
printf 'Crate\n' > "$d/ref/G.rs.tree"; printf '0 1\n' > "$d/ref/G.rs.lines"; cp "$d/ref/G.rs.tree" "$d/ref/G.rs.lines" "$d/nat/"
same_trees "$d/ref/G.rs" "$d/nat/G.rs"; s=$?
judge "control: native-check --trees, two equal trees with text are $([ $s = 0 ] && echo equal || echo refused)" "$s"
judges_end
