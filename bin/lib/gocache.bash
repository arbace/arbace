# Go's build cache by one rule, the gate's and a build's by hand alike (n-gocache-trim, 2026-11-19; test/gate/caches.edn's
# "{gocache}" row, whose numbers gocache_trim's defaults repeat and test/gate/gocache-trim-test.bash holds equal):
#   gocache_cap_kib SIZE_KIB FREE_KIB MAX_GIB [FREE_GIB [MIN_GIB]]: the cap in KiB, min(MAX, size + free - FREE), at least MIN
#                 (n-gate-gocache's rule: 40 GiB at most, less when keeping it would leave under 35 GiB free, never under 8);
#                 FREE_GIB "-" or empty: MAX alone
#   caches_go_busy: 0 when a process of Go's toolchain (ARBACE_GOROOT's go, compile, link, asm), or a bin/seed --build or --verify, runs
#                 on the host (GATE_CACHES_GO_BUSY=1|0 decides instead, the tests): never trim under a live build
#   gocache_held CMD ARG...: CMD, a build of Arbace's, with Go's build cache held from its first step to its last: the lock file
#                 GOCACHE/arbace-build.lock, shared; both trims take it exclusive or leave the cache alone. Between two go steps (goi's table,
#                 j2g, the prepare step) no process of Go's runs: 2026-12-30 16:00 UTC a trial in another checkout trimmed the host's
#                 cache there. A lock in the cache, not the builds' names in /proc: it is of the one cache they share, whatever
#                 checkout, wrapper or mode builds, it ends with its holder, and no trim starts between a look and a build's start.
#                 (bin/seed is known by its name, its text being in every kept stage 0's pins; its steps are go's own but for moments.)
#                 The cache is trimmed first (gocache_trim); a build inside a build holds it already
#   gocache_trim [GO]: GOCACHE (as GO's go env resolves it; GATE_CACHES_GOCACHE names it instead, the tests) trimmed to its cap
#                 by the least recently used, only when no Go build runs and only when it holds more than its cap: no age-based
#                 wipe while there is disk to spare. Only a cache of Arbace's own, one inside the checkout or its main checkout
#                 (GATE_CACHES_MAIN): the user's (~/.cache/go-build) is every Go program's on the host, and a build removes nothing there
#                 (2026-12-30; one line when the disk is short), and the gate's rule, caches_prune, only where `git config arbace.trimUserGoCache` is true. By gocache_held; prints one line.
#                 ARBACE_GOCACHE_MAX_GIB (40), ARBACE_GOCACHE_FREE_GIB (35), ARBACE_GOCACHE_MIN_GIB (8): the rule's numbers;
#                 GATE_CACHES_FREE_KIB: the free disk instead of df's (the tests); ARBACE_GOCACHE_TRIM_DRY=1: lists, removes nothing.
#                 ARBACE_GOCACHE_KEEP_MIN (default 90; the gate's 7200, Go's own five days) keeps its meaning as a bound: no entry
#                 used within that many minutes is removed, even over the cap. Until 2026-11-19 every entry unused for that long
#                 was removed whatever the disk (it cut the cache from 10.5 to 6.4 GiB on 2026-11-19, the next build cold).
#   gocache_apart DIR CMD ARG...: CMD, the build of a check's own program, with a cache of its own, DIR: Go's build cache as it is (its
#                 outputs hard links, its index files, which Go rewrites in place, copies), removed when CMD ends. So what the shared cache
#                 has is found, what only this program needs never enters it (2026-12-31: 5.8 GiB before the gate's three programs,
#                 14 after, and no trim while a build ran), and a trim beside the build takes nothing from it. Where it
#                 can't be made (another file system), CMD runs on the shared cache as before, and a line says so
. "${BASH_SOURCE[0]%/*}/root-guard.bash" && arbace_root_guard || return 1 # queue 638: refuses a $root that is not the checkout
gocache_cap_kib() {
  awk -v s="${1:-0}" -v f="${2:-0}" -v c="$3" -v fr="${4:--}" -v mn="${5:-0}" 'BEGIN {
    k = c * 1048576; if (fr != "-" && fr != "") { v = s + f - fr * 1048576; if (v < k) k = v }
    if (mn == "-") mn = 0; if (k < mn * 1048576) k = mn * 1048576; printf "%d", k }'
}
caches_go_busy() {
  case ${GATE_CACHES_GO_BUSY:-} in 1) return 0 ;; 0) return 1 ;; esac
  local g=${ARBACE_GOROOT:-/root/tamago-go} p e i a err=${TMPDIR:-$root/.tmp/tmp}/caches-go.err
  mkdir -p "${err%/*}"
  g=$(readlink -f "$g" 2>"$err" || echo "$g")
  for p in /proc/[0-9]*; do
    e=$(readlink "$p/exe" 2>"$err") || continue
    case $e in "$g"/bin/*|"$g"/pkg/tool/*) return 0 ;; esac
    { mapfile -d '' -t a < "$p/cmdline"; } 2>"$err" || continue
    for ((i = 0; i + 1 < ${#a[@]}; i++)); do
      case ${a[i]} in bin/seed|*/bin/seed) case ${a[i+1]} in --build|--verify) return 0 ;; esac ;; esac
    done
  done
  return 1
}
gocache_lock=arbace-build.lock # (test/gate/caches.edn's {gocache} row, :lock)
gocache_dir() { # gocache_dir GO: the cache GO's builds use here (GOENV=off, as bin/arbace-go's go_env), or nothing
  if [ -n "${GATE_CACHES_GOCACHE:-}" ]; then echo "$GATE_CACHES_GOCACHE"; else GOENV=off "$1" env GOCACHE 2>"${TMPDIR:-$root/.tmp/tmp}/gocache.discard" || true; fi
}
gocache_own() { # gocache_own DIR: whether the cache DIR lies in the checkout or its main checkout
  local d r
  declare -F arbace_main_checkout > "${TMPDIR:-$root/.tmp/tmp}/gocache.discard" || . "$root/bin/lib/gate-cache.bash"
  d=$(readlink -f "$1") || return 1
  for r in "$root" "${GATE_CACHES_MAIN:-$(arbace_main_checkout "$root")}"; do
    r=$(readlink -f "$r") && [ -n "$r" ] && [ "$r" != / ] || continue
    case $d in "$r"/*) return 0 ;; esac
  done
  return 1
}
gocache_fd= # the lock's descriptor while this shell holds it
gocache_held() {
  local go=${ARBACE_GOROOT:-/root/tamago-go}/bin/go d st
  [ -z "$gocache_fd" ] || { "$@"; return; }
  mkdir -p "${TMPDIR:-$root/.tmp/tmp}"
  gocache_trim "$go" >&2
  d=$(gocache_dir "$go")
  if [ -n "$d" ]; then
    if mkdir -p "$d" && exec {gocache_fd}>> "$d/$gocache_lock"; then
      flock -n -s "$gocache_fd" || { echo "   waiting for a trim of Go's build cache $d" >&2; flock -s "$gocache_fd"; } || return 1
    else gocache_fd=; echo "   Go's build cache $d takes no lock: a trim beside this build would not see it" >&2; fi
  fi
  "$@"
  st=$?
  [ -z "$gocache_fd" ] || exec {gocache_fd}>&-
  gocache_fd=
  return $st
}
gocache_linked() { # gocache_linked FROM TO: TO made from FROM's entries, FROM's lock held shared meanwhile
  local err=$2.err
  rm -rf "${2:?}"; mkdir -p "$2" && err=$(readlink -f "$2").err || return 1
  (
    cd "$1" || exit 1
    exec 9>> "$gocache_lock" && flock -s 9 || exit 1
    find . -mindepth 1 -type d -print0 | (cd "$2" && xargs -0 -r mkdir -p) || exit 1
    find . -mindepth 2 -type f ! -name '*-a' -print0 | xargs -0 -r cp -l --parents -t "$2" || exit 1
    find . -type f \( -name '*-a' -o -path './*' ! -path './*/*' ! -name "$gocache_lock" \) -print0 | xargs -0 -r cp -p --parents -t "$2"
  ) 2>"$err" && rm -f "$err"
}
gocache_apart() {
  local d=$1 from st=0; shift
  from=$(gocache_dir "${ARBACE_GOROOT:-/root/tamago-go}/bin/go")
  if [ -n "$from" ] && [ -d "$from" ]; then
    if gocache_linked "$from" "$d"; then
      GOCACHE=$(readlink -f "$d") "$@" || st=$?
      rm -rf "${d:?}"; return $st
    fi
    echo "   no cache apart from Go's $from: $(head -1 "$d.err" 2>&1)" >&2
    rm -rf "${d:?}" "$d.err"
  fi
  "$@"
}
gocache_trim() {
  local go=${1:-go} gocache keep=${ARBACE_GOCACHE_KEEP_MIN:-90} discard=${TMPDIR:-$root/.tmp/tmp}/gocache.discard
  local max=${ARBACE_GOCACHE_MAX_GIB:-40} fr=${ARBACE_GOCACHE_FREE_GIB:-35} mn=${ARBACE_GOCACHE_MIN_GIB:-8} sk fk capk lst n lfd
  mkdir -p "${discard%/*}"
  if caches_go_busy; then echo "   Go build cache left alone: a Go build runs (never trimmed under a live build)"; return 0; fi
  gocache=$(gocache_dir "$go")
  [ -n "$gocache" ] && [ -d "$gocache" ] || return 0
  if [ -n "${GATE_CACHES_FREE_KIB:-}" ]; then fk=$GATE_CACHES_FREE_KIB; else fk=$(df -Pk "$gocache" 2>"$discard" | awk 'NR == 2 {print $4 + 0}'); fi
  if ! gocache_own "$gocache"; then
    [ "$(gocache_cap_kib 0 "${fk:-0}" "$max" "$fr" 0)" -gt 0 ] \
      || echo "   the disk is short ($(( ${fk:-0} / 1048576 )) GiB free, under $fr); Go's build cache $gocache is not Arbace's own: left alone"
    return 0
  fi
  exec {lfd}>> "$gocache/$gocache_lock" || return 0
  if ! flock -n "$lfd"; then
    echo "   Go build cache left alone: a build of Arbace's uses it (its lock $gocache/$gocache_lock)"; exec {lfd}>&-; return 0
  fi
  sk=$(du -sk "$gocache" 2>"$discard" | cut -f1)
  capk=$(gocache_cap_kib "${sk:-0}" "${fk:-0}" "$max" "$fr" "$mn")
  if [ "${sk:-0}" -le "$capk" ]; then
    echo "   Go build cache kept: $(( ${sk:-0} / 1024 )) MB, its cap $(( capk / 1024 )) MB (at most $max GiB, $fr GiB left free, at least $mn GiB)"
    exec {lfd}>&-; return 0
  fi
  lst=$discard.list
  # the least recently used first, those used within ARBACE_GOCACHE_KEEP_MIN minutes never, until the cache holds its cap
  find "$gocache" -type f ! -name "$gocache_lock" -mmin +"$keep" -printf '%T@\t%s\t%p\n' 2>"$discard" | sort -n \
    | awk -F'\t' -v t="$(( sk * 1024 ))" -v lim="$(( capk * 1024 ))" '{ if (t <= lim) exit; print $3; t -= $2 }' > "$lst"
  n=$(wc -l < "$lst")
  if [ "${ARBACE_GOCACHE_TRIM_DRY:-}" = 1 ]; then
    echo "   Go build cache: would remove $n entries ($(( sk / 1024 )) MB, its cap $(( capk / 1024 )) MB)"; rm -f "$lst"; exec {lfd}>&-; return 0
  fi
  xargs -r -d '\n' rm -f -- < "$lst"
  find "$gocache" -mindepth 1 -type d -empty -delete 2>"$discard" || true
  rm -f "$lst"
  exec {lfd}>&-
  echo "   Go build cache trimmed to its cap $(( capk / 1024 )) MB by the least recently used ($n entries): $(( sk / 1024 )) MB -> $(du -sm "$gocache" 2>"$discard" | cut -f1) MB"
}

# build_go_print_cache_trim DIR: the build's cache of printed packages (bin/build-go --print-cache, standalone
# S6) trimmed alike, of entries unused for ARBACE_GOCACHE_KEEP_MIN minutes, and its collect
# indexes (DIR/collect/, files: arbace.build.go's root-packages); queue 485: under DIR/.lock taken exclusive, and
# not at all while a build holds it (bin/build-go holds it shared): no entry a running build has read is removed
build_go_print_cache_trim() {
  local keep=${ARBACE_GOCACHE_KEEP_MIN:-90} discard=${TMPDIR:-$root/.tmp/tmp}/gocache.discard
  [ -d "$1" ] || return 0
  mkdir -p "${discard%/*}"
  (
    flock -n 9 || { echo "   the print cache $1 left alone: a build uses it (its lock $1/.lock)" >&2; exit 0; }
    find "$1" -mindepth 2 -maxdepth 2 -type d -mmin +"$keep" -exec rm -rf {} + 2>"$discard" || true
    [ -d "$1/collect" ] && find "$1/collect" -type f -mmin +"$keep" -delete 2>"$discard" || true
  ) 9>> "$1/.lock"
}
