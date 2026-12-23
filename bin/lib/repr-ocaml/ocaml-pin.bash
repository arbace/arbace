# OCaml 5.5.0 at its pin (the user's ruling after queue 637's Python and Chez, 2026-12-10): Alpine's ocaml5, ocaml5-runtime and
# ocaml5-compiler-libs 5.5.0-r0, the build of tools/ocdump/OCAML_VERSION and test/ocaml/corpora.edn's :host entry whose dumps,
# .cmi and runs the OCaml records hold, kept as their apks extracted into the main checkout's .tmp/ocaml-5.5.0/root and never
# installed, as the pinned rustc is (bin/lib/repr-rust/rustc-pin.bash): Alpine's edge moved to 5.5.2. The apks:
# tools/ocdump/ocaml-apks.sha256 (bin/lib/crops/apk-pin.bash's format and store). Sourced by bin/repr-ocaml, bin/oi and bin/gate,
# after $root and TMPDIR are set.
#
# The tree is relocatable by OCAMLLIB alone: ocamlc and ocamlopt are native (ocamlc.opt, ocamlopt.opt) and read their standard
# library from OCAMLLIB (their compiled-in /usr/lib/ocaml only names it without); ocamlrun reads OCAMLLIB's ld.conf and then, if
# there is one, /usr/lib/ocaml's too (a missing one is no error). The `ocaml` toplevel is a bytecode file whose #! line names
# /usr/bin/ocamlrun-a104, so it is run through the tree's ocamlrun. HOME/bin, written at take, holds a wrapper for every command of
# the tree's usr/bin that sets OCAMLLIB to the tree's usr/lib/ocaml (so `ocamlc -where` names the tree, the pinned compiler-libs
# are found, whatever the caller's environment): first on PATH, they are the crop's ocamlc, ocamlopt, ocamllex, ocamlrun, ocaml,
# ocamldep, ocamlobjinfo. ocamlopt calls the host's gcc and as, which stay the system's.
#
#   ocaml_pin_home        the tree's home: ARBACE_OCAML_HOME, else the main checkout's .tmp/ocaml-5.5.0
#   ocaml_pin_version     the pinned version, from tools/ocdump/OCAML_VERSION
#   ocaml_pin_at EXE      status 0 when the apk that installed EXE is at that version (apk_pin_host_at: EXE never run, queue 764)
#   ocaml_pin_env [--oracle]  the oracle named, PATH unchanged (bin/gate: the host :ocaml's identity alone): ARBACE_OCAMLC and
#                         ARBACE_OCAMLOPT (what to run), ARBACE_OCAMLC_BIN and ARBACE_OCAMLOPT_BIN (the executables whose bytes are
#                         the identity's) and ARBACE_OCAML_LIB (what ocamlc -where prints: the tree's usr/lib/ocaml) when the tree
#                         is taken, else with --oracle alone the host's ocamlc and ocamlopt when both are at the pin (ARBACE_OCAML_LIB /usr/lib/ocaml,
#                         the host's own), else the missing name ocaml-not-at-the-pin in ARBACE_OCAMLC and ARBACE_OCAMLOPT, which
#                         makes the host :ocaml absent (no key, no run)
#   ocaml_pin_path        the wrappers' directory first on PATH when the tree is taken, OCAMLLIB the tree's (ocdump, built on the tree's
#                         compiler-libs, finds the standard library by it, else by the /usr/lib/ocaml it was compiled with), and
#                         ocaml_pin_env (the crop's scripts: their ocamlc is the oracle); no OCaml run
#   ocaml_pin_have, ocaml_pin_why   an OCaml at the pin; the refusal's reason
#   ocaml_pin_id          :ocaml's identity, the recorded recipe (gate_ocaml_id's) over the oracle ocaml_pin_env names
#   ocaml_pin_take        the tree from the store's apks (bin/repr-ocaml ocaml take); ocaml_pin_fetch downloads them first

. "${BASH_SOURCE[0]%/*}/../root-guard.bash" && arbace_root_guard || return 1 # queue 638: refuses a $root that is not the checkout
. "${BASH_SOURCE[0]%/*}/../tmpdir.bash" || return 1 # its errors go to $TMPDIR: unset, the checkout's .tmp/tmp, never / (as root-guard for $root)
. "$root/bin/lib/crops/apk-pin.bash"
ocaml_pin_file=${ARBACE_OCAML_PIN:-$root/tools/ocdump/ocaml-apks.sha256}
ocaml_pin_absent=ocaml-not-at-the-pin
ocaml_pin_how="bin/repr-ocaml ocaml fetch"

ocaml_pin_home() { echo "${ARBACE_OCAML_HOME:-$(crop_main)/.tmp/ocaml-5.5.0}"; }
ocaml_pin_version() { cat "$root/tools/ocdump/OCAML_VERSION"; }
ocaml_pin_at() { apk_pin_host_at "$1" "$(ocaml_pin_version)"; }
ocaml_pin_taken() { local h; h=$(ocaml_pin_home); apk_pin_fresh "$ocaml_pin_file" "$h" && [ -x "$h/bin/ocamlc" ] && [ -x "$h/root/usr/bin/ocamlc.opt" ]; }

ocaml_pin_env() {
  local h c o
  h=$(ocaml_pin_home)
  if ocaml_pin_taken; then
    export ARBACE_OCAMLC=$h/bin/ocamlc ARBACE_OCAMLOPT=$h/bin/ocamlopt ARBACE_OCAMLC_BIN=$h/root/usr/bin/ocamlc ARBACE_OCAMLOPT_BIN=$h/root/usr/bin/ocamlopt
    export ARBACE_OCAML_LIB=$h/root/usr/lib/ocaml
    return 0
  fi
  export ARBACE_OCAML_LIB=/usr/lib/ocaml
  c= o= # the host's ocamlc and ocamlopt: the oracle tier's alone (queue 764)
  if [ "${1:-}" = --oracle ]; then
    c=$(type -P ocamlc 2>"$TMPDIR/ocaml-pin.err") || c=
    o=$(type -P ocamlopt 2>"$TMPDIR/ocaml-pin.err") || o=
  fi
  case $c$o in *"$h"/*) c= ;; esac # a wrapper left on PATH by a caller, its tree since gone
  if [ -n "$c" ] && [ -n "$o" ] && ocaml_pin_at "$c" && ocaml_pin_at "$o"; then
    export ARBACE_OCAMLC=$c ARBACE_OCAMLOPT=$o ARBACE_OCAMLC_BIN=$c ARBACE_OCAMLOPT_BIN=$o
  else export ARBACE_OCAMLC=$ocaml_pin_absent ARBACE_OCAMLOPT=$ocaml_pin_absent ARBACE_OCAMLC_BIN=$ocaml_pin_absent ARBACE_OCAMLOPT_BIN=$ocaml_pin_absent; fi
}

ocaml_pin_path() {  # the tree's wrappers first on PATH when it is taken, and ocaml_pin_env; no OCaml run
  local h
  ocaml_pin_taken || return 0
  ocaml_pin_env
  h=$(ocaml_pin_home)
  case ":$PATH:" in ":$h/bin:"*) ;; *) PATH=$h/bin:$(printf %s ":$PATH:" | sed "s|:$h/bin:|:|g; s|^:||; s|:\$||") ;; esac
  export PATH OCAMLLIB=$h/root/usr/lib/ocaml # the tools built on the tree (ocdump) find the tree's stdlib by it too, not /usr/lib/ocaml
}

ocaml_pin_have() { [ -n "${ARBACE_OCAMLC:-}" ] || ocaml_pin_env; [ "$ARBACE_OCAMLC" != "$ocaml_pin_absent" ]; }
ocaml_pin_why() {
  local p v=; p=$(type -P ocamlopt 2>"$TMPDIR/ocaml-pin.err") && v=$(apk_pin_host_version "$p")
  echo "OCaml's tree is not taken (the host's ocamlopt, its apk ${v:-none}, is the oracle tier's alone); tools/ocdump/OCAML_VERSION pins $(ocaml_pin_version); bin/repr-ocaml ocaml take, after $ocaml_pin_how once in the main checkout"
}

# ocaml_pin_id: :ocaml's identity (test/gate/steps.edn's :host-ids :ocaml, the recipe of gate_ocaml_id: ocamlc's and ocamlopt's
# version lines, their executables' bytes through the links, and the digests of compiler-libs' ocamlcommon.cmxa/.a/.cma and the
# stdlib's .cma/.cmxa/.a, "missing FILE" for one that is not there) of the oracle ocaml_pin_env names; none when none is at the
# pin. The tree's bytes are the pinned apks', so the identity is the same as the host's at 5.5.0-r0
ocaml_pin_id() {
  local d f
  ocaml_pin_have || { echo none; return; }
  d=$("$ARBACE_OCAMLC" -where 2>"$TMPDIR/ocaml-pin.err")
  { "$ARBACE_OCAMLC" -version 2>"$TMPDIR/ocaml-pin.err" | head -1; "$ARBACE_OCAMLOPT" -version 2>"$TMPDIR/ocaml-pin.err" | head -1
    sha256sum < "$(readlink -f "$(command -v "$ARBACE_OCAMLC_BIN")")" | cut -c1-64
    sha256sum < "$(readlink -f "$(command -v "$ARBACE_OCAMLOPT_BIN")")" | cut -c1-64
    for f in "$d/compiler-libs/ocamlcommon.cmxa" "$d/compiler-libs/ocamlcommon.a" "$d/compiler-libs/ocamlcommon.cma" "$d/stdlib.cma" "$d/stdlib.cmxa" "$d/stdlib.a"; do
      if [ -f "$f" ]; then sha256sum < "$f" | cut -c1-64; else echo "missing $f"; fi; done; } | sha256sum | cut -c1-64
}

ocaml_pin_wrappers() {  # HOME: HOME/bin/NAME for every command of the tree's usr/bin, OCAMLLIB the tree's
  local h=$1 f n
  rm -rf "${h:?}/bin.new.$$"; mkdir -p "$h/bin.new.$$" || return 1
  for f in "$h"/root/usr/bin/*; do
    n=${f##*/}
    case $n in *-ocamlrun*|*-ocamlrund*|*-ocamlruni*) continue ;; esac
    { echo '#!/bin/sh'
      echo "# OCaml 5.5.0 at its pin, the tree $h/root (bin/lib/repr-ocaml/ocaml-pin.bash): its standard library by OCAMLLIB"
      echo "OCAMLLIB='$h/root/usr/lib/ocaml'; export OCAMLLIB"
      if [ "$n" = ocaml ]; then echo "exec '$h/root/usr/bin/ocamlrun' '$h/root/usr/bin/ocaml' \"\$@\""; else echo "exec '$f' \"\$@\""; fi; } > "$h/bin.new.$$/$n"
    chmod 755 "$h/bin.new.$$/$n"
  done
  rm -rf "${h:?}/bin"; mv "$h/bin.new.$$" "$h/bin"
}

ocaml_pin_take() {
  local h; h=$(ocaml_pin_home)
  apk_pin_take "$ocaml_pin_file" "$h" "ocaml" "$ocaml_pin_how" && { ocaml_pin_taken || ocaml_pin_wrappers "$h"; }
}
ocaml_pin_fetch() {
  local h; h=$(ocaml_pin_home)
  apk_pin_fetch "$ocaml_pin_file" "$h" "ocaml" "$ocaml_pin_how" && { ocaml_pin_taken || ocaml_pin_wrappers "$h"; }
}
