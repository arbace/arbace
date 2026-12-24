#!/bin/bash
# bin/repr-c gcc-tarball's places (a300's reader, C11): with the pinned tarball at the pin's :fetched-into (test/c/corpora.edn,
# here or in the main checkout) it is that path, no fetch; with none where REPR_C_GCC_TARBALL points the fetch is tried by the
# pin's URL into that place and its failure reported, nothing left there, a part or a download of the wrong digest (C13;
# gcc-tarball, a fetching verb); a check (gcc-options --check) never
# fetches: it fails by the pin's name. curl is a stub that fails loudly and records its call: no network.
# Needs the tarball at the pin's place (the main checkout's .tmp/c1/gcc/, as bin/cppi's). Run by test/gate/elsewhere-test.bash (the gate-tests step).
set -euo pipefail
root=$(cd "$(dirname "$0")/../.." && pwd)
. "$root/bin/lib/tmpdir.bash"
cmain=${root%%/.tmp/gate-clean/*}; cmain=${cmain%%/.tmp/worktrees/*}
fail() { echo "gcc-tarball-test: FAIL: $*" >&2; exit 1; }
into=$(sed -n 's/^ *:fetched-into "\(.*gcc-15\.2\.0\.tar\.xz\)"$/\1/p' "$root/test/c/corpora.edn")
[ -n "$into" ] || fail "no :fetched-into for gcc-15.2.0 in test/c/corpora.edn"
want=
for p in "$root/$into" "$cmain/$into"; do [ -f "$p" ] && { want=$p; break; }; done
[ -n "$want" ] || fail "the tarball is not at the pin's place ($into, here or in $cmain)"
w=$(mktemp -d "$root/.tmp/tmp/gcc-tarball-test.XXXXXX"); trap 'rm -rf "$w"' EXIT
mkdir -p "$w/bin"
# the stub: records its call; writes a part of a file to -o's place (C13: a transfer failing midway), then fails loudly; with
# GCC_TARBALL_TEST_CURL=ok it writes a whole file of the wrong digest and succeeds
cat > "$w/bin/curl" <<STUB
#!/bin/sh
echo "curl \$*" >> "$w/curl.called"
o=; while [ \$# -gt 0 ]; do [ "\$1" = -o ] && o=\$2; shift; done
[ -z "\$o" ] || echo "not gcc's tarball" > "\$o"
[ "\${GCC_TARBALL_TEST_CURL:-}" = ok ] && exit 0
echo "gcc-tarball-test: the stub curl was called" >&2
exit 97
STUB
chmod +x "$w/bin/curl"

# 1. at the pin's place: that path, no fetch (unless .tmp/repr-c here or there is all there is, which the order puts after)
got=$(env -u REPR_C_GCC_TARBALL PATH="$w/bin:$PATH" "$root/bin/repr-c" gcc-tarball) || fail "gcc-tarball failed with the tarball at $want"
[ "$got" = "$want" ] || fail "gcc-tarball gave $got, the pin's place is $want"
[ ! -f "$w/curl.called" ] || fail "curl was called: $(cat "$w/curl.called")"
echo "gcc-tarball-test: the pin's place, no fetch ($got)"

# 2. none where REPR_C_GCC_TARBALL points: the fetch is tried by the pin's URL, its failure reported, no part left
if REPR_C_GCC_TARBALL=$w/none/gcc-15.2.0.tar.xz PATH="$w/bin:$PATH" "$root/bin/repr-c" gcc-tarball > "$w/out" 2>&1; then
  fail "gcc-tarball succeeded without a tarball"
fi
grep -q 'https://.*gcc-15\.2\.0\.tar\.xz' "$w/curl.called" || fail "the fetch did not try the pin's URL"
grep -q 'its fetch failed' "$w/out" || fail "the fetch's failure was not reported: $(cat "$w/out")"
[ ! -e "$w/none/gcc-15.2.0.tar.xz.part" ] || fail "a part was left"
echo "gcc-tarball-test: no tarball, the pin's URL tried and its failure reported"

# 2b. a download of the wrong digest (C13): refused before it reaches the place, no part left
rm -f "$w/curl.called"
if GCC_TARBALL_TEST_CURL=ok REPR_C_GCC_TARBALL=$w/none/gcc-15.2.0.tar.xz PATH="$w/bin:$PATH" "$root/bin/repr-c" gcc-tarball > "$w/out" 2>&1; then
  fail "gcc-tarball took a download of the wrong digest"
fi
[ -f "$w/curl.called" ] || fail "the fetch was not tried"
[ ! -e "$w/none/gcc-15.2.0.tar.xz" ] || fail "a download of the wrong digest was left at the pin's place"
[ ! -e "$w/none/gcc-15.2.0.tar.xz.part" ] || fail "a part of the wrong digest was left"
echo "gcc-tarball-test: a download of the wrong digest refused, nothing left"

# 3. a check never fetches: gcc-options --check with no tarball fails by the pin's name and the command to run, curl not called
rm -f "$w/curl.called"
if REPR_C_GCC_TARBALL=$w/none/gcc-15.2.0.tar.xz PATH="$w/bin:$PATH" "$root/bin/repr-c" gcc-options --check > "$w/out" 2>&1; then
  fail "gcc-options --check succeeded without a tarball"
fi
[ ! -f "$w/curl.called" ] || fail "gcc-options --check fetched: $(cat "$w/curl.called")"
grep -q ':gcc-15.2.0' "$w/out" && grep -q 'bin/repr-c gcc-tarball' "$w/out" || fail "no pin's name or command: $(cat "$w/out")"
echo "gcc-tarball-test: a check never fetches (gcc-options --check)"
