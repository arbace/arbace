# The bare-metal RISC-V GCC 16.2.0 with newlib at its pin (the user's ruling of 2026-12-10: every oracle toolchain pinned; parallel to
# bin/lib/repr-scheme/chez-pin.bash and bin/lib/repr-llvm/llvm-pin.bash): Alpine's gcc-riscv-none-elf 16.2.0-r0,
# binutils-riscv-none-elf 2.45.1-r0 and newlib-riscv-none-elf 4.6.0.20260123-r0, the producer gcc16 of bin/rv64i-torture's packs
# (test/asm/rv64i/packs/gcc16-*.manifest.edn: "riscv-none-elf-gcc (Alpine Linux) 16.2.0"), kept as their apks extracted into the main
# checkout's .tmp/riscv-none-elf-gcc-16.2.0/root and never installed, as the pinned rustc is (bin/lib/repr-rust/rustc-pin.bash). The
# apks: tools/riscv/gcc-apks.sha256 (bin/lib/crops/apk-pin.bash's format and store). Sourced by bin/rv64i-torture (and bin/gate for
# the pin's variables), after $root and TMPDIR are set.
#
# The tree needs no wrapper: GCC finds its own parts (cc1, collect2, libgcc.a, crt*.o), binutils' as and ld (usr/riscv-none-elf/bin)
# and newlib's headers and libraries (usr/riscv-none-elf/{include,lib}) by the driver's own location (make_relative_prefix), so the
# tree's usr/bin first on PATH, or the driver named by its path, reads the tree's alone (strace, and a private mount namespace
# without /usr/riscv-none-elf, /usr/lib/gcc/riscv-none-elf and /usr/libexec/gcc/riscv-none-elf, prove it: doc/ALPINE.md). The driver's
# and cc1's shared libraries (libgmp, libisl, libmpc, libmpfr, libz, libstdc++, libgcc_s, libzstd for ld) stay the system's.
#
#   riscv_pin_home        the tree's home: ARBACE_RISCV_GCC_HOME, else the main checkout's .tmp/riscv-none-elf-gcc-16.2.0
#   riscv_pin_version     the pinned GCC version, from the apk's name (16.2.0)
#   riscv_pin_env [--oracle]  ARBACE_RISCV_GCC, when the caller named none, is the tree's riscv-none-elf-gcc when it is taken, else the
#                         host's when at the pin by its apk (with --oracle alone, queue 764), else the missing name riscv-gcc-not-at-the-pin; ARBACE_RISCV_GCC_ROOT the tree or empty
#   riscv_pin_path [--oracle]  riscv_pin_env, and the tree's usr/bin first on PATH when it is taken (no GCC run)
#   riscv_pin_have, riscv_pin_why
#   riscv_pin_take        the tree from the store's apks (bin/rv64i-torture gcc take); riscv_pin_fetch downloads them first

. "${BASH_SOURCE[0]%/*}/../root-guard.bash" && arbace_root_guard || return 1 # queue 638: refuses a $root that is not the checkout
. "${BASH_SOURCE[0]%/*}/../tmpdir.bash" || return 1 # its errors go to $TMPDIR: unset, the checkout's .tmp/tmp, never / (as root-guard for $root)
. "$root/bin/lib/crops/apk-pin.bash"
riscv_pin_file=${ARBACE_RISCV_GCC_PIN:-$root/tools/riscv/gcc-apks.sha256}
riscv_pin_absent=riscv-gcc-not-at-the-pin
riscv_pin_how="bin/rv64i-torture gcc fetch"

riscv_pin_home() { echo "${ARBACE_RISCV_GCC_HOME:-$(crop_main)/.tmp/riscv-none-elf-gcc-16.2.0}"; }
riscv_pin_version() { awk '$1 !~ /^#/ && NF == 2 && $2 ~ /\/gcc-riscv-none-elf-/ { n = $2; sub(/.*\/gcc-riscv-none-elf-/, "", n); sub(/-r[0-9]+\.apk$/, "", n); print n; exit }' "$riscv_pin_file"; }
riscv_pin_taken() { local h; h=$(riscv_pin_home); apk_pin_fresh "$riscv_pin_file" "$h" && [ -x "$h/root/usr/bin/riscv-none-elf-gcc" ]; }
# riscv_pin_at CMD: the apk that installed CMD is at the pinned version (before queue 764, CMD --version's "riscv-none-elf-gcc (Alpine Linux) 16.2.0")
riscv_pin_at() { apk_pin_host_at "$1" "$(riscv_pin_version)"; } # by the apk that installed it, never run (queue 764)

riscv_pin_env() {
  local h p
  if [ -n "${ARBACE_RISCV_GCC:-}" ]; then
    h=$(riscv_pin_home)
    case $ARBACE_RISCV_GCC in "$h"/root/*) export ARBACE_RISCV_GCC_ROOT=$h/root ;; *) export ARBACE_RISCV_GCC_ROOT= ;; esac
    export ARBACE_RISCV_GCC; return 0
  fi
  if riscv_pin_taken; then
    h=$(riscv_pin_home); export ARBACE_RISCV_GCC=$h/root/usr/bin/riscv-none-elf-gcc ARBACE_RISCV_GCC_ROOT=$h/root; return 0
  fi
  export ARBACE_RISCV_GCC_ROOT=
  p= # the host's riscv-none-elf-gcc: the oracle tier's alone (queue 764: bin/rv64i-torture make, the producers' verb)
  [ "${1:-}" = --oracle ] && { p=$(type -P riscv-none-elf-gcc 2>"$TMPDIR/riscv-pin.err") || p=; }
  if [ -n "$p" ] && riscv_pin_at "$p"; then export ARBACE_RISCV_GCC=$p; else export ARBACE_RISCV_GCC=$riscv_pin_absent; fi
}
riscv_pin_path() {
  local h
  riscv_pin_env "$@"
  [ -n "$ARBACE_RISCV_GCC_ROOT" ] || return 0
  h=$ARBACE_RISCV_GCC_ROOT
  case ":$PATH:" in ":$h/usr/bin:"*) ;; *) PATH=$h/usr/bin:$(printf %s ":$PATH:" | sed "s|:$h/usr/bin:|:|g; s|^:||; s|:\$||") ;; esac
  export PATH
}
riscv_pin_have() { [ -n "${ARBACE_RISCV_GCC_ROOT+set}" ] || riscv_pin_env; [ "$ARBACE_RISCV_GCC" != "$riscv_pin_absent" ]; }
riscv_pin_why() {
  local p v=; p=$(type -P riscv-none-elf-gcc 2>"$TMPDIR/riscv-pin.err") && v=$(apk_pin_host_version "$p")
  echo "riscv-none-elf-gcc $(riscv_pin_version)'s tree is not taken (the host's, its apk ${v:-none}, is the oracle tier's alone); bin/rv64i-torture gcc take, after $riscv_pin_how once in the main checkout"
}
riscv_pin_take() { apk_pin_take "$riscv_pin_file" "$(riscv_pin_home)" "riscv-gcc" "$riscv_pin_how"; }
riscv_pin_fetch() { apk_pin_fetch "$riscv_pin_file" "$(riscv_pin_home)" "riscv-gcc" "$riscv_pin_how"; }
