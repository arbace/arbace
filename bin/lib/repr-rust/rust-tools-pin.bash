# rustfmt and clippy at the pinned rustc's build (K2-Q10 (a), the user 2026-12-22; doc/core/SPEC.md §15.6.6), as Alpine apks pinned
# by tools/rsdump/rust-tools-apks.sha256 and extracted into a tree under the main checkout's .tmp (bin/lib/crops/apk-pin.bash), never
# installed. The oracle tier's alone: no check of any other tier runs them. Each links librustc_driver and LLVM, which the pinned
# rustc's tree holds (rustc-pin.bash): they run with its usr/lib as their library path and are at their pin only beside a rustc tree
# at its own. Sourced after $root is set.
#
#   rust_tools_home      the tree's home: ARBACE_RUST_TOOLS_HOME, else the main checkout's .tmp/rust-tools-VERSION (HOME/root the tree)
#   rust_tools_take      the pinned apks of the store checked by their SHA-256 and extracted into HOME/root (apk_pin_take)
#   rust_tools_fetch     the missing apks downloaded into the store (the main checkout only) from ARBACE_APK_MIRRORS, else rustc's
#                        mirrors, then taken
#   rust_tools_path      ARBACE_RUSTFMT and ARBACE_CLIPPY (exported) name the two when their tree is extracted from exactly the pinned
#                        apks and the pinned rustc's tree is at its pin; else rust_tools_absent, a name no command has (arm64, for
#                        which nothing is pinned, or a host that has not taken them): no failure, the judge says absent;
#                        ARBACE_RUST_TOOLS_LIB (exported) the rustc tree's libraries
#   rust_tools_run EXE ARGS...  one of the two run with the pinned rustc's libraries (for it alone, not exported)

. "${BASH_SOURCE[0]%/*}/../root-guard.bash" && arbace_root_guard || return 1 # queue 638: refuses a $root that is not the checkout
. "$root/bin/lib/crops/apk-pin.bash"
. "$root/bin/lib/repr-rust/rustc-pin.bash"
rust_tools_absent=rust-tools-not-at-the-pin
rust_tools_pin_file=$root/tools/rsdump/rust-tools-apks.sha256
rust_tools_mirrors_default="$apk_pin_mirrors_default http://mirror.mobinhost.com/alpine/edge"

rust_tools_home() { echo "${ARBACE_RUST_TOOLS_HOME:-$(crop_main)/.tmp/rust-tools-$(rustc_pin_of version)}"; }
rust_tools_take() { apk_pin_take "$rust_tools_pin_file" "$(rust_tools_home)" "rustfmt and clippy" "bin/repr-rust rust-tools fetch"; }
rust_tools_fetch() {
  ARBACE_APK_MIRRORS=${ARBACE_APK_MIRRORS:-$rust_tools_mirrors_default} \
    apk_pin_fetch "$rust_tools_pin_file" "$(rust_tools_home)" "rustfmt and clippy" "bin/repr-rust rust-tools fetch"
}
rust_tools_path() {
  local h; h=$(rust_tools_home)
  export ARBACE_RUSTFMT=$rust_tools_absent ARBACE_CLIPPY=$rust_tools_absent
  export ARBACE_RUST_TOOLS_LIB; ARBACE_RUST_TOOLS_LIB=$(rustc_pin_home)/usr/lib
  if apk_pin_fresh "$rust_tools_pin_file" "$h" && [ -x "$h/root/usr/bin/rustfmt" ] && [ -x "$h/root/usr/bin/clippy-driver" ] &&
     rustc_pin_tree_at "$(rustc_pin_home)"; then
    ARBACE_RUSTFMT=$h/root/usr/bin/rustfmt ARBACE_CLIPPY=$h/root/usr/bin/clippy-driver
  fi
}
rust_tools_run() {
  LD_LIBRARY_PATH="$ARBACE_RUST_TOOLS_LIB${LD_LIBRARY_PATH:+:$LD_LIBRARY_PATH}" "$@"
}
