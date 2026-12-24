# std's clang at its pin (GG5, 2026-12-16): test/rust/runtime/std.edn's :clang, the clang that made std's IR pin
# (test/rust/runtime/ir.sha256) from the build's bitcode, as Alpine apks pinned by tools/rsdump/clang-apks.sha256 and extracted into
# a tree under the main checkout's .tmp (bin/lib/crops/apk-pin.bash), never installed: the host's clang moved on (23.1.7, then
# none). Only bin/rsi std-build puts it on PATH (its wrapper, the tree's libraries by LD_LIBRARY_PATH for clang alone). Sourced
# after $root is set.
#
#   rs_clang_home    the tree's home: ARBACE_RS_CLANG_HOME, else the main checkout's .tmp/clang-23.1.6 (HOME/root the tree)
#   rs_clang_take    the pinned apks of the store checked by their SHA-256 and extracted into HOME/root (apk_pin_take)
#   rs_clang_fetch   the missing apks downloaded into the store (the main checkout only), then taken
#   rs_clang_path    HOME/path (a wrapper clang) first on PATH when the tree is extracted from exactly the pinned apks (taken
#                    first when the apks are in the store); else PATH unchanged (std-build's version check then refuses)

. "${BASH_SOURCE[0]%/*}/../root-guard.bash" && arbace_root_guard || return 1 # queue 638: refuses a $root that is not the checkout
. "${BASH_SOURCE[0]%/*}/../tmpdir.bash" || return 1 # its errors go to $TMPDIR: unset, the checkout's .tmp/tmp, never / (as root-guard for $root)
. "$root/bin/lib/crops/apk-pin.bash"
rs_clang_pin_file=$root/tools/rsdump/clang-apks.sha256

rs_clang_home() { echo "${ARBACE_RS_CLANG_HOME:-$(crop_main)/.tmp/clang-23.1.6}"; }
rs_clang_take() { apk_pin_take "$rs_clang_pin_file" "$(rs_clang_home)" "std's clang" "bin/rsi std-clang fetch"; }
rs_clang_fetch() { apk_pin_fetch "$rs_clang_pin_file" "$(rs_clang_home)" "std's clang" "bin/rsi std-clang fetch"; }

rs_clang_path() {
  local h r w
  h=$(rs_clang_home); r=$h/root
  apk_pin_fresh "$rs_clang_pin_file" "$h" || rs_clang_take || return 0
  w="#!/bin/bash
# std's clang at its pin (bin/lib/repr-rust/clang-pin.bash): the tree $r, its libraries by LD_LIBRARY_PATH
LD_LIBRARY_PATH='$r/usr/lib/llvm23/lib:$r/usr/lib'\${LD_LIBRARY_PATH:+:\$LD_LIBRARY_PATH} exec '$r/usr/lib/llvm23/bin/clang' \"\$@\""
  if [ "$(cat "$h/path/clang" 2>"$TMPDIR/rs-clang.err")" != "$w" ]; then
    mkdir -p "$h/path" && printf '%s\n' "$w" > "$h/path/clang.$$" && chmod +x "$h/path/clang.$$" && mv "$h/path/clang.$$" "$h/path/clang" || return 1
  fi
  case ":$PATH:" in ":$h/path:"*) ;; *) PATH=$h/path:$PATH ;; esac
  export PATH
}
