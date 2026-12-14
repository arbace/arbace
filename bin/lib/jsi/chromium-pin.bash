# Chromium's headless shell at its pin (JSS34 (a), the user's ruling of 2026-12-10: each JS oracle fetched by its pin when first
# needed, run only under bin/gate --oracle; doc/js/JS-SURVEY.md §20): the browser host :browser of JS8.4's stream (doc/js/SPEC.md
# §16, JS8.4: test/js/web/record.js in Chromium headless with WebGPU on SwiftShader, the scene's stream on V8 against jsi's), kept
# as Alpine's chromium-headless-shell apks with the closure they need beyond doc/ALPINE.md's world, extracted into the main
# checkout's .tmp/chromium-159.0.8154.58/root and never installed, as the pinned LLVM and CPython are (bin/lib/repr-llvm/llvm-pin.bash,
# bin/lib/repr-python/python-pin.bash). The apks: tools/js/chromium-apks.sha256 (bin/lib/crops/apk-pin.bash's format and store).
# Sourced by bin/jsi after $root and TMPDIR are set.
#
# The tree's usr/lib/chromium holds the shell, its .pak files, ANGLE's libraries and SwiftShader's Vulkan (libvk_swiftshader.so,
# chromium-swiftshader), found beside the executable; its other libraries (GTK, mesa, nss and the rest of the closure) are the
# tree's usr/lib by LD_LIBRARY_PATH, the host's (the world's: musl, vulkan-loader, X11's) after them. HOME/bin/chromium-headless-shell,
# a wrapper written at take, runs the tree's executable so.
#
#   chromium_pin_home       the tree's home: ARBACE_CHROMIUM_HOME, else the main checkout's .tmp/chromium-159.0.8154.58
#   chromium_pin_version    the pinned version, from the apks' names (159.0.8154.58)
#   chromium_pin_env        ARBACE_CHROMIUM (the wrapper when the tree is taken, else the missing name chromium-not-at-the-pin, which
#                           makes the host :browser absent: no key, no run) and ARBACE_CHROMIUM_ROOT (the tree, else empty); a value
#                           the caller set is kept
#   chromium_pin_have       status 0 when the tree is taken; chromium_pin_why the refusal's reason
#   chromium_pin_id         :browser's identity: the pin's lines for this architecture and the executable's bytes; none when absent
#   chromium_pin_take       the tree from the store's apks (bin/jsi chromium take); chromium_pin_fetch downloads them first (the main
#                           checkout only)

. "${BASH_SOURCE[0]%/*}/../root-guard.bash" && arbace_root_guard || return 1 # queue 638: refuses a $root that is not the checkout

. "$root/bin/lib/crops/apk-pin.bash"
chromium_pin_file=${ARBACE_CHROMIUM_PIN:-$root/tools/js/chromium-apks.sha256}
chromium_pin_absent=chromium-not-at-the-pin
chromium_pin_how="bin/jsi chromium fetch"

chromium_pin_version() { awk '$1 !~ /^#/ && NF == 2 && $2 ~ /\/chromium-headless-shell-/ { n = $2; sub(/.*\/chromium-headless-shell-/, "", n); sub(/-r[0-9]+\.apk$/, "", n); print n; exit }' "$chromium_pin_file"; }
chromium_pin_home() { echo "${ARBACE_CHROMIUM_HOME:-$(crop_main)/.tmp/chromium-159.0.8154.58}"; }
chromium_pin_exe() { local t=$1/root; echo "$t/usr/lib/chromium/chromium-headless-shell"; }
chromium_pin_taken() { local h; h=$(chromium_pin_home); apk_pin_fresh "$chromium_pin_file" "$h" && [ -x "$h/bin/chromium-headless-shell" ] && [ -x "$(chromium_pin_exe "$h")" ]; }

chromium_pin_env() {
  local h
  if [ -z "${ARBACE_CHROMIUM:-}" ]; then
    if chromium_pin_taken; then h=$(chromium_pin_home); ARBACE_CHROMIUM=$h/bin/chromium-headless-shell; ARBACE_CHROMIUM_ROOT=$h/root
    else ARBACE_CHROMIUM=$chromium_pin_absent; ARBACE_CHROMIUM_ROOT=; fi
  fi
  export ARBACE_CHROMIUM ARBACE_CHROMIUM_ROOT
}
chromium_pin_have() { [ -n "${ARBACE_CHROMIUM:-}" ] || chromium_pin_env; [ "$ARBACE_CHROMIUM" != "$chromium_pin_absent" ]; }
chromium_pin_why() { echo "no tree at tools/js/chromium-apks.sha256's pin for $(apk_pin_arch) in $(chromium_pin_home); bin/jsi chromium take, after $chromium_pin_how once in the main checkout"; }
chromium_pin_id() {
  chromium_pin_have || { echo none; return; }
  { apk_pin_lines "$chromium_pin_file"; sha256sum < "$(chromium_pin_exe "$(chromium_pin_home)")" | cut -c1-64; } | sha256sum | cut -c1-64
}

chromium_pin_wrapper() {  # HOME: HOME/bin/chromium-headless-shell, the tree's shell with the tree's libraries first
  local h=$1 r=$1/root
  [ -x "$(chromium_pin_exe "$h")" ] || { echo "chromium pin: no usr/lib/chromium/chromium-headless-shell in the tree's apks" >&2; return 1; }
  [ -f "$r/usr/lib/chromium/libvk_swiftshader.so" ] || { echo "chromium pin: no SwiftShader Vulkan (usr/lib/chromium/libvk_swiftshader.so) in the tree's apks" >&2; return 1; }
  rm -rf "$h/bin.new.$$"; mkdir -p "$h/bin.new.$$" || return 1
  { echo '#!/bin/sh'
    echo "# Chromium $(chromium_pin_version)'s headless shell at its pin, the tree $r (bin/lib/jsi/chromium-pin.bash): its libraries by LD_LIBRARY_PATH"
    echo "LD_LIBRARY_PATH='$r/usr/lib/chromium:$r/usr/lib'\${LD_LIBRARY_PATH:+:\$LD_LIBRARY_PATH} exec '$(chromium_pin_exe "$h")' \"\$@\""
  } > "$h/bin.new.$$/chromium-headless-shell"
  chmod 755 "$h/bin.new.$$/chromium-headless-shell"
  rm -rf "$h/bin"; mv "$h/bin.new.$$" "$h/bin"
}

chromium_pin_take() {
  local h; h=$(chromium_pin_home)
  apk_pin_take "$chromium_pin_file" "$h" "chromium" "$chromium_pin_how" || return 1
  chromium_pin_taken || (flock 8; chromium_pin_taken || chromium_pin_wrapper "$h") 8> "$h/take.lock"
}
chromium_pin_fetch() {
  local h; h=$(chromium_pin_home)
  apk_pin_fetch "$chromium_pin_file" "$h" "chromium" "$chromium_pin_how" || return 1
  chromium_pin_taken || (flock 8; chromium_pin_taken || chromium_pin_wrapper "$h") 8> "$h/take.lock"
}
