# arbace_work_clear TOOL DIR: a check's work directory emptied for a new run, the guard every script whose --work names any
# directory clears it by (2026-12-13: a check run from the main checkout with --work .tmp/c1 removed the C crop's fetched tarballs;
# 2026-12-17, the user's ruling: guard every --work). DIR must be absent, empty, marked by an earlier run's .TOOL-work, hold one
# of TOOL's files of the time before the mark, or lie under one of TOOL's own places; any other is refused (status 2, one line
# naming TOOL), not removed. Cleared, DIR is made again and marked. TOOL's places and earlier files are data:
# bin/lib/workdir-places.txt, read at each call (ARBACE_WORK_PLACES names another, for the test's fabricated tools alone). Sourced by bin/lib/jsi/workdir.bash (jsi_work_clear: bin/jsi, bin/repr-js,
# bin/js) and bin/repr-asm (--arch arm64 object-roundtrip); test/gate/workdir-test.bash its control.

. "${BASH_SOURCE[0]%/*}/root-guard.bash" && arbace_root_guard || return 1 # queue 638: refuses a $root that is not the checkout

arbace_work_clear() {
  local tool=$1 d=$2 t k p ok=
  if [ -d "$d" ] && [ -n "$(ls -A "$d")" ] && [ ! -e "$d/.$tool-work" ]; then
    while read -r t k p _; do
      case $t in ''|'#'*) continue ;; esac
      [ "$t" = "$tool" ] || continue
      case $k in
        own) [ "${d#"$root/$p/"}" = "$d" ] || ok=1 ;;
        earlier) [ ! -e "$d/$p" ] || ok=1 ;;
      esac
    done < "${ARBACE_WORK_PLACES:-$root/bin/lib/workdir-places.txt}"
    [ -n "$ok" ] || { echo "$tool: $d is not a check's work directory (no .$tool-work in it): not cleared; name another --work" >&2; return 2; }
  fi
  rm -rf "$d" && mkdir -p "$d" && : > "$d/.$tool-work"
}
