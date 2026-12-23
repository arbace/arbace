# Chibi-Scheme 0.12.0 at its pin (the user's ruling of 2026-12-10: every oracle toolchain pinned; parallel to Chez's,
# bin/lib/repr-scheme/chez-pin.bash): Alpine's chibi-scheme-0.12-r0, the version the Scheme records, the Chibi corpora's runs and
# :chibi's identity (fa919cb9...) name (test/scheme/corpora.edn's :reference :chibi), kept as its apk extracted into the main
# checkout's .tmp/chibi-0.12/root and never installed, as the pinned rustc is (bin/lib/repr-rust/rustc-pin.bash): the host's follows
# `apk upgrade`. The apk: tools/schemedump/chibi-apks.sha256 (bin/lib/crops/apk-pin.bash's format and store). Sourced by
# bin/repr-scheme, bin/si and bin/gate, after $root and TMPDIR are set.
#
# chibi-scheme finds its libchibi-scheme.so.0 by an absolute RUNPATH (/usr/lib) and its modules (init-7.scm, the .so modules) by the
# compiled-in path /usr/share/chibi:/usr/lib/chibi: not relocatable by itself. take writes HOME/bin/chibi-scheme, a bash wrapper: the
# tree's libraries by LD_LIBRARY_PATH, the tree's module directories by CHIBI_MODULE_PATH with CHIBI_IGNORE_SYSTEM_PATH=1 (the
# system's are never searched), argv[0] the wrapper's path. The host's libc (musl) stays the system's.
#
#   chibi_pin_home        the tree's home: ARBACE_CHIBI_HOME, else the main checkout's .tmp/chibi-0.12
#   chibi_pin_version     the pinned version, from the apk's name (0.12; chibi-scheme -V prints 0.12.0)
#   chibi_pin_at EXE      status 0 when the apk that installed EXE is at the pinned version (apk_pin_host_at: EXE never run, queue 764)
#   chibi_pin_env [--oracle]  CHIBI, when the caller named none (a CHIBI set is kept), is the tree's wrapper when it is taken, else the
#                         host's chibi-scheme when at the pin (with --oracle alone), else the missing name chibi-not-at-the-pin (the host :chibi absent:
#                         no key, no run); ARBACE_CHIBI_BIN, the real executable whose bytes are :chibi's identity (the tree's
#                         usr/bin/chibi-scheme, else the host's, through its links), ARBACE_CHIBI_ROOT the tree or empty
#   chibi_pin_path [--oracle]  no chibi run: chibi_pin_env, for the crop's scripts
#   chibi_pin_have, chibi_pin_why, chibi_pin_id
#                         a chibi at the pin, the refusal's reason, :chibi's identity (the recorded recipe)
#   chibi_pin_take        the tree from the store's apk (bin/repr-scheme chibi take); chibi_pin_fetch downloads it first

. "${BASH_SOURCE[0]%/*}/../root-guard.bash" && arbace_root_guard || return 1 # queue 638: refuses a $root that is not the checkout
. "${BASH_SOURCE[0]%/*}/../tmpdir.bash" || return 1 # its errors go to $TMPDIR: unset, the checkout's .tmp/tmp, never / (as root-guard for $root)
. "$root/bin/lib/crops/apk-pin.bash"
chibi_pin_file=${ARBACE_CHIBI_PIN:-$root/tools/schemedump/chibi-apks.sha256}
chibi_pin_absent=chibi-not-at-the-pin
chibi_pin_how="bin/repr-scheme chibi fetch"

chibi_pin_home() { echo "${ARBACE_CHIBI_HOME:-$(crop_main)/.tmp/chibi-0.12}"; }
chibi_pin_version() { awk '$1 !~ /^#/ && NF == 2 { n = $2; sub(/.*\/chibi-scheme-/, "", n); sub(/-r[0-9]+\.apk$/, "", n); print n; exit }' "$chibi_pin_file"; }
# chibi_pin_at CMD: "chibi-scheme 0.12.0 ..." names 0.12 or 0.12.N
chibi_pin_at() { apk_pin_host_at "$1" "$(chibi_pin_version)"; } # by the apk that installed it (0.12 or 0.12.N), never run (queue 764)
chibi_pin_wkey() { echo "$(apk_pin_key "$chibi_pin_file") $(chibi_pin_home)"; }
chibi_pin_taken() {
  local h; h=$(chibi_pin_home)
  apk_pin_fresh "$chibi_pin_file" "$h" && [ -x "$h/bin/chibi-scheme" ] && [ "$(cat "$h/bin.key" 2>"$TMPDIR/chibi-pin.err")" = "$(chibi_pin_wkey)" ]
}

chibi_pin_env() {
  local h p
  if [ -z "${CHIBI:-}" ]; then
    if chibi_pin_taken; then
      h=$(chibi_pin_home); export CHIBI=$h/bin/chibi-scheme ARBACE_CHIBI_ROOT=$h/root ARBACE_CHIBI_BIN=$h/root/usr/bin/chibi-scheme; return 0
    fi
    p= # the host's chibi-scheme: the oracle tier's alone (queue 764)
    [ "${1:-}" = --oracle ] && { p=$(type -P chibi-scheme 2>"$TMPDIR/chibi-pin.err") || p=; }
    if [ -n "$p" ] && chibi_pin_at "$p"; then CHIBI=$p; else CHIBI=$chibi_pin_absent; fi
    export CHIBI
  fi
  # a caller's CHIBI (or the host's): the tree's when it is the tree's wrapper, else no tree
  h=$(chibi_pin_home)
  case $CHIBI in "$h"/bin/*) export ARBACE_CHIBI_ROOT=$h/root ARBACE_CHIBI_BIN=$h/root/usr/bin/chibi-scheme ;;
    *) export ARBACE_CHIBI_ROOT=; p=$(type -P "$CHIBI" 2>"$TMPDIR/chibi-pin.err") && export ARBACE_CHIBI_BIN=$(readlink -f "$p") || export ARBACE_CHIBI_BIN=$chibi_pin_absent ;;
  esac
}
chibi_pin_path() { chibi_pin_env "$@"; }

chibi_pin_have() { chibi_pin_env; [ "$CHIBI" != "$chibi_pin_absent" ]; }
chibi_pin_why() {
  local p v=; p=$(type -P chibi-scheme 2>"$TMPDIR/chibi-pin.err") && v=$(apk_pin_host_version "$p")
  echo "Chibi-Scheme $(chibi_pin_version)'s tree is not taken (the host's chibi-scheme, its apk ${v:-none}, is the oracle tier's alone); bin/repr-scheme chibi take, after $chibi_pin_how once in the main checkout"
}
# chibi_pin_id: :chibi's identity (test/gate/steps.edn's :host-ids :chibi; test/oracle-records/oracle.bash's chibi case) of the chibi
# chibi_pin_env names: the version line and the real executable's bytes. The tree's bytes are the pinned apk's, so the identity is the
# records' (fa919cb9... for x86_64's chibi-scheme-0.12-r0)
chibi_pin_id() {
  chibi_pin_have || { echo none; return; }
  { "$CHIBI" -V 2>&1 | head -1; sha256sum < "$ARBACE_CHIBI_BIN" | cut -c1-64; } | sha256sum | cut -c1-64
}

# chibi_pin_wrapper HOME: HOME/bin/chibi-scheme and HOME/bin.key last
chibi_pin_wrapper() {
  local h=$1 r=$1/root
  rm -rf "$h/bin.new.$$"; mkdir -p "$h/bin.new.$$" || return 1
  rm -f "$h/bin.key"
  { echo '#!/bin/bash'
    echo "# Chibi-Scheme $(chibi_pin_version) at its pin, the tree $r (bin/lib/repr-scheme/chibi-pin.bash): its libraries by LD_LIBRARY_PATH, its modules alone, argv[0] the wrapper's path"
    echo "LD_LIBRARY_PATH='$r/usr/lib'\${LD_LIBRARY_PATH:+:\$LD_LIBRARY_PATH} CHIBI_IGNORE_SYSTEM_PATH=1 CHIBI_MODULE_PATH='$r/usr/share/chibi:$r/usr/lib/chibi' exec -a \"\$0\" '$r/usr/bin/chibi-scheme' \"\$@\""
  } > "$h/bin.new.$$/chibi-scheme"
  chmod 755 "$h/bin.new.$$/chibi-scheme"
  rm -rf "$h/bin"; mv "$h/bin.new.$$" "$h/bin"
  chibi_pin_wkey > "$h/bin.key"
}
chibi_pin_take() {
  local h; h=$(chibi_pin_home)
  apk_pin_take "$chibi_pin_file" "$h" "chibi" "$chibi_pin_how" || return 1
  chibi_pin_taken || (flock 8; chibi_pin_taken || chibi_pin_wrapper "$h") 8> "$h/take.lock"
}
chibi_pin_fetch() {
  local h; h=$(chibi_pin_home)
  apk_pin_fetch "$chibi_pin_file" "$h" "chibi" "$chibi_pin_how" || return 1
  chibi_pin_taken || (flock 8; chibi_pin_taken || chibi_pin_wrapper "$h") 8> "$h/take.lock"
}
