# The stamp of the code a run is about to load (DH3b's H1, DH2's: doc/DEFINITION-HASH-SURVEY.md §14.13), sourced by what starts
# j2g or c2j with a store of what they made: the store's key names the sources, and only what is taken before the program
# starts tells that the sources read later, for the key, are those that were loaded (arbace.build.running).
#   arbace_code_stamp PATH [DIR...]  prints the name of a new file, for ARBACE_CODE_STAMP: of each source under arbace/ of the
#                       entries of PATH (as ARBACE_PATH), and of each file of the DIRs, its ctime, its inode and its name. The
#                       ctime, which no program sets, moves with any write, rename into place or change put back since. Stamps
#                       a day old are removed
. "${BASH_SOURCE[0]%/*}/root-guard.bash" && arbace_root_guard || return 1 # queue 638: refuses a $root that is not the checkout

arbace_code_stamp() {
  local path=$1 t=${TMPDIR:-$root/.tmp/tmp} f e d; shift
  local -a es
  mkdir -p "$t"
  find "$t" -maxdepth 1 -type f -name 'code-stamp.*' -mmin +1440 -delete 2> /dev/null || true
  f=$(mktemp "$t/code-stamp.XXXXXX") || return 1
  IFS=: read -ra es <<< "$path"
  { echo "arbace-code-stamp 1"
    for e in ${es[@]+"${es[@]}"}; do [ ! -d "$e/arbace" ] || find -L "$e/arbace" -type f -name '*.ae' -printf '%C@ %i\t%p\n'; done
    for d in "$@"; do [ ! -d "$d" ] || find -L "$d" -maxdepth 1 -type f -printf '%C@ %i\t%p\n'; done
  } > "$f" || return 1
  echo "$f"
}
