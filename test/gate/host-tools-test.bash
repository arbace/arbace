#!/bin/bash
# Queue 762 (the fourth clean run's audit; CLAUDE.md: no host toolchain at check time, host toolchains only in the oracle tier,
# at their pins): no python3, ghc or rustc runs in the check-time steps' commands. Stand-ins python3, rlwrap, ghc and rustc first
# on PATH, and ghc and rustc in pinned trees of the test's own (the trees' markers and keys as their takes write them), record each
# run; no leg may run one:
#   rustc  1-3  bin/lib/repr-rust/rustc-pin.bash as bin/gate, bin/llvmi, bin/rsi, bin/rust-front and bin/repr-rust load it: the
#               taken tree named and first on PATH, an absent tree absent, the oracle tier's host by its apk (ARBACE_APK_DB, a
#               database of the test's own)
#   ghc    4-6  bin/lib/repr-haskell/ghc-pin.bash as bin/gate loads it (an absent tree: absent; the oracle tier's host by its apk) and
#               as bin/hsi and bin/repr-haskell do (ghc_pin_path, ghc_pin_ns: the namespace where the tree is /usr/lib/ghc-V, its
#               mount checked by the tree's files; skipped without unshare and the right to mount)
#   python3 7   bin/goi's aot_dir_root on a directory test of the test's own (two packages, a local import, a *_test.go file,
#               assembly beside, a second main package): the module, program.edn and the edits (with ROOT's own, on the tools'
#               host: ARBACE_HOST_EXE or stage 0)
#           8-9 test/gate/limit-test.bash and test/gate/heavy-lock-test.bash themselves (heavy-lock's memory case where cgroup v2's
#               memory controller is delegated)
#           10  bin/arbace-go --gate's smoke (go-smoke): gate and smoke from ROOT's bin/arbace-go, their helpers stubbed, on amd64:
#               the REPL under rlwrap is --smoke's alone
# Usage: test/gate/host-tools-test.bash [ROOT]: ROOT the tree whose files are tested (default the checkout; an older tree, e.g.
# `git archive 039f5cc05 bin test/gate test/goi test/arbace-go-rlwrap.py tools/rsdump tools/hsdump | tar -x -C DIR` with
# DIR/VERSION written, for the control's failing side). Builds nothing; by hand, wired to no gate step. Exit 0 when every leg holds.
set -uo pipefail
root=$(cd "$(dirname "$0")/../.." && pwd)
. "$root/bin/lib/tmpdir.bash"
R=$(cd "${1:-$root}" && pwd)
# (a directory a run: gate-reads-test's and gate-tests-test's nested runs hold this test at the same time, and in the one fixed
# directory of before, the first to end removed the other's)
w=$(mktemp -d "$TMPDIR/host-tools-test.XXXXXX") && mkdir -p "$w/standin" || exit 2
log=$w/ran.log; : > "$log"
for t in python3 rlwrap ghc rustc; do
  printf '#!/bin/sh\necho "$0 $*" >> %s\nexit 97\n' "'$log'" > "$w/standin/$t"; chmod +x "$w/standin/$t"
done
standin() { mkdir -p "$(dirname "$1")"; cp "$w/standin/rustc" "$1"; }
bad=0
fail() { echo "FAIL: $*"; bad=1; }
# leg NAME EXPECT CMD...: CMD under the stand-ins' PATH, the pins' variables unset; its last stdout line must be EXPECT (- any),
# and no stand-in may have run
leg() {
  local name=$1 want=$2 got n0 n1; shift 2
  n0=$(wc -l < "$log")
  got=$(env -u ARBACE_GHC -u ARBACE_RUSTC -u ARBACE_GHC_NS PATH="$w/standin:$PATH" root="$R" "$@" 2>"$w/$name.err" | tail -1)
  n1=$(wc -l < "$log")
  if [ "$n1" != "$n0" ]; then fail "$name: ran $(sed -n "$((n0+1)),\$p" "$log" | tr '\n' ';')"; else echo "ok: $name: no stand-in ran"; fi
  [ "$want" = - ] || [ "$got" = "$want" ] || fail "$name: got '$got', not '$want'"
}

# ---- rustc: a tree as rustc_pin_take leaves it (HOME.extracted the pin file's digest, the driver library in usr/lib)
rh=$w/rust/root; drv=$(sed -n 's/^driver //p' "$R/tools/rsdump/RUSTC_VERSION"); ver=$(sed -n 's/^version //p' "$R/tools/rsdump/RUSTC_VERSION")
standin "$rh/usr/bin/rustc"; mkdir -p "$rh/usr/lib"; : > "$rh/usr/lib/librustc_driver-$drv.so"; sha256sum < "$R/tools/rsdump/rustc-apks.sha256" | cut -c1-64 > "$rh.extracted"
rlib='. "$root/bin/lib/tmpdir.bash"; . "$root/bin/lib/repr-rust/rustc-pin.bash"'
leg 1-rustc-tree "$rh/usr/bin/rustc $rh/usr/bin" env ARBACE_RUSTC_HOME="$rh" bash -c "$rlib"' && rustc_pin_path && echo "$ARBACE_RUSTC ${PATH%%:*}"'
leg 2-rustc-absent "rustc-not-at-the-pin" env ARBACE_RUSTC_HOME="$w/no-rust" bash -c "$rlib"' && rustc_pin_path && echo "$ARBACE_RUSTC"'
# the oracle tier's host: the stand-in rustc held by the apk rust at the pin, the driver library in its sysroot
mkdir -p "$w/host/bin" "$w/host/lib"; cp "$w/standin/rustc" "$w/host/bin/rustc"; : > "$w/host/lib/librustc_driver-$drv.so"
printf 'P:rust\nV:%s-r0\nF:%s\nR:rustc\n\n' "$ver" "${w#/}/host/bin" > "$w/installed"
leg 3-rustc-oracle "$w/host/bin/rustc" env ARBACE_RUSTC_HOME="$w/no-rust" ARBACE_APK_DB="$w/installed" PATH="$w/host/bin:$PATH" \
  bash -c "$rlib"' && rustc_pin_path --oracle && echo "$ARBACE_RUSTC"'

# ---- ghc: a tree as ghc_pin_take leaves it (root.extracted, bin/ghc, bin.key), the stand-in as its usr/lib/ghc-V/bin/ghc-V
gh=$w/ghc; gv=$(cat "$R/tools/hsdump/GHC_VERSION")
glib='. "$root/bin/lib/tmpdir.bash"; . "$root/bin/lib/repr-haskell/ghc-pin.bash"'
mkdir -p "$gh/bin" "$gh/root/usr/lib/ghc-$gv/lib" "$gh/root/usr/bin"; cp "$w/standin/ghc" "$gh/bin/ghc"; cp "$w/standin/ghc" "$gh/root/usr/bin/ghc"
cp "$w/standin/ghc" "$gh/root/usr/lib/ghc-$gv/bin-ghc"; mkdir -p "$gh/root/usr/lib/ghc-$gv/bin"; mv "$gh/root/usr/lib/ghc-$gv/bin-ghc" "$gh/root/usr/lib/ghc-$gv/bin/ghc-$gv"
echo "settings of the test's tree" > "$gh/root/usr/lib/ghc-$gv/lib/settings"
env ARBACE_GHC_HOME="$gh" root="$R" bash -c "$glib"' && apk_pin_key "$ghc_pin_file" > "$ARBACE_GHC_HOME/root.extracted" && ghc_pin_wkey > "$ARBACE_GHC_HOME/bin.key"'
leg 4-ghc-absent "ghc-not-at-the-pin" env ARBACE_GHC_HOME="$w/no-ghc" bash -c "$glib"' && ghc_pin_env && echo "$ARBACE_GHC"'
mkdir -p "$w/hostghc"; cp "$w/standin/ghc" "$w/hostghc/ghc"; printf 'P:ghc\nV:%s-r2\nF:%s\nR:ghc\n\n' "$gv" "${w#/}/hostghc" > "$w/installed-ghc"
leg 5-ghc-oracle "$w/hostghc/ghc" env ARBACE_GHC_HOME="$w/no-ghc" ARBACE_APK_DB="$w/installed-ghc" PATH="$w/hostghc:$PATH" \
  bash -c "$glib"' && ghc_pin_env --oracle && echo "$ARBACE_GHC"'
# as bin/hsi and bin/repr-haskell start: ghc_pin_path, then ghc_pin_ns "$0" "$@" (the script again in the namespace)
cat > "$w/hs-start" <<'EOF'
#!/bin/bash
. "$root/bin/lib/tmpdir.bash"; . "$root/bin/lib/repr-haskell/ghc-pin.bash"; ghc_pin_path; ghc_pin_ns "$0" "$@"
echo "$ARBACE_GHC ${ARBACE_GHC_NS:-none}"
EOF
chmod +x "$w/hs-start"
if command -v unshare > /dev/null && unshare -m true 2>/dev/null; then
  leg 6-ghc-ns "$gh/root/usr/bin/ghc 1" env ARBACE_GHC_HOME="$gh" "$w/hs-start"
else echo "not judged: host-tools-6-ghc-ns: no unshare -m here"; fi

# ---- python3: goi's aot_dir_root on a directory test of the test's own (ROOT's bin/goi and its test/goi/dir_root.ae)
d=$w/dir/src/go/test/t_dir; o=$w/dir/orig; mkdir -p "$d/a" "$d/c" "$o/a"; echo 'TEXT ·f(SB),0,$0' > "$o/a/a_amd64.s"; : > "$o/a/a.go"; : > "$o/a/a_test.go"
printf '%s\n' '(ns go.test.t_dir.c)' '(go/package main' '  :path "main"' '  :lang "go1.22"' '  :files ["c.go"]' \
  '  :local-imports {"./a" "test/a"}' '  :init-order [])' > "$d/c.ae"
printf '%s\n' "(in-ns 'go.test.t_dir.c) (go/file \"c.go\" :imports [" '     [a "./a"]])' > "$d/c/c.ae"
printf '%s\n' '(ns go.test.t_dir.a)' '(go/package a' '  :path "test/a"' '  :files ["a.go" "a_test.go"]' '  :other-files ["a_amd64.s"]' \
  '  :init-order [])' > "$d/a.ae"
printf '%s\n' "(in-ns 'go.test.t_dir.a) (go/file \"a_test.go\" :imports [])" > "$d/a/a_test.ae"
printf '%s\n' '(ns go.test.t_dir.m)' '(go/package main' '  :path "m")' > "$d/m.ae"
cat > "$w/dir-root" <<'EOF2'
#!/bin/bash
. "$root/bin/lib/tmpdir.bash"; . "$root/bin/lib/host.bash"; hexe=$(arbace_host_exe) || exit 1
eval "$(sed -n '/^aot_dir_root() {/,/^}/p' "$root/bin/goi")"
s=$1/src; t=$s/go/test/t_dir; m=$(aot_dir_root "$s" go/test/t_dir/c.ae "$2") || exit 1
echo "$m|$(tr '\n' ' ' < "$s/program.edn")|$(grep -c '\[a "test/a"\]' "$t/c/c.ae")|$(grep -c ':path "test"' "$t/c.ae")|$(grep -c 'a_test_.go' "$t/a.ae")|$(grep -c 'a_test_.go' "$t/a/a_test.ae")|$(cmp -s "$t/a/a_amd64.s" "$2/a/a_amd64.s" && echo s)|$([ -f "$t/m.ae" ] && echo m)"
EOF2
chmod +x "$w/dir-root"
leg 7-goi-dir-root 'test|{:module "test" :go "1.22"} |1|1|1|1|s|' bash -c 'ulimit -v 4194304; "$0" "$1" "$2"' "$w/dir-root" "$w/dir" "$o"

# ---- python3: the gate tests' memory fixtures, ROOT's tests themselves
leg 8-limit-test - bash -c 'env -u GOMEMLIMIT -u ARBACE_MEM_GIB "$root/test/gate/limit-test.bash" > "$0" 2>&1; echo "status $?"' "$w/limit.log"
grep -q '^ok   mem-cap: a program over ARBACE_MEM_GIB fails alone' "$w/limit.log" || fail "8-limit-test: the mem-cap case ($w/limit.log)"
leg 9-heavy-lock-test - bash -c '"$root/test/gate/heavy-lock-test.bash" > "$0" 2>&1; echo "status $?"' "$w/heavy-lock.log" > "$w/leg9.out"
# review 768c, M4: where the host delegates no cgroup memory controller heavy-lock-test skips case 8, the one that ran python3:
# the leg then tested nothing, and says so (skip), not ok
if grep -q '^not judged: heavy-lock-8:' "$w/heavy-lock.log"; then grep -v '^ok: 9-heavy-lock-test' "$w/leg9.out"; echo "not judged: host-tools-9-heavy-lock: its case 8 skipped here ($(grep -m1 '^not judged: heavy-lock-8:' "$w/heavy-lock.log" | cut -c1-120)): no run to watch"; skipped="${skipped:-} 9"
else cat "$w/leg9.out"; grep -q '^ok   8: a job past its cap' "$w/heavy-lock.log" || fail "9-heavy-lock-test: case 8 ($w/heavy-lock.log)"; fi

# ---- python3 and rlwrap: bin/arbace-go --gate's smoke on amd64, its helpers stubbed (the executable is never run)
cat > "$w/go-smoke" <<'EOF'
#!/bin/bash
run() { return 0; }; run_for() { return 0; }; check() { :; }; store_checks() { :; }; tls_checks() { :; }; tls_server() { :; }; tls_server_stop() { :; }
gate_build() { :; }; arbace_gate_cache() { echo "${0%/*}/nocache"; }
eval "$(sed -n '/^smoke() {/,/^}/p; /^gate() {/,/^}/p' "$root/bin/arbace-go")"
gate > "$0.out" 2>&1; grep -c 'rlwrap' "$0.out"
EOF
chmod +x "$w/go-smoke"
leg 10-go-smoke - "$w/go-smoke"

if [ "$bad" = 0 ]; then echo "host-tools-test: ok ($R${skipped:+; skipped:$skipped})"; rm -rf "$w"; else echo "host-tools-test: FAIL ($R; $w kept)"; fi
exit "$bad"
