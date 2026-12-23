# TMPDIR for the scripts of bin/: when unset, the repository's .tmp/tmp (gitignored), so that
# Arbace's error reports (arbace-*.edn, written to $TMPDIR, else /tmp) and mktemp's files stay in the
# checkout (the user, 2026-10-21). Sourced by every script of bin/ right after it sets $root.
. "${BASH_SOURCE[0]%/*}/root-guard.bash" && arbace_root_guard || return 1 # queue 638: refuses a $root that is not the checkout
if [ -z "${TMPDIR:-}" ]; then
  export TMPDIR=$root/.tmp/tmp
fi
# A TMPDIR given is absolute and either inside the checkout (made when missing) or a directory that exists (leftovers-1222 row 43
# and its review: a caller's "$X/.tmp/tmp" with X empty made /.tmp/tmp, and every pin library wrote its errors there). Anything
# else, / included, is refused with one line and nothing made; a script ends there (status 2), an interactive shell returns 2.
arbace_tmpdir_why=
case $TMPDIR in
  /*) if [ "$TMPDIR" -ef / ]; then arbace_tmpdir_why="it is /"
      elif [ -e "$TMPDIR" ] && [ ! -d "$TMPDIR" ]; then arbace_tmpdir_why="it is not a directory"
      elif [ ! -d "$TMPDIR" ]; then
        case "$TMPDIR/" in
          */../*|*/./*) arbace_tmpdir_why="it does not exist and names . or .." ;;
          "$root"/*) ;;
          *) arbace_tmpdir_why="it does not exist and lies outside the checkout $root" ;;
        esac
      fi ;;
  *) arbace_tmpdir_why="it is not absolute" ;;
esac
if [ -n "$arbace_tmpdir_why" ]; then
  echo "tmpdir.bash: TMPDIR=$TMPDIR refused: $arbace_tmpdir_why (an absolute directory that exists, or one inside the checkout)" >&2
  unset arbace_tmpdir_why
  case $- in *i*) return 2 ;; *) exit 2 ;; esac
fi
unset arbace_tmpdir_why
mkdir -p "$TMPDIR"
