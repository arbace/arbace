# needs-host
# ci-atomics-1222 (the user, 2026-12-22: "The atomics macros of C++'s and Rust's lowered C go: real atomics reach C's builder"):
# until then arbace.cpp.run and arbace.rust.run read the lowered C with -D macros that made gcc's __atomic builtins plain
# operations, so a node program built from it had no atomic node and an executable with threads raced. ci-atomics.c calls each
# builtin those macros stood for, one function each, and each memory order and the weak flag (the review's MEDIUM 1); read with
# each crop's own options and with C's own (ci-atomics.ae) and built, each function's atomic nodes with their orders must be
# ci-atomics.ops's (with the macros: none; with an order dropped, the line differs), no builtin left a call but
# __atomic_is_lock_free's at a size known at run time (ci's native, libatomic's answer). atomics.ll (every atomic form clang writes)
# lowered and read with C++'s options: its function's nodes as ci-atomics.ops's `ll` line. Then the program run on ci
# (tools/cirun), one thread: every builtin's value as gcc's manual gives it (ci-atomics.out). No compiler.
. "$(dirname "$0")/lib.bash"
d=$root/test/cpp/selftest
cd "$root" || exit 1
"$root/bin/ci" musl ensure > "$t/musl.log" 2>&1 || die "musl's forms: $(tail -2 "$t/musl.log")"
. "$root/bin/lib/repr-c/sysroot.bash"; c_sysroot > "$t/sysroot.log" 2>&1 || die "C's headers: $(tail -2 "$t/sysroot.log")" # (else <stdio.h> is the host's)
arbace_tool "$d/ci-atomics.ae" "$d/ci-atomics.c" "$d/atomics.ll" "$t" > "$t/build.log" 2>&1 \
  || die "the build: $(grep -v 'recur arg\|Reflection warning\|Auto-boxing' "$t/build.log" | tail -3)"
# each function's atomic nodes with their orders (ci-atomics.ae's ops), against ci-atomics.ops: the crops' options and C's own
for c in cpp rust c; do
  if cmp -s "$t/$c.ops" <(grep -v '^ll ' "$d/ci-atomics.ops"); then ok "$c's options: each builtin its atomic nodes and orders ($(wc -l < "$t/$c.ops") functions)"
  else bad "$c's options: the atomic nodes differ from ci-atomics.ops: $(diff "$t/$c.ops" <(grep -v '^ll ' "$d/ci-atomics.ops") | grep '^[<>]' | head -4 | cut -c1-160 | tr '\n' ' ')"; fi
done
if cmp -s "$t/ll.ops" <(grep '^ll ' "$d/ci-atomics.ops"); then ok "atomics.ll lowered: its atomic nodes and orders as recorded"
else bad "atomics.ll lowered: $(diff "$t/ll.ops" <(grep '^ll ' "$d/ci-atomics.ops") | grep '^[<>]' | cut -c1-240 | tr '\n' ' ')"; fi
cirun=${CIRUN:-$root/.tmp/ci/cirun}
{ [ -n "${CIRUN:-}" ] && [ -x "$cirun" ]; } || "$root/bin/ci" cirun-build --ensure > "$t/cirun.log" 2>&1 || die "cirun: $(tail -2 "$t/cirun.log")"
for c in cpp rust c; do
  "$cirun" "$t/$c-run.nodes" > "$t/$c.out" 2> "$t/$c.err" < /dev/null; st=$?
  if [ "$st" = 0 ] && cmp -s "$t/$c.out" "$d/ci-atomics.out"; then ok "$c's options on ci: status 0, every value as wanted"
  else bad "$c's options on ci: status $st, $(diff "$t/$c.out" "$d/ci-atomics.out" | head -3 | tr '\n' ' ')"; fi
done
finish
