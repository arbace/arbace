# Sourced by test/cpp/selftest/NAME.sh: root, the tools (arbace_tool), the scratch directory $t (emptied), and
#   ok MSG / bad MSG   a line of the test's log; bad makes the test fail at its end (or at once: die MSG)
#   finish            the test's exit status
set -uo pipefail
# a test runs Arbace's tools on a copy of the tree too, where no stage 0 can be built: the host is named
root=$(cd "$(dirname "${BASH_SOURCE[0]}")/../../.." && pwd)
# the gate unsets ARBACE_HOST_EXE (the checkout's own stage 0 hosts): bin/lib/host.bash's arbace_host_exe names it
if [ -z "${ARBACE_HOST_EXE:-}" ]; then
  . "$root/bin/lib/host.bash"
  ARBACE_HOST_EXE=$(arbace_host_exe) || { echo "selftest: no host for the tools (ARBACE_HOST_EXE)"; exit 1; }
  export ARBACE_HOST_EXE
fi
. "$root/bin/lib/tmpdir.bash"
. "$root/bin/lib/tools.bash"
export GOMAXPROCS=${GOMAXPROCS:-4} GOMEMLIMIT=${GOMEMLIMIT:-1500MiB}
t=$root/.tmp/cpp-selftest/$(basename "$0" .sh)
rm -rf "$t"; mkdir -p "$t"
nbad=0
ok() { echo "ok:  $*"; }
bad() { echo "BAD: $*"; nbad=$((nbad+1)); }
die() { echo "BAD: $*"; exit 1; }
finish() { [ "$nbad" = 0 ] && echo "selftest $(basename "$0" .sh): ok" || echo "selftest $(basename "$0" .sh): $nbad bad"; [ "$nbad" = 0 ]; }

# cpp_tree, once, then cpp_gen ARG...: arbace.cpp.codegen on C++'s own headers (bin/lib/repr-cpp/sysroot.bash's tree), as bin/cppi runs it.
# Without the tree the preprocessor reads the host's /usr/include, right only where g++'s package is installed (ORS12: a check reads no
# header of the host). The tree is named to that command alone: bin/ci, run after it, takes C's own
cpp_tree() {
  cpp_gen_tree=$(unset ARBACE_C_SYSROOT ARBACE_C_HOST ARBACE_C_TARGET; . "$root/bin/lib/repr-cpp/sysroot.bash"; cpp_full_sysroot 2> "$t/sysroot.log") \
    && [ -f "$cpp_gen_tree/roots.txt" ] || die "C++'s headers: $(tail -2 "$t/sysroot.log")"
}
# With Arbace's checker, which a build does not ask unless CPP_GEN_CHECK=1 says so (cpp-checker-off-1225): a wrong program's refusal, and that a
# right one is refused by neither, are judged of both
cpp_gen() { CPP_GEN_CHECK=1 ARBACE_C_SYSROOT=${cpp_gen_tree:?cpp_tree first} arbace_tool -m arbace.cpp.codegen "$@"; }

# tree_copy DIR PATH...: a stand-in checkout in DIR, for a test that changes the checkout's files: each PATH (of the checkout, what the
# test changes or a tool may write) copied, every other entry of the checkout a link to it, so that no list here goes stale when a
# script reads one directory more (a copy of bin, arbace and cpp alone lacked VERSION, the mark of a checkout to the libraries' guard,
# queue 638, and then tools/llvm: runtime-key and pp-shrink failed unseen, selftests-copy-1223). .git, .tmp and target/ are left out
tree_copy() {
  local d=$1 p q e; shift
  mkdir -p "$d" || return 1
  for p in "$@"; do mkdir -p "$d/$(dirname "$p")" && cp -r "$root/$p" "$d/$p" || return 1; done
  for q in . $(for p in "$@"; do while p=$(dirname "$p"); [ "$p" != . ]; do echo "$p"; done; done | sort -u); do
    for e in "$root/$q"/*; do
      e=${e##*/}
      [ "$q/$e" = ./target ] || [ -e "$d/$q/$e" ] || ln -s "$root/$q/$e" "$d/$q/$e" || return 1
    done
  done
}

# fake_runtime DIR [TREE]: a runtime at TREE's key (default the checkout) that holds only the pending flag (rt.o) and empty
# archives: enough for a program that uses no library (min.cpp), without runtime-build's minutes
fake_runtime() {
  local d=$1 tree=${2:-$root}
  mkdir -p "$d"
  printf '_Thread_local int cx$pending;\nvoid cx$uncaught(void) { __builtin_abort(); }\n' > "$d/rt.c"
  gcc -c "$d/rt.c" -o "$d/rt.o"
  ar rcs "$d/liblstdc++.a"; ar rcs "$d/liblstdc++exp.a"
  # (the key of this OUT, its closure's line in it, cpp-key; and the records' mode's, ORS27, as runtime_build writes both)
  "$tree/bin/cppi" runtime-key --print "$d" > "$d/key.txt" || return 1
  ( unset CPPI_LIVE CPPI_GCC; "$tree/bin/cppi" runtime-key --print "$d" ) > "$d/key.records.txt" || return 1
  sha256sum < "$d/key.txt" | cut -d' ' -f1 > "$d/key"; sha256sum < "$d/key.records.txt" | cut -d' ' -f1 > "$d/key.records"
}

# min_list FILE [NAME]: a lower-check list of test/cpp/selftest/min.cpp
min_list() { printf '%s\tc++23\t\t%s\n' "${2:-min.cpp}" "$root/test/cpp/selftest/min.cpp" > "$1"; }
