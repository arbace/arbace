#!/bin/bash
# The lowering's key (queue 795c; doc/core/SPEC.md §31.7): python-run's units store (py_units, py_units_key) keyed by the
# lowering's loaded closure and the host's bytes. On a scratch root holding a copy of the closure's files (.tmp/, never a tracked
# file): an edit to arbace/kernel.ae alone, and one to arbace/kernel/control.ae (loaded by the lowering, outside the hand list
# the key had before), each move the key and make py_units remove the store (its units made again); an edit to a namespace the
# lowering does not load (arbace/kernel/haskell.ae) moves nothing; another host's bytes move it. Run by python-run-sample.
# PY_KEY_LIB names another directory to source python-run from (the demonstration on the files before 795c, where the
# control.ae case must fail). Usage: test/core/kernel/python-units-key-test.bash
set -uo pipefail
here=$(cd "$(dirname "$0")/../../.." && pwd)
[ -n "$here" ] && [ -f "$here/VERSION" ] || { echo "python-units-key-test: no checkout found from $0" >&2; exit 2; }
T=$here/.tmp/python-units-key-test
case $T in "$here"/.tmp/?*) ;; *) echo "python-units-key-test: the scratch tree $T is not under $here/.tmp" >&2; exit 2 ;; esac
rm -rf "$T"; mkdir -p "$T"
fail=0
ok() { echo "ok   $*"; }
bad() { echo "FAIL $*"; fail=1; }
root=$here
. "$root/bin/lib/tools.bash"; . "$root/bin/lib/host.bash"; . "$root/bin/lib/core/ns-closure"
ARBACE_HOST_EXE=$(arbace_host_exe) || exit 2; export ARBACE_HOST_EXE
files=$(ns_closure_files "$ARBACE_HOST_EXE" "$here" arbace.kernel.python) || exit 2
r=$T/root
printf '%s\n' "$files" | while read -r f; do mkdir -p "$r/$(dirname "$f")"; cp "$here/$f" "$r/$f"; done
mkdir -p "$r/arbace/kernel" "$r/bin" "$r/test/core/kernel"; cp "$here/arbace/kernel/haskell.ae" "$r/arbace/kernel/"
touch "$r/VERSION"; mkdir -p "$r/.git"
# (bin/lib linked, never written here: the four files copied by name lacked named.bash once python-run sourced it, 665606d539,
# and every key was empty; a link reads no file the step does not declare)
ln -s "$here/bin/lib" "$r/bin/lib"
lib=${PY_KEY_LIB:-$here/bin/lib/core}
# key S: the store S's key after py_units over an empty list (the store removed and made again when the key moved)
key() {
  local s=$T/store
  ( root=$r; work=$T; main=$here; py_store=$T/py; . "$lib/python-run" 2>/dev/null; py_store=$T/py
    mkdir -p "$s"; [ -f "$s/key" ] || touch "$s/marker"
    py_units "$s" "$T/idx" < /dev/null > /dev/null 2>&1; cat "$s/key" 2>/dev/null )
}
k0=$(key); touch "$T/store/marker"
[ -n "$k0" ] && ok "the key on the copy: ${k0:0:16}" || bad "no key on the copy"
check() { # WHAT FILE MOVES(yes|no)
  local k
  cp "$r/$2" "$T/saved"; printf '\n;; python-units-key-test: an edit\n' >> "$r/$2"
  touch "$T/store/marker"; k=$(key)
  if [ "$3" = yes ]; then
    [ "$k" != "$k0" ] && [ ! -f "$T/store/marker" ] && ok "$1: the key moved and the store was made again" || bad "$1: the key did not move (${k:0:16}), or the store was kept"
  else
    [ "$k" = "$k0" ] && [ -f "$T/store/marker" ] && ok "$1: the key and the store kept" || bad "$1: the key moved (${k:0:16})"
  fi
  cp "$T/saved" "$r/$2"; key > /dev/null
}
check "an edit to arbace/kernel.ae alone" arbace/kernel.ae yes
check "an edit to arbace/kernel/control.ae (loaded by the lowering)" arbace/kernel/control.ae yes
check "an edit to arbace/kernel/haskell.ae (not loaded)" arbace/kernel/haskell.ae no
printf 'another host\n' > "$T/exe"
[ "$(ns_closure_digest "$T/exe" "$r" <(printf '%s\n' "$files"))" != "$(ns_closure_digest "$ARBACE_HOST_EXE" "$r" <(printf '%s\n' "$files"))" ] \
  && ok "another host's bytes move the closure's digest" || bad "the closure's digest ignores the host"
[ $fail = 0 ] && echo "python-units-key-test: ok" || echo "python-units-key-test: FAILED"
exit $fail
