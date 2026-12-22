# The store of c2j's units (DH2: doc/go/BUILD.md, "c2j's units kept by their keys"; arbace.c2j.units keeps and checks its
# entries), sourced by bin/lib/program.bash:
#   c2j_units_dir     prints the directory ARBACE_C2J_UNITS asks for: nothing when it is unset, empty or 0 (no store, the default
#                     until the whole tree's proof); 1: the main checkout's .tmp/c2j-units, shared by its worktrees; else a path
#   c2j_units_trim DIR  removes the entries least recently used (their mtime, which a use refreshes, to the hour) until DIR
#                     holds ARBACE_C2J_UNITS_MAX_GIB at most (default 2, as test/gate/caches.edn's row, which bin/gate --prune
#                     reads), and the unfinished files (new-*.tmp) a stopped build left a day ago. An entry is one file, read
#                     whole and renamed into place whole, so a build beside it finds an entry or none: no lock
#                     (with KIB and NAME after DIR: another store's of the same layout, bin/lib/j2g-classes.bash)
. "${BASH_SOURCE[0]%/*}/root-guard.bash" && arbace_root_guard || return 1 # queue 638: refuses a $root that is not the checkout
. "$root/bin/lib/gate-cache.bash"

c2j_units_dir() {
  case ${ARBACE_C2J_UNITS:-0} in
    0) ;;
    1) echo "$(arbace_main_checkout "$root")/.tmp/c2j-units" ;;
    /*) echo "$ARBACE_C2J_UNITS" ;;
    *) echo "$PWD/$ARBACE_C2J_UNITS" ;;
  esac
}

c2j_units_trim() {
  local lst cap=$(( ${2:-${ARBACE_C2J_UNITS_MAX_KIB:-$(( ${ARBACE_C2J_UNITS_MAX_GIB:-2} * 1048576 ))}} * 1024 )) n name="c2j's units"
  name=${3:-$name}
  [ -n "${1:-}" ] && [ -d "$1" ] || return 0
  mkdir -p "$root/.tmp/tmp"
  lst=$(mktemp "$root/.tmp/tmp/c2j-units.XXXXXX") || return 1
  # (a file another build's trim removes meanwhile: find's complaint, no matter)
  find "$1" -mindepth 2 -maxdepth 2 -type f -name 'new-*.tmp' -mmin +1440 -print > "$lst" 2> "$lst.err"
  find "$1" -mindepth 2 -maxdepth 2 -type f ! -name '*.tmp' -printf '%T@\t%s\t%p\n' 2>> "$lst.err" | sort -rn \
    | awk -F'\t' -v cap="$cap" '{ t += $2; if (t > cap) print $3 }' >> "$lst"
  n=$(wc -l < "$lst")
  xargs -r -d '\n' rm -f -- < "$lst"
  rm -f "$lst" "$lst.err"
  [ "$n" = 0 ] || echo "   $name: $n entries least recently used removed from $1 (at most $(( cap >> 20 )) MiB)"
}
