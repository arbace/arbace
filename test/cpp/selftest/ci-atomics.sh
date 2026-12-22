# needs-host
# ci-atomics-1222 (the user, 2026-12-22: "The atomics macros of C++'s and Rust's lowered C go: real atomics reach C's builder"):
# until then arbace.cpp.run and arbace.rust.run read the lowered C with -D macros that made gcc's __atomic builtins plain
# operations, so a node program built from it had no atomic node and an executable with threads raced. ci-atomics.c calls each
# builtin those macros stood for, one function each; read with each crop's own options (ci-atomics.ae) and built, each
# function's atomic nodes must be ci-atomics.ops's (with the macros: none), no builtin left a call but __atomic_is_lock_free's at
# a size known at run time (ci's native, libatomic's answer). atomics.ll (every atomic form clang writes) lowered and read with
# C++'s options: its function's atomic nodes as ci-atomics.ops's `ll` line. Then the program run on ci (tools/cirun), one
# thread: every builtin's value as gcc's manual gives it (ci-atomics.out, which the macros printed too). No compiler.
. "$(dirname "$0")/lib.bash"
d=$root/test/cpp/selftest
cd "$root" || exit 1
"$root/bin/ci" musl ensure > "$t/musl.log" 2>&1 || die "musl's forms: $(tail -2 "$t/musl.log")"
arbace_tool "$d/ci-atomics.ae" "$d/ci-atomics.c" "$d/atomics.ll" "$t" > "$t/build.log" 2>&1 \
  || die "the build: $(grep -v 'recur arg\|Reflection warning\|Auto-boxing' "$t/build.log" | tail -3)"
# a function's atomic nodes, counted as test/core/exe's atomlv.ops (bin/lib/core/native-exe's atom_ops), the fences and the calls left too
ops() {
  awk 'FNR == NR { if (/^\(fn /) { n = $3; gsub(/[")]/, "", n); name[$2] = n; if (n ~ /^__atomic_/) blt[$2] = 1 } next }
       /^\(code / { s = name[$2]; if (s !~ /^f_?/) next
         split("acas ald armw ast fence", k, " ")
         for (i = 1; i <= 5; i++) { t = $0; c = gsub("\\(" k[i] " ", "", t); if (c) s = s " " k[i] " " c }
         c = 0; t = $0; while (match(t, /\(fnref [0-9]+\)/)) { id = substr(t, RSTART + 7, RLENGTH - 8); if (id in blt) c++; t = substr(t, RSTART + RLENGTH) }
         if (c) s = s " call " c
         print s }' "$1" "$1" | LC_ALL=C sort
}
for c in cpp rust; do
  ops "$t/$c.nodes" | grep -v '^f ' > "$t/$c.ops"
  if cmp -s "$t/$c.ops" <(grep -v '^ll ' "$d/ci-atomics.ops"); then ok "$c's options: each builtin its atomic nodes ($(wc -l < "$t/$c.ops") functions)"
  else bad "$c's options: the atomic nodes differ from ci-atomics.ops: $(diff "$t/$c.ops" <(grep -v '^ll ' "$d/ci-atomics.ops") | grep '^[<>]' | head -4 | tr '\n' ' ')"; fi
done
ops "$t/ll.nodes" | sed -n 's/^f /ll /p' > "$t/ll.ops"
if cmp -s "$t/ll.ops" <(grep '^ll ' "$d/ci-atomics.ops"); then ok "atomics.ll lowered: $(cat "$t/ll.ops")"
else bad "atomics.ll lowered: $(cat "$t/ll.ops") (want $(grep '^ll ' "$d/ci-atomics.ops"))"; fi
cirun=${CIRUN:-$root/.tmp/ci/cirun}
{ [ -n "${CIRUN:-}" ] && [ -x "$cirun" ]; } || "$root/bin/ci" cirun-build --ensure > "$t/cirun.log" 2>&1 || die "cirun: $(tail -2 "$t/cirun.log")"
for c in cpp rust; do
  "$cirun" "$t/$c-run.nodes" > "$t/$c.out" 2> "$t/$c.err" < /dev/null; st=$?
  if [ "$st" = 0 ] && cmp -s "$t/$c.out" "$d/ci-atomics.out"; then ok "$c's options on ci: status 0, every value as wanted"
  else bad "$c's options on ci: status $st, $(diff "$t/$c.out" "$d/ci-atomics.out" | head -3 | tr '\n' ' ')"; fi
done
finish
