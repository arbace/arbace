#!/bin/bash
# The own platform and the own ct.sym taken from a place by their pins (the user, 2026-12-29), for a tree that cannot make them: the
# essential clean run's clone, whose step j2g-edge needs both while their maker, the step javac-tool, is the full tier's. The pins are
# jdk/javac/platform.sha256 (a line a module, over all its files) and jdk/javac/ct-sym.sha256; a place is a hint, the pin the trust: what
# is copied is hashed after the copy, and a module missing, differing or unpinned, or no ct.sym of the pin, refuses by name, with nothing
# put into TO. Nothing is built here, and nothing passed over.
#
#   test/javac-platform/fetch.bash PLACE TO   PLACE/platform-PIN20 (PLACE: the main checkout's .tmp/gate-exe) into TO/platform-PIN20: its
#                                             modules, the pinned ct.sym, and `fetched`, the mark that it is no build's (bin/gate --clean
#                                             never publishes it). Its generated sources and descriptors stay behind: no essential step reads them
#   test/javac-platform/fetch.bash --renew [--jobs N]
#                                             both pins written again after a change of what they are made from: the platform built (JAVAC_EXE,
#                                             javac's tool; 10 to 13 minutes at 3 jobs), its pin, its cache, then ct.sym (a minute) and its pin
#                                             (from the committed pack of generated sources: when those change, platform-own --gensrc DIR --pack first)
#
# What a fetch does not show: that this commit's javac makes these bytes. The full tier does: javac-tool builds both where the cache has none
# (always in bin/gate --full --clean) and refuses what is not the pin's, and javac-platform-rebuild and javac-ctsym-rebuild do so weekly.
set -uo pipefail
root=$(cd "$(dirname "${BASH_SOURCE[0]}")/../.." && pwd)
a1=${1:-} a2=${2:-} a3=${3:-}; n=$#
# (bin/javac-vendor's functions: pin_modules, pin_line, module_hash, ct_sym_key; FETCH_OUT: another jdk/javac, the test's)
# shellcheck disable=SC1090
JAVAC_VENDOR_LIB=1 . "$root/bin/javac-vendor" --out "${FETCH_OUT:-$root/jdk/javac}"
set +e
renew="after a change of what they are made from the pins are renewed by test/javac-platform/fetch.bash --renew"
no() { echo "platform-fetch: REFUSED: $* ($renew)" >&2; }

fetch() {
  local place=$1 to=$2 key s t m h want f got bad=0
  [ "$(platform_kind)" = own ] && [ "$(ct_sym_kind)" = own ] || { no "a pin of $out is not the own platform's (# kind: own)"; return 1; }
  [ -n "$(pin_modules)" ] || { no "$out/platform.sha256 names no module"; return 1; }
  want=$(pin_line "$cts_pin" ct.sym); [ -n "$want" ] || { no "$cts_pin names no ct.sym"; return 1; }
  key=platform-$(sha256sum < "$out/platform.sha256" | cut -c1-20); s=$place/$key
  [ -f "$s/ok" ] || { no "no own platform of the pin at $s: bin/javac-vendor tool or bin/javac-vendor platform-cache makes it there"; return 1; }
  [ ! -e "$to/$key" ] || { no "$to/$key is there already"; return 1; }
  t=$to/$key.tmp.$$; mkdir -p "$t/modules" || return 1
  for m in $(pin_modules); do
    [ -d "$s/modules/$m" ] || { no "$s has no module $m"; bad=1; continue; }
    cp -rL "$s/modules/$m" "$t/modules/$m" || { no "$s/modules/$m does not copy"; bad=1; continue; }
    # (module_hash looks past javac's markers _the.*: none may come along unseen)
    f=$(find "$t/modules/$m" -name '_the.*' | head -1); [ -z "$f" ] || { no "$s/modules/$m has a file no pin covers: ${f##*/}"; bad=1; }
    h=$(module_hash "$t/modules/$m"); want=$(pin_line "$out/platform.sha256" "$m")
    [ "$h" = "$want" ] || { no "the module $m of $s is $h, pinned $want"; bad=1; }
  done
  want=$(pin_line "$cts_pin" ct.sym)
  if f=$(ct_sym_pinned "$s"); then
    got=$t/ct-sym-$(ct_sym_key | cut -c1-20)
    mkdir -p "$got" && cp -L "$f" "$got/ct.sym" && h=$(sha256sum < "$got/ct.sym" | cut -c1-64) && [ "$h" = "$want" ] && : > "$got/ok" \
      || { no "the copy of $f is ${h:-none}, pinned $want"; bad=1; }
  else
    f=$(ls -d "$s"/ct-sym-*/ct.sym 2>"$quiet" | head -1)
    no "$s has no ct.sym of the pin $want$([ -z "$f" ] || echo " (${f#$s/} is $(sha256sum < "$f" | cut -c1-64))"): bin/javac-vendor ct-sym-own makes it"; bad=1
  fi
  if [ $bad = 0 ] && cp "$out/platform.sha256" "$t/pin.committed" && echo "$s" > "$t/fetched" && : > "$t/ok" && mv -T "$t" "$to/$key"; then
    echo "platform-fetch: the own platform ($(pin_modules | wc -l) modules) and ct.sym from $s, each the pin's: fetched, not built by this commit's javac"
    return 0
  fi
  rm -rf "${t:?}"; return 1
}

renew() {
  local d=$work/renew h
  [ -x "${JAVAC_EXE:-$root/target/arbace-go/amd64/arbace-javac}" ] || { echo "platform-fetch --renew: no javac's tool (JAVAC_EXE; bin/javac-vendor tool DIR builds it)" >&2; return 1; }
  export REPR_JAVA_EXE=${JAVAC_EXE:-$root/target/arbace-go/amd64/arbace-javac}
  "$root/bin/javac-vendor" --work "$work" --out "$out" platform-own "$d" --jobs "$1" --pin || return 1
  # (a pin that didn't move keeps the platform it has: --seed would put this one in its place under its readers)
  "$root/bin/javac-vendor" --work "$work" --out "$out" platform-cache --check > "$quiet" 2>&1 \
    || "$root/bin/javac-vendor" --work "$work" --out "$out" platform-cache --seed "$d" || return 1
  JAVAC_EXE=$REPR_JAVA_EXE ct_sym_make "$work/renew-ct-sym" || return 1
  h=$(sha256sum < "$work/renew-ct-sym/ct.sym" | cut -c1-64)
  sed -i -E "s/^[0-9a-f]{64}  ct\.sym\$/$h  ct.sym/" "$cts_pin" && [ "$(pin_line "$cts_pin" ct.sym)" = "$h" ] || { echo "platform-fetch --renew: $cts_pin not written" >&2; return 1; }
  JAVAC_EXE=$REPR_JAVA_EXE ct_sym_own > "$quiet" || return 1
  echo "platform-fetch --renew: $out/platform.sha256 and $cts_pin are what this checkout makes: git diff says whether they moved"
}

case $a1 in
  --renew) [ "$n" = 1 ] || { [ "$n" = 3 ] && [ "$a2" = --jobs ]; } || fail "fetch.bash --renew [--jobs N]"; renew "${a3:-3}" ;;
  -*|'') fail "fetch.bash PLACE TO | --renew [--jobs N]" ;;
  *) [ "$n" = 2 ] || fail "fetch.bash PLACE TO"; fetch "$a1" "$a2" ;;
esac
