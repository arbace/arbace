# LLVM, Clang and lld 23.1.5 at their pin (the user's ruling of 2026-12-10; parallel to queue 637's CPython and Chez,
# bin/lib/repr-python/python-pin.bash and bin/lib/repr-scheme/chez-pin.bash): Alpine's llvm23, clang23 and lld23 23.1.5-r0, the
# version the crops' llvm-project-23.1.5 tarballs and records name (test/cpp/corpora.edn's :alpine-clang23), kept as their apks
# extracted into the main checkout's .tmp/llvm-23.1.5/root and never installed, as the pinned rustc is
# (bin/lib/repr-rust/rustc-pin.bash): the host's llvm23, clang23 and lld23 moved to 23.1.6 and 23.1.7 and follow `apk upgrade`
# freely. The apks: tools/llvm/llvm-apks.sha256 (bin/lib/crops/apk-pin.bash's format and store). Sourced by bin/repr-llvm,
# bin/repr-cpp, bin/cppi, bin/llvmi, bin/repr-asm, bin/llvm-corpus and bin/gate (and the libraries that need a tool), after $root and
# TMPDIR are set.
#
# The tree's binaries have an absolute RUNPATH (/usr/lib/llvm23/lib, the system's 23.1.7 libLLVM) and clang reads its default
# configuration from /etc/clang23: not relocatable by themselves. take writes HOME/bin, one bash wrapper a command (every ELF of the
# tree's usr/lib/llvm23/bin and usr/bin): its libraries by LD_LIBRARY_PATH (the tree's usr/lib/llvm23/lib and usr/lib), and for
# clang's drivers --config-system-dir the tree's etc/clang23. The host's other libraries, its gcc toolchain
# (/usr/lib/gcc/x86_64-alpine-linux-musl) and musl's and libstdc++'s headers stay the system's, as on the host where the records were
# made; clang's resource directory (its builtin headers) is the tree's (`clang -print-resource-dir`), found beside the real binary.
# Since the GCC pin (the user's ruling of 2026-12-10, bin/lib/repr-c/gcc-pin.bash): when GCC 15.2.0's tree is taken at the pin
# tools/gcc/gcc-apks.sha256 names, clang's drivers take it as their --sysroot (prepended: a caller's own --sysroot wins), so that
# their GCC installation, libstdc++'s headers, musl's and fortify's headers and crt files are the pinned tree's, not the host's
# (the search list is the recorded one under the tree's prefix: bin/repr-cpp host check); each run checks the tree's marker, so
# a GCC tree taken or removed after the wrappers were written is followed; the tree's usr/lib then follows LLVM's on
# LD_LIBRARY_PATH (the tree's as and ld, which clang runs from its GCC installation, load the tree's libbfd). The wrappers' key names that pin's lines too, and
# llvm_pin_env rewrites wrappers of an older key over a fresh tree (no extraction, no download).
# HOME/path holds clang, clang++, clang-23, clang-cpp and ld.lld alone, the directory put first on PATH (llvm_pin_path), so that no other
# LLVM command of the tree shadows a host's.
#
#   llvm_pin_home         the tree's home: ARBACE_LLVM_HOME, else the main checkout's .tmp/llvm-23.1.5
#   llvm_pin_version      the pinned version, from the apks' names (23.1.5)
#   llvm_pin_env [--oracle]  the tools named, PATH unchanged (bin/gate: the hosts' identities alone): ARBACE_LLVM_ROOT (the tree; empty
#                         for the host's at the pin), REPR_LLVM_BIN (llvm-as, opt, lli, FileCheck, llvm-mc, llvm-tblgen, split-file:
#                         the wrappers' directory, else /usr/lib/llvm23/bin when llvm-as is at the pin), REPR_LLVM_AS, REPR_LLVM_OPT,
#                         LLVM_BIN, LLI, LLVM_TBLGEN, LLVM_SPLIT_FILE, REPR_ASM_MC, REPR_ASM_TBLGEN, and ARBACE_CLANG, ARBACE_CLANGXX,
#                         ARBACE_LLD (the commands, a name no command has when the host's is not at the pin: the hosts :llvm, :cxx
#                         and :llvm-mc absent, no key, no run); the host's with --oracle alone, by their apks (queue 764: no LLVM
#                         runs here); a variable the caller set is kept
#   llvm_pin_path [--oracle]  llvm_pin_env, and HOME/path first on PATH when the tree is taken (the crops' scripts: their clang,
#                         clang++ and ld.lld are the pinned ones); no LLVM run
#   llvm_pin_have, llvm_pin_why    status 0 when every tool is at the pin; the refusal's reason
#   llvm_pin_take         the tree from the store's apks (bin/repr-llvm llvm take); llvm_pin_fetch downloads them first

. "${BASH_SOURCE[0]%/*}/../root-guard.bash" && arbace_root_guard || return 1 # queue 638: refuses a $root that is not the checkout
. "${BASH_SOURCE[0]%/*}/../tmpdir.bash" || return 1 # its errors go to $TMPDIR: unset, the checkout's .tmp/tmp, never / (as root-guard for $root)
. "$root/bin/lib/crops/apk-pin.bash"
llvm_pin_file=${ARBACE_LLVM_PIN:-$root/tools/llvm/llvm-apks.sha256}
llvm_pin_absent=llvm-not-at-the-pin
llvm_pin_how="bin/repr-llvm llvm fetch"

llvm_pin_home() { echo "${ARBACE_LLVM_HOME:-$(crop_main)/.tmp/llvm-23.1.5}"; }
llvm_pin_version() { awk '$1 !~ /^#/ && NF == 2 { n = $2; sub(/.*\/llvm23-/, "", n); sub(/-r[0-9]+\.apk$/, "", n); print n; exit }' "$llvm_pin_file"; }
llvm_pin_gcc_pin=${ARBACE_GCC_PIN:-$root/tools/gcc/gcc-apks.sha256}
llvm_pin_gcc_home() { echo "${ARBACE_GCC_HOME:-$(crop_main)/.tmp/gcc-15.2.0}"; }
llvm_pin_wkey() { echo "$(apk_pin_key "$llvm_pin_file") $(llvm_pin_home) gcc $(apk_pin_key "$llvm_pin_gcc_pin") $(llvm_pin_gcc_home) w3"; }
llvm_pin_taken() {
  local h; h=$(llvm_pin_home)
  apk_pin_fresh "$llvm_pin_file" "$h" && [ -x "$h/bin/clang" ] && [ "$(cat "$h/bin.key" 2>"$TMPDIR/llvm-pin.err")" = "$(llvm_pin_wkey)" ]
}
# llvm_pin_at CMD: status 0 when the apk that installed CMD is at the pinned version (apk_pin_host_at: read, CMD never run; queue 764,
# before it CMD --version ran wherever the tree is not taken)
llvm_pin_at() { apk_pin_host_at "$1" "$(llvm_pin_version)"; }

llvm_pin_env() {
  local h b p v o=
  [ "${1:-}" = --oracle ] && o=1 # the host's tools at the pin: the oracle tier's alone (queue 764)
  v=$(llvm_pin_version)
  h=$(llvm_pin_home)
  if [ -w "$h" ] && apk_pin_fresh "$llvm_pin_file" "$h" && [ "$(cat "$h/bin.key" 2>"$TMPDIR/llvm-pin.err")" != "$(llvm_pin_wkey)" ]; then
    (flock 8; llvm_pin_taken || llvm_pin_wrappers "$h") 8> "$h/take.lock" # wrappers of an older key (before the GCC pin) rewritten
  fi
  if llvm_pin_taken; then
    h=$(llvm_pin_home)
    export ARBACE_LLVM_ROOT=$h/root
    : "${REPR_LLVM_BIN:=$h/bin}"
    : "${ARBACE_CLANG:=$h/bin/clang}" "${ARBACE_CLANGXX:=$h/bin/clang++}" "${ARBACE_LLD:=$h/bin/ld.lld}"
  else
    export ARBACE_LLVM_ROOT=
    b=/usr/lib/llvm23/bin
    if [ -z "${REPR_LLVM_BIN:-}" ]; then
      if [ -n "$o" ] && [ -x "$b/llvm-as" ] && [ -x "$b/FileCheck" ] && llvm_pin_at "$b/llvm-as"; then REPR_LLVM_BIN=$b; else REPR_LLVM_BIN=$llvm_pin_absent; fi
    fi
    if [ -z "${ARBACE_CLANGXX:-}" ]; then
      p=$(type -P clang++ 2>"$TMPDIR/llvm-pin.err") || p=
      if [ -n "$o" ] && [ -n "$p" ] && llvm_pin_at "$p"; then ARBACE_CLANGXX=$p; else ARBACE_CLANGXX=$llvm_pin_absent; fi
    fi
    if [ -z "${ARBACE_CLANG:-}" ]; then
      p=$(type -P clang 2>"$TMPDIR/llvm-pin.err") || p=
      if [ -n "$o" ] && [ -n "$p" ] && llvm_pin_at "$p"; then ARBACE_CLANG=$p; else ARBACE_CLANG=$llvm_pin_absent; fi
    fi
    if [ -z "${ARBACE_LLD:-}" ]; then
      p=$(type -P ld.lld 2>"$TMPDIR/llvm-pin.err") || p=
      if [ -n "$o" ] && [ -n "$p" ] && llvm_pin_at "$p"; then ARBACE_LLD=$p; else ARBACE_LLD=$llvm_pin_absent; fi
    fi
  fi
  : "${REPR_LLVM_AS:=$REPR_LLVM_BIN/llvm-as}" "${REPR_LLVM_OPT:=$REPR_LLVM_BIN/opt}" "${LLVM_BIN:=$REPR_LLVM_BIN}" "${LLI:=$REPR_LLVM_BIN/lli}"
  : "${LLVM_TBLGEN:=$REPR_LLVM_BIN/llvm-tblgen}" "${LLVM_SPLIT_FILE:=$REPR_LLVM_BIN/split-file}"
  : "${REPR_ASM_MC:=$REPR_LLVM_BIN/llvm-mc}" "${REPR_ASM_TBLGEN:=$REPR_LLVM_BIN/llvm-tblgen}"
  export REPR_LLVM_BIN REPR_LLVM_AS REPR_LLVM_OPT LLVM_BIN LLI LLVM_TBLGEN LLVM_SPLIT_FILE REPR_ASM_MC REPR_ASM_TBLGEN ARBACE_CLANG ARBACE_CLANGXX ARBACE_LLD
}

llvm_pin_path() {
  local h
  llvm_pin_env "$@"
  llvm_pin_taken || return 0
  h=$(llvm_pin_home)
  case ":$PATH:" in ":$h/path:"*) ;; *) PATH=$h/path:$(printf %s ":$PATH:" | sed "s|:$h/path:|:|g; s|^:||; s|:\$||") ;; esac
  export PATH
}

llvm_pin_have() { [ -n "${ARBACE_LLD+set}" ] || llvm_pin_env; [ "$REPR_LLVM_BIN" != "$llvm_pin_absent" ] && [ "$ARBACE_CLANGXX" != "$llvm_pin_absent" ] && [ "$ARBACE_LLD" != "$llvm_pin_absent" ]; }
llvm_pin_why() {
  local a c=
  a=$(apk_pin_host_version /usr/lib/llvm23/bin/llvm-as); c=$(type -P clang++ 2>"$TMPDIR/llvm-pin.err") && c=$(apk_pin_host_version "$c")
  echo "LLVM $(llvm_pin_version)'s tree is not taken (the host's llvm-as ${a:-none}, clang++ ${c:-none}, by their apks: the oracle tier's alone); bin/repr-llvm llvm take, after $llvm_pin_how once in the main checkout"
}

# llvm_pin_wrappers HOME: HOME/bin, a wrapper a command (LD_LIBRARY_PATH the tree's libraries; clang's drivers also the tree's
# configuration directory), and HOME/path's four links; HOME/bin.key last
llvm_pin_wrappers() {
  local h=$1 r=$1/root n f t real g gk
  g=$(llvm_pin_gcc_home); gk=$(apk_pin_key "$llvm_pin_gcc_pin")
  rm -rf "$h/bin.new.$$" "$h/path.new.$$"; mkdir -p "$h/bin.new.$$" "$h/path.new.$$" || return 1
  rm -f "$h/bin.key"
  for f in "$r"/usr/lib/llvm23/bin/* "$r"/usr/bin/*; do
    n=${f##*/}
    [ -e "$f" ] || continue
    case $f in "$r"/usr/bin/*) # a usr/bin name that links into the llvm directory is that directory's command
      [ -L "$f" ] && case $(readlink "$f") in ../lib/llvm23/bin/*) continue ;; esac ;; esac
    [ -e "$h/bin.new.$$/$n" ] && continue
    [ "$(head -c4 "$f" 2>/dev/null | od -An -c | tr -d ' ')" = '177ELF' ] || continue
    real=$f
    { echo '#!/bin/bash'
      echo "# LLVM $(llvm_pin_version) at its pin, the tree $r (bin/lib/repr-llvm/llvm-pin.bash): its libraries by LD_LIBRARY_PATH, argv[0] the wrapper's path (the tools print it)"
      case $n in
        clang|clang++|clang-23|clang-cl|clang-cpp)
          echo "# GCC's pinned tree as the sysroot when it is taken at tools/gcc/gcc-apks.sha256's pin, else the host's (/)"
          echo "# (its as and ld, which clang runs, load the tree's libbfd: its usr/lib after LLVM's on LD_LIBRARY_PATH)"
          echo "if [ -f '$g/root.extracted' ] && [ \"\$(< '$g/root.extracted')\" = '$gk' ]; then set -- --sysroot='$g/root' \"\$@\"; LD_LIBRARY_PATH='$g/root/usr/lib'\${LD_LIBRARY_PATH:+:\$LD_LIBRARY_PATH}; fi"
          echo "LD_LIBRARY_PATH='$r/usr/lib/llvm23/lib:$r/usr/lib'\${LD_LIBRARY_PATH:+:\$LD_LIBRARY_PATH} exec -a \"\$0\" '$real' --config-system-dir='$r/etc/clang23' \"\$@\"" ;;
        *) echo "LD_LIBRARY_PATH='$r/usr/lib/llvm23/lib:$r/usr/lib'\${LD_LIBRARY_PATH:+:\$LD_LIBRARY_PATH} exec -a \"\$0\" '$real' \"\$@\"" ;;
      esac; } > "$h/bin.new.$$/$n"
    chmod 755 "$h/bin.new.$$/$n"
  done
  for t in clang clang++ clang-23 clang-cpp ld.lld; do
    [ -x "$h/bin.new.$$/$t" ] || { echo "llvm pin: no $t in the tree's apks" >&2; rm -rf "$h/bin.new.$$" "$h/path.new.$$"; return 1; }
    ln -s "../bin/$t" "$h/path.new.$$/$t"
  done
  rm -rf "$h/bin" "$h/path"; mv "$h/bin.new.$$" "$h/bin"; mv "$h/path.new.$$" "$h/path"
  llvm_pin_wkey > "$h/bin.key"
}

llvm_pin_take() {
  local h; h=$(llvm_pin_home)
  apk_pin_take "$llvm_pin_file" "$h" "llvm" "$llvm_pin_how" || return 1
  llvm_pin_taken || (flock 8; llvm_pin_taken || llvm_pin_wrappers "$h") 8> "$h/take.lock"
}
llvm_pin_fetch() {
  local h; h=$(llvm_pin_home)
  apk_pin_fetch "$llvm_pin_file" "$h" "llvm" "$llvm_pin_how" || return 1
  llvm_pin_taken || (flock 8; llvm_pin_taken || llvm_pin_wrappers "$h") 8> "$h/take.lock"
}
