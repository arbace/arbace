# The store of j2g's translated classes (DH3b: doc/go/J2G-SPEC.md §4.1, "The classes kept"; arbace.j2g.store keeps and checks its
# entries), sourced by bin/j2g:
#   j2g_classes_dir       prints the directory ARBACE_J2G_CLASSES asks for: nothing when it is unset, empty or 0 (no store, the
#                         default until the whole program's proof); 1: the main checkout's .tmp/j2g-classes, shared by its
#                         worktrees; else a path
#   j2g_classes_trim DIR  removes the entries least recently used until DIR holds ARBACE_J2G_CLASSES_MAX_GIB at most (default 3,
#                         as test/gate/caches.edn's row), and the unfinished files a stopped run left a day ago, as
#                         c2j_units_trim does, the layout being the same
. "${BASH_SOURCE[0]%/*}/root-guard.bash" && arbace_root_guard || return 1 # queue 638: refuses a $root that is not the checkout
. "$root/bin/lib/c2j-units.bash"

j2g_classes_dir() {
  case ${ARBACE_J2G_CLASSES:-0} in
    0) ;;
    1) echo "$(arbace_main_checkout "$root")/.tmp/j2g-classes" ;;
    /*) echo "$ARBACE_J2G_CLASSES" ;;
    *) echo "$PWD/$ARBACE_J2G_CLASSES" ;;
  esac
}

j2g_classes_trim() {
  c2j_units_trim "${1:-}" "${ARBACE_J2G_CLASSES_MAX_KIB:-$(( ${ARBACE_J2G_CLASSES_MAX_GIB:-3} * 1048576 ))}" "j2g's classes"
}
