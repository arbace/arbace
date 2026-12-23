# GHC 9.14.1 at its pin (the user's ruling of 2026-12-10: every oracle toolchain at its pin; parallel to OCaml's and LLVM's,
# bin/lib/repr-ocaml/ocaml-pin.bash and bin/lib/repr-llvm/llvm-pin.bash): Alpine's ghc-9.14.1-r2, the build of
# tools/hsdump/GHC_VERSION whose dumps, trees, interfaces, STG and runs the Haskell records hold (:ghc b9908216...), kept as its apk
# extracted into the main checkout's .tmp/ghc-9.14.1/root and never installed, as the pinned rustc is
# (bin/lib/repr-rust/rustc-pin.bash): the host's ghc follows `apk upgrade` freely. The apks: tools/hsdump/ghc-apks.sha256
# (bin/lib/crops/apk-pin.bash's format and store). Sourced by bin/repr-haskell, bin/hsi, bin/oracle-records and bin/gate, after
# $root and TMPDIR are set.
#
# The tree is relocatable as it comes: the binaries' RUNPATH is $ORIGIN-relative (usr/lib/ghc-9.14.1/bin/ghc-9.14.1 finds its
# libraries in ../lib/x86_64-linux-ghc-9.14.1-*), the package database names its directories by ${pkgroot}, and the settings file
# names unlit by $topdir and the C toolchain by name (cc, ld, ar, ranlib: the PATH's). Only the apk's usr/bin scripts hold absolute
# paths (exedir, libdir, bindir, includedir under /usr): take writes HOME/bin, the same scripts with /usr/lib/ghc-9.14.1, /usr/bin,
# /usr/include and /usr/share/doc re-rooted under the tree and HOME/bin (sed over the apk's own text; the apk's bytes untouched, the
# host identity hashes them), so ghc passes -B the tree's libdir, ghc-pkg --global-package-db the tree's package.conf.d, hsc2hs the
# tree's template, runghc -f the tree's ghc, ghci the wrapper ghc. Left the system's (the hosts that made the records had them
# installed as ghc's dependencies; ghc only calls or links them): gcc's cc, ld, ar and ranlib (the settings' "C compiler command"
# and the rest, by PATH: the place a pinned gcc's tree would be put first later), gmp-dev and libffi-dev (-lgmp, -lffi when a
# program links; -ltinfo, ncurses-dev's, only for programs on terminfo or haskeline, which no step links), libgmp, libffi and
# ncursesw (the compiler's own NEEDED libraries), the package system-cxx-std-lib's
# library-dirs (/usr/lib/gcc/x86_64-alpine-linux-musl/15.2.0/../../../../lib, libstdc++: the other place a pinned gcc would be
# named, by a relocated copy of the package database, not done), and llvm15's llc and opt and clang16 for -fllvm, which no
# step uses (absolute in the settings file).
# GHC writes its libdir's absolute path into what it makes, and the records were made at /usr/lib/ghc-V: ghc_pin_ns runs the
# crop's scripts in a mount namespace where the tree is that path, so the tree's answers are the records'.
#
#   ghc_pin_home          the tree's home: ARBACE_GHC_HOME, else the main checkout's .tmp/ghc-9.14.1
#   ghc_pin_version       the pinned version, tools/hsdump/GHC_VERSION
#   ghc_pin_at EXE        status 0 when the apk that installed EXE is at that version (ghc_pin_apk_version): EXE is never run
#   ghc_pin_env [--oracle]
#                         the oracle named, PATH unchanged (bin/gate: the host :ghc's identity alone): ARBACE_GHC (the wrapper of the
#                         taken tree, else with --oracle alone, the oracle tier's (bin/gate --oracle, bin/oracle-records), the PATH's
#                         ghc when its apk is at the pin, else the missing name ghc-not-at-the-pin, which makes the host :ghc absent:
#                         no key, no run); a value the caller set is kept. No GHC runs here (queue 762, after 759's gcc: CLAUDE.md,
#                         no host toolchain at check time)
#   ghc_pin_path          ghc_pin_env, and HOME/bin first on PATH when the tree is taken (the crop's scripts: their ghc, ghc-pkg,
#                         runghc, hsc2hs are the pinned ones); no GHC run
#   ghc_pin_have, ghc_pin_why   a GHC at the pin; the refusal's reason
#   ghc_pin_id            :ghc's identity, the recorded recipe (test/oracle-records/oracle.bash's oracle_ghc_id) over ARBACE_GHC
#   ghc_pin_ns "$0" "$@"   the script again in the namespace where the tree is /usr/lib/ghc-V (below)
#   ghc_pin_take          the tree from the store's apk (bin/repr-haskell ghc take); ghc_pin_fetch downloads it first

. "${BASH_SOURCE[0]%/*}/../root-guard.bash" && arbace_root_guard || return 1 # queue 638: refuses a $root that is not the checkout
. "${BASH_SOURCE[0]%/*}/../tmpdir.bash" || return 1 # its errors go to $TMPDIR: unset, the checkout's .tmp/tmp, never / (as root-guard for $root)
. "$root/bin/lib/crops/apk-pin.bash"
# ghc_pin_apk_version FILE: the version of the apk whose files hold FILE (its links resolved), from apk's database (ARBACE_APK_DB, default
# /lib/apk/db/installed: its F: directory and R: file lines), read and never run (queue 762, as 759's gcc_pin_apk_version); nothing
# when no apk holds it
ghc_pin_apk_version() {
  local f; f=$(readlink -f "$1" 2>"$TMPDIR/ghc-pin.err") || return 0
  awk -v t="${f#/}" '/^V:/ { v = substr($0, 3) } /^F:/ { d = substr($0, 3) } /^R:/ && d "/" substr($0, 3) == t { print v; exit } /^$/ { d = "" }' \
    "${ARBACE_APK_DB:-/lib/apk/db/installed}" 2>"$TMPDIR/ghc-pin.err"
}
ghc_pin_file=${ARBACE_GHC_PIN:-$root/tools/hsdump/ghc-apks.sha256}
ghc_pin_absent=ghc-not-at-the-pin
ghc_pin_how="bin/repr-haskell ghc fetch"

ghc_pin_home() { echo "${ARBACE_GHC_HOME:-$(crop_main)/.tmp/ghc-$(ghc_pin_version)}"; }
ghc_pin_version() { cat "$root/tools/hsdump/GHC_VERSION"; }
ghc_pin_at() { local v; v=$(ghc_pin_apk_version "$1"); [ -n "$v" ] && [ "${v%-r[0-9]*}" = "$(ghc_pin_version)" ]; }
ghc_pin_wkey() { echo "$(apk_pin_key "$ghc_pin_file") $(ghc_pin_home)"; }
ghc_pin_taken() {
  local h; h=$(ghc_pin_home)
  apk_pin_fresh "$ghc_pin_file" "$h" && [ -x "$h/bin/ghc" ] && [ "$(cat "$h/bin.key" 2>"$TMPDIR/ghc-pin.err")" = "$(ghc_pin_wkey)" ]
}

ghc_pin_env() {
  local h p
  [ -z "${ARBACE_GHC:-}" ] || { export ARBACE_GHC; return 0; }
  h=$(ghc_pin_home)
  if ghc_pin_taken; then ARBACE_GHC=$h/bin/ghc
  elif [ "${1:-}" != --oracle ]; then ARBACE_GHC=$ghc_pin_absent # outside the oracle tier an absent tree is not taken: no host ghc
  else
    p=$(type -P ghc 2>"$TMPDIR/ghc-pin.err") || p=
    case $p in "$h"/*) p= ;; esac # a wrapper left on PATH by a caller, its tree since gone
    if [ -n "$p" ] && ghc_pin_at "$p"; then ARBACE_GHC=$p; else ARBACE_GHC=$ghc_pin_absent; fi
  fi
  export ARBACE_GHC
}

ghc_pin_path() {
  local h
  ghc_pin_env "$@"
  # GHC's cc (CPP, hsc2hs) is the host's, as where the records were made: a caller's pinned gcc (bin/oracle-records' gcc_pin_path,
  # the main checkout's .tmp/gcc-15.2.0/path, whose wrappers' --sysroot names the gcc tree's headers by its paths) taken off PATH
  PATH=$(printf %s "$PATH" | awk -v RS=: -v ORS= '!/\/\.tmp\/gcc-[0-9][^\/]*\/path\n?$/ {sub(/\n$/, ""); printf "%s%s", s, $0; s = ":"}'); export PATH
  ghc_pin_taken || return 0
  h=$(ghc_pin_home)
  case ":$PATH:" in ":$h/bin:"*) ;; *) PATH=$h/bin:$(printf %s ":$PATH:" | sed "s|:$h/bin:|:|g; s|^:||; s|:\$||") ;; esac
  export PATH
}

# ghc_pin_ns "$0" "$@": the crop's scripts' answers path-free. GHC writes its libdir's absolute path into what it makes (CPP's line
# markers, whose files the helper hashes by those paths and whose text it digests as :cpp :output; the interfaces' addDependentFile
# and hashes; the native inputs' LIBDIR and sysroot), and the records were made at /usr/lib/ghc-V. So when the tree is the oracle
# (ARBACE_GHC its wrapper), the script re-runs itself in a mount namespace of its own (unshare -m: the mounts are seen by that
# process tree alone and go with it) where the tree's usr/lib/ghc-V is /usr/lib/ghc-V (bound over the host's when there is one,
# else the tree's usr/lib over the host's /usr/lib, read-only), PATH's ghc the apk's own usr/bin scripts, unchanged: GHC runs at
# the recorded paths, reading the tree's bytes. The host's system is untouched. ARBACE_GHC_NS: 1 inside, 0 never (the wrappers'
# paths, the answers then differing from the records by the libdir: the negative control); without unshare or the right to mount
# (not root) the script stays on the wrappers, as with 0
ghc_pin_ns_mount() {
  local v t; v=$(ghc_pin_version); t=$(ghc_pin_home)/root
  if [ -d "/usr/lib/ghc-$v" ]; then echo "mount --bind '$t/usr/lib/ghc-$v' '/usr/lib/ghc-$v'"
  else echo "mount -t overlay overlay -o 'lowerdir=$t/usr/lib:/usr/lib' /usr/lib"; fi
}
ghc_pin_ns() {
  local v t m
  v=$(ghc_pin_version); t=$(ghc_pin_home)/root
  case ${ARBACE_GHC_NS:-} in
    1) ARBACE_GHC=$t/usr/bin/ghc
       PATH=$t/usr/bin:$(printf %s ":$PATH:" | sed "s|:$(ghc_pin_home)/bin:|:|g; s|:$t/usr/bin:|:|g; s|^:||; s|:\$||")
       export ARBACE_GHC PATH; return 0 ;;
    0) return 0 ;;
  esac
  ghc_pin_taken && [ "${ARBACE_GHC:-}" = "$(ghc_pin_home)/bin/ghc" ] || return 0
  command -v unshare > /dev/null || return 0
  m=$(ghc_pin_ns_mount)
  # the mount took (queue 762: read from the files the pin fixes, the tree's settings at the recorded libdir, no GHC run; before it
  # ghc-V --print-libdir ran here in every Haskell step)
  unshare -m sh -c "$m && cmp -s /usr/lib/ghc-$v/lib/settings '$t/usr/lib/ghc-$v/lib/settings' && [ -x /usr/lib/ghc-$v/bin/ghc-$v ]" \
    > "$TMPDIR/ghc-pin.err" 2>&1 || return 0
  ARBACE_GHC_NS=1 exec unshare -m sh -c "$m && exec \"\$0\" \"\$@\"" "$@"
}

ghc_pin_have() { [ -n "${ARBACE_GHC:-}" ] || ghc_pin_env; [ "$ARBACE_GHC" != "$ghc_pin_absent" ]; }
ghc_pin_why() {
  local p v=; p=$(type -P ghc 2>"$TMPDIR/ghc-pin.err") && v=$(ghc_pin_apk_version "$p")
  echo "GHC $(ghc_pin_version)'s tree is not taken (the host's ghc, its apk ${v:-none}, is the oracle tier's alone); bin/repr-haskell ghc take, after $ghc_pin_how once in the main checkout"
}

# ghc_pin_id: :ghc's identity (test/gate/steps.edn's :host-ids :ghc, oracle_ghc_id's recipe: ghc's --version line, then the
# SHA-256 of {libdir}/../bin/ghc-[0-9]* and of {libdir}/package.conf.d/ghc-[0-9]*.conf, "missing GLOB" for a glob with no file)
# of the oracle ARBACE_GHC names; none when none is at the pin. The tree's bytes are the pinned apk's, so the identity is the
# same as the host's at 9.14.1-r2
ghc_pin_id() {
  local d g m p
  ghc_pin_have || { echo none; return; }
  d=$("$ARBACE_GHC" --print-libdir 2>"$TMPDIR/ghc-pin.err")
  { "$ARBACE_GHC" --version 2>"$TMPDIR/ghc-pin.err" | head -1
    for g in "$d/../bin/ghc-[0-9]*" "$d/package.conf.d/ghc-[0-9]*.conf"; do
      m=0
      for p in $g; do [ -f "$p" ] && { sha256sum < "$p" | cut -c1-64; m=1; }; done
      [ $m = 1 ] || echo "missing $g"
    done; } | sha256sum | cut -c1-64
}

# ghc_pin_wrappers HOME: HOME/bin, the apk's usr/bin scripts with their absolute paths re-rooted (the tree's usr/lib/ghc-V, usr/include,
# usr/share/doc; bindir HOME/bin) and its links as links; HOME/bin.key last
ghc_pin_wrappers() {
  local h=$1 r=$1/root v f n
  v=$(ghc_pin_version)
  rm -rf "${h:?}/bin.new.$$"; mkdir -p "$h/bin.new.$$" || return 1
  rm -f "$h/bin.key"
  for f in "$r"/usr/bin/*; do
    n=${f##*/}
    if [ -L "$f" ]; then ln -s "$(readlink "$f")" "$h/bin.new.$$/$n"; continue; fi
    head -1 "$f" | grep -q '^#!/bin/sh' || { echo "ghc pin: $f is not a shell wrapper" >&2; rm -rf "$h/bin.new.$$"; return 1; }
    { head -1 "$f"
      echo "# GHC $v at its pin, the tree $r (bin/lib/repr-haskell/ghc-pin.bash): the apk's own usr/bin/$n, its paths re-rooted"
      tail -n +2 "$f" | sed -e "s|\"/usr/lib/ghc-$v/|\"$r/usr/lib/ghc-$v/|g" -e "s|^bindir=\"/usr/bin\"|bindir=\"$h/bin\"|" \
        -e "s|^includedir=\"/usr/include\"|includedir=\"$r/usr/include\"|" -e "s|^docdir=\"/usr/share/doc/|docdir=\"$r/usr/share/doc/|"; } > "$h/bin.new.$$/$n"
    chmod 755 "$h/bin.new.$$/$n"
    if grep -n -E '"/usr|=/usr' "$h/bin.new.$$/$n" > "$TMPDIR/ghc-pin.err"; then
      echo "ghc pin: $n still names the system's paths:" >&2; cat "$TMPDIR/ghc-pin.err" >&2; rm -rf "$h/bin.new.$$"; return 1
    fi
  done
  [ -x "$h/bin.new.$$/ghc" ] || { echo "ghc pin: no ghc in the tree's apk" >&2; rm -rf "$h/bin.new.$$"; return 1; }
  rm -rf "${h:?}/bin"; mv "$h/bin.new.$$" "$h/bin"
  ghc_pin_wkey > "$h/bin.key"
}

ghc_pin_take() {
  local h; h=$(ghc_pin_home)
  apk_pin_take "$ghc_pin_file" "$h" "ghc" "$ghc_pin_how" || return 1
  ghc_pin_taken || (flock 8; ghc_pin_taken || ghc_pin_wrappers "$h") 8> "$h/take.lock"
}
ghc_pin_fetch() {
  local h; h=$(ghc_pin_home)
  apk_pin_fetch "$ghc_pin_file" "$h" "ghc" "$ghc_pin_how" || return 1
  ghc_pin_taken || (flock 8; ghc_pin_taken || ghc_pin_wrappers "$h") 8> "$h/take.lock"
}
