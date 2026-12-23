# Chez Scheme 10.3.0 at its pin (queue 637, the user's ruling (b) on report 635, 2026-12-10): Alpine's chez-scheme-10.3.0-r2,
# test/scheme/corpora.edn's :reference, whose dumps and runs the Scheme records hold (:chez's identity 1abe097a...), kept as its
# apk extracted into the main checkout's .tmp/chez-10.3.0/root and never installed, as the pinned rustc is
# (bin/lib/repr-rust/rustc-pin.bash): Alpine's edge moved past it. The apk: tools/schemedump/chez-apks.sha256
# (bin/lib/crops/apk-pin.bash's format and store). Sourced by bin/repr-scheme, bin/si and bin/gate, after $root and TMPDIR
# are set.
#
# The tree's usr/bin/chez links to usr/lib/csv10.3.0/ta6le/chez, whose boot files (petite, scheme, chez) are beside it: Chez's
# boot search path starts at the executable's directory (%x), so the tree's executable boots from the tree's files, the host's
# libraries (liblz4, ncursesw, zlib) the system's, as on the host where the records were made.
#
#   chez_pin_home         the tree's home: ARBACE_CHEZ_HOME, else the main checkout's .tmp/chez-10.3.0
#   chez_pin_version      the pinned version, from the apk's name (10.3.0)
#   chez_pin_at EXE       status 0 when the apk that installed EXE is at that version (apk_pin_host_at: EXE never run, queue 764)
#   chez_pin_env [--oracle]  CHEZ, when the caller named none (a CHEZ set is kept: the scripts' own override, and bin/gate's
#                         choice reaching its steps), is the tree's chez when it is taken (ARBACE_CHEZ_ROOT the tree,
#                         the boot files' prefix for the identity and the pins check), else with --oracle alone the host's chez when at the
#                         pin (ARBACE_CHEZ_ROOT empty), else the missing name chez-not-at-the-pin, which makes the host
#                         :chez absent (no key, no run)
#   chez_pin_path         no chez run: CHEZ the tree's when the caller named none and the tree is taken (the crop's scripts)
#   chez_pin_have, chez_pin_why, chez_pin_bootdir, chez_pin_id
#                         a chez at the pin, the refusal's reason, its boot files' directory, :chez's identity (the recorded recipe)
#   chez_pin_take         the tree from the store's apk (bin/repr-scheme chez take); chez_pin_fetch downloads it first

. "${BASH_SOURCE[0]%/*}/../root-guard.bash" && arbace_root_guard || return 1 # queue 638: refuses a $root that is not the checkout
. "${BASH_SOURCE[0]%/*}/../tmpdir.bash" || return 1 # its errors go to $TMPDIR: unset, the checkout's .tmp/tmp, never / (as root-guard for $root)
. "$root/bin/lib/crops/apk-pin.bash"
chez_pin_file=${ARBACE_CHEZ_PIN:-$root/tools/schemedump/chez-apks.sha256}
chez_pin_absent=chez-not-at-the-pin
chez_pin_how="bin/repr-scheme chez fetch"

chez_pin_home() { echo "${ARBACE_CHEZ_HOME:-$(crop_main)/.tmp/chez-10.3.0}"; }
chez_pin_version() { awk '$1 !~ /^#/ && NF == 2 { n = $2; sub(/.*\/chez-scheme-/, "", n); sub(/-r[0-9]+\.apk$/, "", n); print n; exit }' "$chez_pin_file"; }
chez_pin_at() { apk_pin_host_at "$1" "$(chez_pin_version)"; } # by the apk that installed it, never run (queue 764)
chez_pin_taken() { local h; h=$(chez_pin_home); apk_pin_fresh "$chez_pin_file" "$h" && [ -x "$h/root/usr/bin/chez" ]; }

chez_pin_env() {
  local h p
  if [ -n "${CHEZ:-}" ]; then
    # a caller's CHEZ: the tree's when it is the tree's, else no tree (the host's boot directory)
    h=$(chez_pin_home)
    case $CHEZ in "$h"/root/*) export ARBACE_CHEZ_ROOT=$h/root ;; *) export ARBACE_CHEZ_ROOT= ;; esac
    export CHEZ; return 0
  fi
  if chez_pin_taken; then
    h=$(chez_pin_home); export CHEZ=$h/root/usr/bin/chez ARBACE_CHEZ_ROOT=$h/root; return 0
  fi
  export ARBACE_CHEZ_ROOT=
  p= # the host's chez: the oracle tier's alone (queue 764)
  [ "${1:-}" = --oracle ] && { p=$(command -v chez 2>"$TMPDIR/chez-pin.err") || p=; }
  if [ -n "$p" ] && chez_pin_at "$p"; then export CHEZ=chez; else export CHEZ=$chez_pin_absent; fi
}

chez_pin_take() { apk_pin_take "$chez_pin_file" "$(chez_pin_home)" "chez" "$chez_pin_how"; }
chez_pin_fetch() { apk_pin_fetch "$chez_pin_file" "$(chez_pin_home)" "chez" "$chez_pin_how"; }

# chez_pin_path: no chez run (the records' verbs run none): CHEZ the tree's chez, ARBACE_CHEZ_ROOT the tree, when the caller
# named no CHEZ and the tree is taken; else nothing (the scripts' default chez, the host's, and bin/gate's chez_pin_env decides
# the host :chez)
chez_pin_path() {
  local h
  [ -z "${CHEZ:-}" ] && chez_pin_taken || return 0
  h=$(chez_pin_home); export CHEZ=$h/root/usr/bin/chez ARBACE_CHEZ_ROOT=$h/root
}

# chez_pin_bootdir: the boot files' directory of the chez chez_pin_env names (the tree's, else the host's /usr/lib), the
# reference's machine ta6le (test/scheme/corpora.edn's :boot-dir under the tree)
chez_pin_bootdir() { echo "${ARBACE_CHEZ_ROOT:-}/usr/lib/csv$(chez_pin_version)/ta6le"; }
chez_pin_have() { [ -n "${ARBACE_CHEZ_ROOT+set}" ] || chez_pin_env; [ "$CHEZ" != "$chez_pin_absent" ]; }
chez_pin_why() {
  local p v=; p=$(command -v chez 2>"$TMPDIR/chez-pin.err") && v=$(apk_pin_host_version "$p")
  echo "Chez $(chez_pin_version)'s tree is not taken (the host's chez, its apk ${v:-none}, is the oracle tier's alone); bin/repr-scheme chez take, after $chez_pin_how once in the main checkout"
}
# chez_pin_id: :chez's identity (test/gate/steps.edn's :host-ids :chez; test/oracle-records/oracle.bash's chez case, which
# bin/repr-scheme points here) of the chez chez_pin_env names: the version line, the executable's bytes through its links, the
# three boot files' beside it; none when no chez is at the pin. The tree's bytes are the pinned apk's, so the identity is the
# records' (1abe097a... for x86_64's chez-scheme-10.3.0-r2)
chez_pin_id() {
  local x f d
  chez_pin_have || { echo none; return; }
  x=$(command -v "$CHEZ") || { echo none; return; }
  d=$(chez_pin_bootdir)
  { "$CHEZ" --version 2>&1 | head -1
    sha256sum < "$(readlink -f "$x")" | cut -c1-64
    for f in "$d/petite.boot" "$d/scheme.boot" "$d/chez.boot"; do
      if [ -f "$f" ]; then sha256sum < "$f" | cut -c1-64; else echo "missing $f"; fi; done; } | sha256sum | cut -c1-64
}
