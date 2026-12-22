# arbace_work_clear TOOL DIR: a check's work directory emptied for a new run, the guard every script whose --work names any
# directory clears it by (2026-12-13: a check run from the main checkout with --work .tmp/c1 removed the C crop's fetched tarballs;
# 2026-12-17, the user's ruling: guard every --work). DIR must be absent, empty, marked by an earlier run's .TOOL-work, or lie
# under one of TOOL's own places, as it resolves (arbace_work_resolve); any other is refused (status 2, one line naming TOOL), not
# removed (no file a run leaves makes a directory TOOL's: REVIEW-tools-1217 W2). Cleared, DIR is made again and marked. The places
# are data: bin/lib/workdir-places.txt, read at each call (ARBACE_WORK_PLACES names another, for the test's fabricated tools
# alone). Sourced by bin/lib/jsi/workdir.bash (jsi_work_clear: bin/jsi, bin/repr-js, bin/js) and bin/repr-asm (--arch arm64
# object-roundtrip); test/gate/workdir-test.bash its control.

. "${BASH_SOURCE[0]%/*}/root-guard.bash" && arbace_root_guard || return 1 # queue 638: refuses a $root that is not the checkout

# arbace_work_resolve TOOL DIR: DIR resolved (realpath -m), printed, when TOOL may clear it, else refused (status 2, one line
# naming TOOL). DIR is judged where it resolves, never by its text (REVIEW-tools-1217 W1: a `..`, a trailing slash or a symbolic
# link got a DIR past an own place's text): refused are an empty DIR, a DIR whose last component is a symbolic link, one that is
# not a directory, and an own place itself; a DIR resolving strictly under one of TOOL's own places is TOOL's whatever it holds.
arbace_work_resolve() {
  local tool=$1 d=$2 r rp t k p ok=
  [ -n "$d" ] || { echo "$tool: an empty --work: not cleared" >&2; return 2; }
  while [ "$d" != / ] && [ "${d%/}" != "$d" ]; do d=${d%/}; done
  [ ! -L "$d" ] || { echo "$tool: $d is a symbolic link: not cleared; name a directory itself" >&2; return 2; }
  r=$(realpath -m -- "$d") || { echo "$tool: $d does not resolve: not cleared" >&2; return 2; }
  [ ! -e "$r" ] || [ -d "$r" ] || { echo "$tool: $d is not a directory: not cleared" >&2; return 2; }
  while read -r t k p _; do
    case $t in ''|'#'*) continue ;; esac
    [ "$t" = "$tool" ] || continue
    case $k in
      own) rp=$(realpath -m -- "$root/$p")
           [ "$r" != "$rp" ] || { echo "$tool: $d is $p itself, the place of its checks' work: not cleared; name a directory under it" >&2; return 2; }
           [ "${r#"$rp/"}" = "$r" ] || ok=1 ;;
    esac
  done < "${ARBACE_WORK_PLACES:-$root/bin/lib/workdir-places.txt}"
  if [ -z "$ok" ] && [ -d "$r" ] && [ -n "$(ls -A "$r")" ] && [ ! -e "$r/.$tool-work" ]; then
    echo "$tool: $d is not a check's work directory (no .$tool-work in it): not cleared; name another --work" >&2; return 2
  fi
  printf '%s\n' "$r"
}

arbace_work_clear() {
  local tool=$1 r
  r=$(arbace_work_resolve "$tool" "$2") || return 2
  rm -rf "$r" && mkdir -p "$r" && : > "$r/.$tool-work"
}

# arbace_work_take TOOL DIR: the same guard for a check that keeps part of its work between runs (a cache at its key) and clears
# only its own parts itself: DIR refused as by arbace_work_clear, else made and marked, nothing removed (jsi bun check --aot keeps
# WORK/trace: REVIEW-tools-1217 W3)
arbace_work_take() {
  local tool=$1 r
  r=$(arbace_work_resolve "$tool" "$2") || return 2
  mkdir -p "$r" && : > "$r/.$tool-work"
}
