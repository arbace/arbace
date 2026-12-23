# CPython 3.14.10 at its pin (queue 637, the user's ruling (b) on report 635, 2026-12-10): Alpine's python3-3.14.10-r1, the
# version every Python record and pack was made by (tools/pydump/PYTHON_VERSION; :python's identity c94aabf8...), kept as its
# apk extracted into the main checkout's .tmp/python-3.14.10/root and never installed, as the pinned rustc is
# (bin/lib/repr-rust/rustc-pin.bash): Alpine's edge moved to 3.14.11. The apks: tools/pydump/python-apks.sha256
# (bin/lib/crops/apk-pin.bash's format and store). Sourced by bin/repr-python, bin/pyi and bin/gate (and by
# tools/pydump/records.bash when its caller did not), after $root and TMPDIR are set.
#
# The tree's python3.14 has no RUNPATH: it needs its libpython3.14.so.1.0 by LD_LIBRARY_PATH (else the host's libpython, of
# another version, is loaded); HOME/bin/python3, a wrapper written at take, sets it for the tree's executable alone (the
# host's other libraries stay the system's, as on the host where the records were made). Its prefix is the tree's usr (the
# stdlib is the apk's, found beside the executable; no site-packages, no pip), so a live answer that prints a stdlib path
# names the tree.
#
#   python_pin_home       the tree's home: ARBACE_PYTHON_HOME, else the main checkout's .tmp/python-3.14.10
#   python_pin_at EXE     status 0 when the apk that installed EXE is tools/pydump/PYTHON_VERSION's, from apk's database (EXE never run)
#   python_pin_env [--oracle]  the oracle named, PATH unchanged (bin/gate: the host :python's identity alone, every other tool's
#                         python3 untouched): ARBACE_PYTHON (what to run), ARBACE_PYTHON_BIN (the executable whose bytes are
#                         the identity's) and ARBACE_PYTHON_ROOT (the tree; empty for a host python3 at the pin) when the
#                         tree is taken, else the host's python3 when at the pin, else the missing name python-not-at-the-pin
#                         in ARBACE_PYTHON and ARBACE_PYTHON_BIN, which makes the host :python absent (no key, no run)
#   python_pin_have       status 0 when an oracle is at the pin (python_pin_env first unless a caller decided);
#                         python_pin_why the refusal's reason
#   python_pin_path       the wrapper's directory first on PATH when the tree is taken, and python_pin_env (the crop's
#                         scripts: their python3 is the oracle); no python3 run (records mode runs none, queue 213)
#   python_pin_id         :python's identity, the recorded recipe over the oracle python_pin_env names
#   python_pin_take       the tree from the store's apks (bin/repr-python oracle take); python_pin_fetch downloads them first

. "${BASH_SOURCE[0]%/*}/../root-guard.bash" && arbace_root_guard || return 1 # queue 638: refuses a $root that is not the checkout
. "${BASH_SOURCE[0]%/*}/../tmpdir.bash" || return 1 # its errors go to $TMPDIR: unset, the checkout's .tmp/tmp, never / (as root-guard for $root)
. "$root/bin/lib/crops/apk-pin.bash"
python_pin_file=${ARBACE_PYTHON_PIN:-$root/tools/pydump/python-apks.sha256}
python_pin_absent=python-not-at-the-pin
python_pin_how="bin/repr-python oracle fetch"

python_pin_home() { echo "${ARBACE_PYTHON_HOME:-$(crop_main)/.tmp/python-3.14.10}"; }
python_pin_want() { sed -n 's/^sys\.version //p' "$root/tools/pydump/PYTHON_VERSION"; }
# python_pin_at EXE: status 0 when the apk that installed EXE is tools/pydump/PYTHON_VERSION's (its release too: the build the records
# name), read from apk's database and never run (queue 764; before it EXE printed its sys.version)
python_pin_apk() { sed -n 's/^apk python3-//p' "$root/tools/pydump/PYTHON_VERSION"; }
python_pin_at() { [ "$(apk_pin_host_version "$1")" = "$(python_pin_apk)" ]; }
python_pin_taken() { local h; h=$(python_pin_home); apk_pin_fresh "$python_pin_file" "$h" && [ -x "$h/bin/python3" ]; }

python_pin_env() {
  local h p
  h=$(python_pin_home)
  if python_pin_taken; then
    export ARBACE_PYTHON=$h/bin/python3 ARBACE_PYTHON_BIN=$h/root/usr/bin/python3 ARBACE_PYTHON_ROOT=$h/root
    return 0
  fi
  export ARBACE_PYTHON_ROOT=
  p= # the host's python3: the oracle tier's alone (queue 764)
  [ "${1:-}" = --oracle ] && { p=$(type -P python3 2>"$TMPDIR/python-pin.err") || p=; }
  case $p in "$h"/*) p= ;; esac # a wrapper left on PATH by a caller, its tree since gone
  if [ -n "$p" ] && python_pin_at "$p"; then export ARBACE_PYTHON=$p ARBACE_PYTHON_BIN=$p
  else export ARBACE_PYTHON=$python_pin_absent ARBACE_PYTHON_BIN=$python_pin_absent; fi
}

# python_pin_have: status 0 when an oracle is at the pin (python_pin_env once, when no caller decided: bin/gate exports its
# choice); python_pin_why: why not, for a refusal
python_pin_have() { [ -n "${ARBACE_PYTHON:-}" ] || python_pin_env; [ "$ARBACE_PYTHON" != "$python_pin_absent" ]; }
python_pin_why() {
  local p v
  p=$(type -P python3 2>"$TMPDIR/python-pin.err") && v=$(apk_pin_host_version "$p")
  echo "CPython's tree is not taken (the host's python3, its apk ${v:-none}, is the oracle tier's alone; tools/pydump/PYTHON_VERSION pins $(python_pin_apk)); bin/repr-python oracle take, after $python_pin_how once in the main checkout"
}

python_pin_path() {  # no python3 run: the tree's wrapper first on PATH when it is taken, else nothing (python_pin_have decides)
  local h
  python_pin_taken || return 0
  python_pin_env
  h=$(python_pin_home)
  case ":$PATH:" in ":$h/bin:"*) ;; *) PATH=$h/bin:$(printf %s ":$PATH:" | sed "s|:$h/bin:|:|g; s|^:||; s|:\$||") ;; esac
  export PATH
}

# python_pin_id: :python's identity (test/gate/steps.edn's :host-ids :python; test/oracle-records/oracle.bash's oracle_python_id,
# which tools/pydump/records.bash points here) of the oracle python_pin_env names: the version line, the executable's bytes
# through its links, libpython's beside it (the tree's, else /usr/lib's); none when no python3 is at the pin. The tree's bytes
# are the pinned apk's, so the identity is the records' (c94aabf8... for x86_64's python3-3.14.10-r1)
python_pin_id() {
  local p m=0
  python_pin_have || { echo none; return; }
  { "$ARBACE_PYTHON" --version 2>"$TMPDIR/python-pin.err" | head -1
    sha256sum < "$(readlink -f "$(command -v "$ARBACE_PYTHON_BIN")")" | cut -c1-64
    for p in "${ARBACE_PYTHON_ROOT:-}"/usr/lib/libpython3.*.so.1.0; do [ -f "$p" ] && { sha256sum < "$p" | cut -c1-64; m=1; }; done
    [ $m = 1 ] || echo "missing ${ARBACE_PYTHON_ROOT:-}/usr/lib/libpython3.*.so.1.0"; } | sha256sum | cut -c1-64
}

python_pin_wrapper() {  # HOME: HOME/bin/python3, the tree's python3.14 with its libpython
  local h=$1
  mkdir -p "$h/bin" || return 1
  { echo '#!/bin/sh'
    echo "# CPython 3.14.10 at its pin, the tree $h/root (bin/lib/repr-python/python-pin.bash): its libpython by LD_LIBRARY_PATH"
    echo "LD_LIBRARY_PATH='$h/root/usr/lib'\${LD_LIBRARY_PATH:+:\$LD_LIBRARY_PATH} exec '$h/root/usr/bin/python3.14' \"\$@\""; } > "$h/bin/python3.new.$$"
  chmod 755 "$h/bin/python3.new.$$" && mv "$h/bin/python3.new.$$" "$h/bin/python3"
}

python_pin_take() {
  local h; h=$(python_pin_home)
  apk_pin_take "$python_pin_file" "$h" "python" "$python_pin_how" && python_pin_wrapper "$h"
}
python_pin_fetch() {
  local h; h=$(python_pin_home)
  apk_pin_fetch "$python_pin_file" "$h" "python" "$python_pin_how" && python_pin_wrapper "$h"
}
