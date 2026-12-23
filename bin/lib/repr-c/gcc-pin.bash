# GCC 15.2.0 at its pin (the user's ruling of 2026-12-10: every oracle toolchain pinned, as OCaml's and LLVM's that day,
# bin/lib/repr-ocaml/ocaml-pin.bash and bin/lib/repr-llvm/llvm-pin.bash): Alpine's gcc and g++ 15.2.0-r9, the C and C++ crops'
# oracle compilers whose answers test/c/host/ and test/cpp/host/ record (the hosts :gcc and :cxx), with binutils 2.45.1-r1, musl-dev
# 1.2.6-r7, libstdc++-dev and the libraries they load, kept as their apks extracted into the main checkout's .tmp/gcc-15.2.0/root and
# never installed: the host's gcc stays installed (alpine-sdk needs it; jdk26u's build and ocamlopt's link use it) and follows `apk
# upgrade` freely. The apks: tools/gcc/gcc-apks.sha256 (bin/lib/crops/apk-pin.bash's format and store). Sourced by bin/repr-c,
# bin/repr-cpp, bin/ci, bin/cppi, bin/rsi, bin/rust-front and bin/gate (and test/oracle-records/oracle.bash's identities), after
# $root and TMPDIR are set.
#
# The tree is relocatable but for its native directories: the driver finds cc1, cc1plus, collect2, lto-wrapper, as and ld (the
# tree's usr/x86_64-alpine-linux-musl/bin) and gcc's own include and library directories relative to itself (argv[0], so a wrapper
# execs the real driver by its path); the native ones (/usr/include, fortify's, musl's crt files and libc) are --sysroot's, the
# tree, which the wrapper passes, so that the search list is the recorded one under the tree's prefix:
#   TREE/usr/lib/gcc/x86_64-alpine-linux-musl/15.2.0/include, TREE/usr/include/fortify, TREE/usr/include (C); libstdc++'s three
#   directories, fortify's, TREE/usr/include and gcc's include directory last (C++). A relocated driver passes cc1 its own
#   -iprefix, under which cc1 puts every directory of gcc's prefix first (incpath.cc's add_standard_paths: C++'s gcc include
#   directory before /usr/include, which changes which stddef.h a C++ file reads); the wrapper's later -iprefix, a directory that
#   is not there (HOME/no-iprefix/), leaves those first ones nonexistent and the rest in the installed order (cc1's later pass
#   relocates them by GCC_EXEC_PREFIX, as TREE/usr/bin/../lib/gcc/../../lib/gcc/...). cc1, cc1plus, as and ld load gmp, mpfr, mpc, isl, zlib, zstd, jansson, libbfd and libstdc++ from the
#   tree's usr/lib by LD_LIBRARY_PATH (the wrapper's; the programs they build run on the host's libraries, as before).
# The system files a compile and link still open: musl's loader /lib/ld-musl-*.so.1, which runs every dynamic executable (no
# LD_LIBRARY_PATH replaces it), and nothing else of /usr. HOME/bin holds a wrapper a command (gcc, g++, cc, c++, cpp and the
# triplet's names); HOME/path its links gcc, g++, cc, c++, cpp, first on PATH (gcc_pin_path): the crops' scripts' gcc and g++ are
# the pinned ones, every other tool's the system's.
#
#   gcc_pin_home          the tree's home: ARBACE_GCC_HOME, else the main checkout's .tmp/gcc-15.2.0
#   gcc_pin_version       the pinned version, from the apks' names (15.2.0)
#   gcc_pin_env [--oracle]
#                         the oracle named, PATH unchanged (bin/gate: the hosts :gcc's and :cxx's identities alone): ARBACE_GCC and
#                         ARBACE_GXX (what to run: the wrappers), ARBACE_GCC_BIN and ARBACE_GXX_BIN (the drivers whose bytes are the
#                         identities'), ARBACE_GCC_ROOT (the tree; the identities' headers are read under it, by their recorded /usr
#                         paths) when the tree is taken; else, with --oracle alone (the oracle tier: bin/gate --oracle,
#                         bin/oracle-records), the host's gcc and g++ when both are at the pin (ARBACE_GCC_ROOT empty); else the name
#                         gcc-not-at-the-pin in the four, which makes the hosts absent (no key, no run); a variable the caller set is
#                         kept. No GCC runs here (queue 759: CLAUDE.md, host toolchains only in the oracle tier): the tree is known
#                         by its marker and key, the host's gcc by the apk that installed it (gcc_pin_host_at), never by a run
#   gcc_pin_path [--oracle]  gcc_pin_env, and HOME/path first on PATH when the tree is taken; no GCC run
#   gcc_pin_have, gcc_pin_why     status 0 when gcc and g++ are at the pin; the refusal's reason (no GCC run either)
#   gcc_pin_unroot        a filter: the tree's prefix taken off the lines that start with it, TREE/usr/bin/../ as /usr/ (the search
#                         lists, -print-file-name), so that they read as the host's recorded ones
#   gcc_pin_headers FILE  sha256sum -c's lines of FILE (a recorded headers.sha256 of /usr paths) with the paths under the tree
#   gcc_pin_take          the tree from the store's apks (bin/repr-c gcc take); gcc_pin_fetch downloads them first

. "${BASH_SOURCE[0]%/*}/../root-guard.bash" && arbace_root_guard || return 1 # queue 638: refuses a $root that is not the checkout
. "${BASH_SOURCE[0]%/*}/../tmpdir.bash" || return 1 # its errors go to $TMPDIR: unset, the checkout's .tmp/tmp, never / (as root-guard for $root)
. "$root/bin/lib/crops/apk-pin.bash"
gcc_pin_file=${ARBACE_GCC_PIN:-$root/tools/gcc/gcc-apks.sha256}
gcc_pin_absent=gcc-not-at-the-pin
gcc_pin_how="bin/repr-c gcc fetch"

gcc_pin_home() { echo "${ARBACE_GCC_HOME:-$(crop_main)/.tmp/gcc-15.2.0}"; }
gcc_pin_version() { awk '$1 !~ /^#/ && NF == 2 { n = $2; sub(/.*\/gcc-/, "", n); sub(/-r[0-9]+\.apk$/, "", n); print n; exit }' "$gcc_pin_file"; }
gcc_pin_wkey() { echo "$(apk_pin_key "$gcc_pin_file") $(gcc_pin_home)"; }
gcc_pin_taken() {
  local h; h=$(gcc_pin_home)
  apk_pin_fresh "$gcc_pin_file" "$h" && [ -x "$h/bin/gcc" ] && [ "$(cat "$h/bin.key" 2>"$TMPDIR/gcc-pin.err")" = "$(gcc_pin_wkey)" ]
}
# gcc_pin_apk_version FILE: the version (15.2.0-r9) of the apk that installed FILE (an absolute path, its links resolved), from
# apk's database (ARBACE_APK_DB, default /lib/apk/db/installed: its F: directory and R: file lines), nothing when no apk owns it
gcc_pin_apk_version() {
  local f; f=$(readlink -f "$1" 2>"$TMPDIR/gcc-pin.err") || return 0
  awk -v t="${f#/}" '/^V:/ { v = substr($0, 3) } /^F:/ { d = substr($0, 3) } /^R:/ && d "/" substr($0, 3) == t { print v; exit } /^$/ { d = "" }' \
    "${ARBACE_APK_DB:-/lib/apk/db/installed}" 2>"$TMPDIR/gcc-pin.err"
}
# gcc_pin_host_at PATH: status 0 when the apk that installed PATH is at the pinned version (its release aside, as the version the
# records name), read from files: PATH is never run (queue 759; before it, PATH -dumpfullversion ran outside the oracle tier)
gcc_pin_host_at() { local v; v=$(gcc_pin_apk_version "$1"); [ -n "$v" ] && [ "${v%-r[0-9]*}" = "$(gcc_pin_version)" ]; }

gcc_pin_env() {
  local h c x oracle=
  [ "${1:-}" = --oracle ] && oracle=1
  if gcc_pin_taken; then
    h=$(gcc_pin_home)
    export ARBACE_GCC_ROOT=$h/root
    : "${ARBACE_GCC:=$h/bin/gcc}" "${ARBACE_GXX:=$h/bin/g++}" "${ARBACE_GCC_BIN:=$h/root/usr/bin/gcc}" "${ARBACE_GXX_BIN:=$h/root/usr/bin/g++}"
  else
    export ARBACE_GCC_ROOT=
    if [ -z "${ARBACE_GCC:-}" ] && [ -z "$oracle" ]; then # outside the oracle tier an absent tree is "not taken": no host gcc
      ARBACE_GCC=$gcc_pin_absent ARBACE_GXX=$gcc_pin_absent ARBACE_GCC_BIN=$gcc_pin_absent ARBACE_GXX_BIN=$gcc_pin_absent
    elif [ -z "${ARBACE_GCC:-}" ]; then
      h=$(gcc_pin_home)
      c=$(type -P gcc 2>"$TMPDIR/gcc-pin.err") || c=
      x=$(type -P g++ 2>"$TMPDIR/gcc-pin.err") || x=
      case $c$x in *"$h"/*) c= ;; esac # a wrapper left on PATH by a caller, its tree since gone
      if [ -n "$c" ] && [ -n "$x" ] && gcc_pin_host_at "$c" && gcc_pin_host_at "$x"; then
        ARBACE_GCC=$c ARBACE_GXX=$x ARBACE_GCC_BIN=$c ARBACE_GXX_BIN=$x
      else ARBACE_GCC=$gcc_pin_absent ARBACE_GXX=$gcc_pin_absent ARBACE_GCC_BIN=$gcc_pin_absent ARBACE_GXX_BIN=$gcc_pin_absent; fi
    fi
  fi
  : "${ARBACE_GXX:=$gcc_pin_absent}" "${ARBACE_GCC_BIN:=$ARBACE_GCC}" "${ARBACE_GXX_BIN:=$ARBACE_GXX}"
  export ARBACE_GCC ARBACE_GXX ARBACE_GCC_BIN ARBACE_GXX_BIN
}

gcc_pin_path() {
  local h
  gcc_pin_env "$@"
  gcc_pin_taken || return 0
  h=$(gcc_pin_home)
  case ":$PATH:" in ":$h/path:"*) ;; *) PATH=$h/path:$(printf %s ":$PATH:" | sed "s|:$h/path:|:|g; s|^:||; s|:\$||") ;; esac
  export PATH
}

gcc_pin_have() { [ -n "${ARBACE_GCC:-}" ] || gcc_pin_env; [ "$ARBACE_GCC" != "$gcc_pin_absent" ] && [ "$ARBACE_GXX" != "$gcc_pin_absent" ]; }
gcc_pin_why() {
  local c v=; c=$(type -P gcc 2>"$TMPDIR/gcc-pin.err") && v=$(gcc_pin_apk_version "$c")
  echo "GCC $(gcc_pin_version)'s tree is not taken (the host's gcc, its apk ${v:-none}, is the oracle tier's alone); bin/repr-c gcc take, after $gcc_pin_how once in the main checkout"
}
gcc_pin_unroot() { # the driver names its own directories through usr/bin/.. (its path's), the sysroot's without
  if [ -n "${ARBACE_GCC_ROOT:-}" ]; then sed -e "s|^$ARBACE_GCC_ROOT/usr/bin/\.\./lib/gcc/\.\./\.\./|/usr/|" -e "s|^$ARBACE_GCC_ROOT/usr/bin/\.\./|/usr/|" -e "s|^$ARBACE_GCC_ROOT/|/|"; else cat; fi
}
gcc_pin_headers() { sed "s|^\([0-9a-f]\{64\}\)  /|\1  ${ARBACE_GCC_ROOT:-}/|" "$1"; }

# gcc_pin_wrappers HOME: HOME/bin, a wrapper a driver (the real driver by its path, --sysroot the tree, the tree's libraries by
# LD_LIBRARY_PATH), HOME/path's links; HOME/bin.key last
gcc_pin_wrappers() {
  local h=$1 r=$1/root n f t
  rm -rf "$h/bin.new.$$" "$h/path.new.$$"; mkdir -p "$h/bin.new.$$" "$h/path.new.$$" || return 1
  rm -f "$h/bin.key"
  for f in "$r"/usr/bin/gcc "$r"/usr/bin/g++ "$r"/usr/bin/cc "$r"/usr/bin/c++ "$r"/usr/bin/cpp "$r"/usr/bin/*-alpine-linux-musl-gcc \
           "$r"/usr/bin/*-alpine-linux-musl-g++ "$r"/usr/bin/*-alpine-linux-musl-c++ "$r"/usr/bin/*-alpine-linux-musl-cc; do
    n=${f##*/}
    [ -e "$f" ] || continue
    { echo '#!/bin/sh'
      echo "# GCC $(gcc_pin_version) at its pin, the tree $r (bin/lib/repr-c/gcc-pin.bash): the driver by its path (it finds its programs"
      echo "# and libraries relative to it), --sysroot the tree (the native headers, crt files and libc), -iprefix a directory that is not"
      echo "# there (the search list in the host's order), the tree's libraries by LD_LIBRARY_PATH"
      echo "LD_LIBRARY_PATH='$r/usr/lib'\${LD_LIBRARY_PATH:+:\$LD_LIBRARY_PATH} exec '$f' --sysroot='$r' -iprefix '$h/no-iprefix/' \"\$@\""; } > "$h/bin.new.$$/$n"
    chmod 755 "$h/bin.new.$$/$n"
  done
  for t in gcc g++ cc c++ cpp; do
    [ -x "$h/bin.new.$$/$t" ] || { echo "gcc pin: no $t in the tree's apks" >&2; rm -rf "$h/bin.new.$$" "$h/path.new.$$"; return 1; }
    ln -s "../bin/$t" "$h/path.new.$$/$t"
  done
  rm -rf "$h/bin" "$h/path"; mv "$h/bin.new.$$" "$h/bin"; mv "$h/path.new.$$" "$h/path"
  gcc_pin_wkey > "$h/bin.key"
}

gcc_pin_take() {
  local h; h=$(gcc_pin_home)
  apk_pin_take "$gcc_pin_file" "$h" "gcc" "$gcc_pin_how" || return 1
  gcc_pin_taken || (flock 8; gcc_pin_taken || gcc_pin_wrappers "$h") 8> "$h/take.lock"
}
gcc_pin_fetch() {
  local h; h=$(gcc_pin_home)
  apk_pin_fetch "$gcc_pin_file" "$h" "gcc" "$gcc_pin_how" || return 1
  gcc_pin_taken || (flock 8; gcc_pin_taken || gcc_pin_wrappers "$h") 8> "$h/take.lock"
}
