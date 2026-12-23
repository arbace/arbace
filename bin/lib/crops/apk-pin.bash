# An oracle kept at its pin as Alpine apks extracted into a tree under the main checkout's .tmp, never installed, as the pinned
# rustc is (RIND11 (a), bin/lib/repr-rust/rustc-pin.bash): the host's apk moves on while the records stay the pinned version's.
# Queue 637 (the user's ruling on report 635, 2026-12-10): CPython 3.14.10 (bin/lib/repr-python/python-pin.bash) and Chez Scheme
# 10.3.0 (bin/lib/repr-scheme/chez-pin.bash). Sourced after $root is set.
#
# A pin file holds "SHA256  ARCH/REPO/FILE" lines (tools/pydump/apks.sha256's format; '#' lines are comments): the apks of the
# machine's architecture (uname -m: x86_64, aarch64) are the tree. The apks live in one store, ARBACE_PINNED_APKS, else the main
# checkout's .tmp/pinned-apks/, as ARCH/FILE (the host's copies, fetched 2026-12-10 and checked by `apk verify`, are there).
#
#   apk_pin_store            the store's directory
#   apk_pin_arch             this machine's apk architecture (ARBACE_APK_ARCH in its place: a proof of another
#                            architecture's tree, which this machine extracts and hashes but cannot run)
#   apk_pin_lines PIN        the pin's lines for this architecture ("SHA REL"), none when it pins none
#   apk_pin_key PIN          the SHA-256 of those lines: the tree's marker (HOME/root.extracted) when it is taken
#   apk_pin_fresh PIN HOME   status 0 when HOME/root is extracted from exactly those apks
#   apk_pin_take PIN HOME NAME FETCH
#                            each apk checked in the store by its SHA-256, then all extracted into HOME/root (a new tree
#                            swapped in under a lock, the marker written last); a missing apk refused with FETCH, the command
#                            that fetches it once in the main checkout
#   apk_pin_fetch PIN HOME NAME FETCH
#                            the missing apks downloaded into the store (the main checkout only: a worktree and the clean run's
#                            clone never download) from ARBACE_APK_MIRRORS, each by its SHA-256 (another file is never
#                            taken), then apk_pin_take
#   apk_pin_host_version FILE
#                            the version (23.1.5-r0) of the installed apk whose files hold FILE (an absolute path, its links
#                            resolved), from apk's database (ARBACE_APK_DB, default /lib/apk/db/installed: its F: directory and R:
#                            file lines), read and never run; nothing when no apk holds it (queue 764, after 759's and 762's)
#   apk_pin_host_at FILE VER status 0 when that apk's version, its release (-rN) aside, is VER or VER.N: the pin libraries' host
#                            fallback, the oracle tier's alone (CLAUDE.md: no host toolchain at check time), knows a host tool's
#                            version by its apk, never by running it
# Mirrors (ARBACE_APK_MIRRORS, Alpine edge bases; a file is BASE/REPO/ARCH/FILE): dl-cdn first, then mirror.latigo.net, which
# keeps the files dl-cdn's edge drops (report 635: dl-cdn had dropped chez-scheme-10.3.0-r2, latigo still served it).

. "${BASH_SOURCE[0]%/*}/../root-guard.bash" && arbace_root_guard || return 1 # queue 638: refuses a $root that is not the checkout
. "${BASH_SOURCE[0]%/*}/../tmpdir.bash" || return 1 # its errors go to $TMPDIR: unset, the checkout's .tmp/tmp, never / (as root-guard for $root)
. "$root/bin/lib/crops/take.bash" # crop_main
apk_pin_mirrors_default="https://dl-cdn.alpinelinux.org/alpine/edge https://mirror.latigo.net/alpine/edge"

apk_pin_store() { echo "${ARBACE_PINNED_APKS:-$(crop_main)/.tmp/pinned-apks}"; }
apk_pin_arch() { case ${ARBACE_APK_ARCH:-$(uname -m)} in x86_64|amd64) echo x86_64 ;; aarch64|arm64) echo aarch64 ;; *) echo "${ARBACE_APK_ARCH:-$(uname -m)}" ;; esac; }
apk_pin_lines() { awk -v a="$(apk_pin_arch)" '$1 !~ /^#/ && NF == 2 && index($2, a "/") == 1 { print $1, $2 }' "$1"; }
apk_pin_key() { apk_pin_lines "$1" | sha256sum | cut -c1-64; }
apk_pin_fresh() { [ -n "$(apk_pin_lines "$1")" ] && [ "$(cat "$2/root.extracted" 2>"$TMPDIR/apk-pin.err")" = "$(apk_pin_key "$1")" ]; }

apk_pin_take() {
  local pin=$1 h=$2 name=$3 how=$4 s want
  s=$(apk_pin_store)
  [ -n "$(apk_pin_lines "$pin")" ] || { echo "$name pin: ${pin#"$root"/} pins no apk for $(apk_pin_arch)" >&2; return 1; }
  want=$(apk_pin_key "$pin")
  mkdir -p "$h" || return 1
  (
    flock 9
    [ "$(cat "$h/root.extracted" 2>"$TMPDIR/apk-pin.err")" = "$want" ] && [ -d "$h/root" ] && exit 0
    while read -r sha rel; do
      f=$s/$(apk_pin_arch)/${rel##*/}
      [ -f "$f" ] || { echo "$name pin: no $f (${pin#"$root"/}): $how, in the main checkout" >&2; exit 1; }
      [ "$(sha256sum < "$f" | cut -c1-64)" = "$sha" ] || { echo "$name pin: $f: SHA-256 is not $sha (${pin#"$root"/})" >&2; exit 1; }
    done < <(apk_pin_lines "$pin")
    rm -rf "${h:?}/root.new.$$"; mkdir -p "$h/root.new.$$"
    while read -r sha rel; do
      tar --warning=no-unknown-keyword -xzf "$s/$(apk_pin_arch)/${rel##*/}" -C "$h/root.new.$$" 2>"$TMPDIR/apk-pin.err" \
        || tar -xzf "$s/$(apk_pin_arch)/${rel##*/}" -C "$h/root.new.$$" || exit 1
    done < <(apk_pin_lines "$pin")
    rm -f "$h/root.new.$$"/.PKGINFO "$h/root.new.$$"/.SIGN.* "$h/root.new.$$"/.pre-* "$h/root.new.$$"/.post-*
    rm -f "$h/root.extracted"; rm -rf "${h:?}/root"; mv "$h/root.new.$$" "$h/root"
    echo "$want" > "$h/root.extracted"
    echo "== $name pin: $(apk_pin_lines "$pin" | awk '{ n = $2; sub(/.*\//, "", n); printf "%s%s", s, n; s = ", " }') extracted into $h/root" >&2
  ) 9> "$h/take.lock"
}

apk_pin_fetch() {
  local pin=$1 h=$2 name=$3 how=$4 s d sha rel f m ok repo
  s=$(apk_pin_store); d=$s/$(apk_pin_arch)
  [ "$(crop_main)" = "$root" ] || [ -n "${ARBACE_PINNED_APKS:-}" ] ||
    { echo "$name pin: a worktree never downloads: fetch once in the main checkout (cd $(crop_main) && $how)" >&2; return 1; }
  mkdir -p "$d" || return 1
  while read -r sha rel; do
    f=$d/${rel##*/}
    [ -f "$f" ] && [ "$(sha256sum < "$f" | cut -c1-64)" = "$sha" ] && continue
    repo=${rel#*/}; repo=${repo%%/*}; ok=
    for m in ${ARBACE_APK_MIRRORS:-$apk_pin_mirrors_default}; do
      echo "== $name pin: ${rel##*/} from $m" >&2
      if curl -sSfL -m 1800 -o "$f.part.$$" "$m/$repo/$(apk_pin_arch)/${rel##*/}" 2>"$TMPDIR/apk-pin.err" &&
         [ "$(sha256sum < "$f.part.$$" | cut -c1-64)" = "$sha" ]; then
        mv "$f.part.$$" "$f"; ok=1; break
      fi
      rm -f "$f.part.$$"
    done
    [ -n "$ok" ] || { echo "$name pin: ${rel##*/} at $sha on none of the mirrors (ARBACE_APK_MIRRORS): another file is never taken" >&2; return 1; }
  done < <(apk_pin_lines "$pin")
  apk_pin_take "$pin" "$h" "$name" "$how"
}

apk_pin_host_version() {
  local f; f=$(readlink -f "$1" 2>"$TMPDIR/apk-pin.err") || return 0
  awk -v t="${f#/}" '/^V:/ { v = substr($0, 3) } /^F:/ { d = substr($0, 3) } /^R:/ && d "/" substr($0, 3) == t { print v; exit } /^$/ { d = "" }' \
    "${ARBACE_APK_DB:-/lib/apk/db/installed}" 2>"$TMPDIR/apk-pin.err"
}
apk_pin_host_at() {
  local v; v=$(apk_pin_host_version "$1"); v=${v%-r[0-9]*}
  [ -n "$v" ] && { [ "$v" = "$2" ] || [ "${v#"$2".}" != "$v" ]; }
}
