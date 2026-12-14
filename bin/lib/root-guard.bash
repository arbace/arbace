# The guard of $root (queue 638, the user's ruling of 2026-12-10, "Add the guard"): every library of bin/lib/ that writes
# under $root/ refuses to load unless $root names the checkout, so that a library sourced by hand with $root unset, empty
# or relative never writes $root/.tmp/... as /.tmp/... or under the working directory (four times in the week of
# 2026-12-06: repr-go-host.bash's copy of the executable, host.bash's and gocache.bash's error files, a java-check work
# directory, all under /.tmp/). $root is never derived here: a caller sets it (bin/*: root=$(cd "$(dirname "$0")/.." && pwd)).
# Sourced at the top of each library by a path relative to the library itself, so that it loads whatever $root holds:
#
#   . "${BASH_SOURCE[0]%/*}/root-guard.bash" && arbace_root_guard || return 1
#
#   arbace_root_guard [WHO]  status 0 when $root is an absolute path, not /, whose bin/lib is a directory and that holds
#                            the checkout: $root/.git present (a checkout, a linked worktree, the clean run's clone), or
#                            $root/VERSION a file (a git archive of it, which bin/lib/version.bash reads: abuild's src/);
#                            else one line on stderr naming the library that refused (WHO, default the caller's file)
#                            and status 1
arbace_root_guard() {
  local who=${1:-${BASH_SOURCE[1]:-bin/lib}} why=
  case ${root-} in
    '') why="\$root is ${root+empty}${root-unset}" ;;
    /*) if [ "$root" -ef / ]; then why="\$root is / ($root)"
        elif [ ! -d "$root/bin/lib" ]; then why="\$root ($root) has no bin/lib"
        elif [ ! -e "$root/.git" ] && [ ! -f "$root/VERSION" ]; then why="\$root ($root) is not a checkout (no .git, no VERSION)"
        fi ;;
    *) why="\$root ($root) is not absolute" ;;
  esac
  [ -z "$why" ] && return 0
  echo "${who##*/bin/lib/}: refused: $why; set root to the checkout's absolute path before sourcing it" >&2
  return 1
}

#   arbace_work_dir NAME PATH  prints PATH, a script's work directory (NAME the variable that may name it, for the message),
#                            made absolute: a relative PATH against $PWD, where the script stands as it takes it, so that a
#                            later cd does not move it; refused (one line on stderr, status 1) when empty, / or under /.tmp,
#                            what $root/.tmp/... becomes with $root unset (a work directory of 12-09 under /.tmp)
arbace_work_dir() {
  local p=${2-}
  case $p in '') echo "$1: an empty work directory; refused" >&2; return 1 ;; /*) ;; *) p=$PWD/$p ;; esac
  case $p in /.tmp|/.tmp/*|//.tmp|//.tmp/*) echo "$1: the work directory $p lies under /.tmp (\$root/.tmp/... with \$root unset?); refused" >&2; return 1 ;; esac
  if [ "$p" -ef / ]; then echo "$1: the work directory is / ($p); refused" >&2; return 1; fi
  printf '%s\n' "$p"
}
