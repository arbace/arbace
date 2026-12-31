# Nothing of ours writes to a path under /dev (2026-12-26, after a tool's `objcopy .. /dev/stdout` made the link a file of its own): binutils and a
# linker unlink an output that stands, and `mv`, `go build -o` and every write-then-rename replace whatever has its name. A tool that takes an
# output path from its command line asks here before it does anything:
#
#   . "$root/bin/lib/out-path.bash"
#   arbace_out_ok WHO PATH..               status 0 when each PATH may be written; else a line on stderr naming WHO and the path, and status 1: one
#                                          under /dev, as it is written or behind its links, or one that stands and is neither file nor directory
#   arbace_out_dir_ok WHO [--of STORE] DIR..   the same for a directory the tool removes first; refused besides: /, one the checkout lies in (the
#                                          checkout too), and one that holds a .git (but --of STORE: a linked worktree of the repository STORE)
#   `bin/seed --build -o DIR` does not ask yet: its bytes are in the line a stage 0 is kept by, so it does from the next re-seed on (out-path-test's 2a)
#   ARBACE_OUT_DEV=DIR                     DIR is refused as /dev is (test/bin/out-path-test.bash: a stand-in, no device is ever risked)
. "${BASH_SOURCE[0]%/*}/root-guard.bash" && arbace_root_guard || return 1
arbace_out_ok() {
  local who=$1 p a d t l i dev; shift
  for p; do
    [ -n "$p" ] || { echo "$who: refused: the output is an empty path" >&2; return 1; }
    a=$p; [[ $a == /* ]] || a=$PWD/$a
    for ((i = 0; i < 40; i++)); do
      # the name without `.`, `..` and `//`; then the nearest directory that stands, its links followed
      d=$(printf '%s\n' "$a" | awk -F/ '{ n = 0; for (i = 1; i <= NF; i++) { if ($i == "" || $i == ".") continue; if ($i == "..") { if (n) n--; continue } s[++n] = $i }; r = ""; for (i = 1; i <= n; i++) r = r "/" s[i]; print (r == "" ? "/" : r) }')
      t=$a; while [ ! -d "$t" ]; do t=${t%/*}; [ -n "$t" ] || t=/; done; t=$(cd -P "$t" && pwd)
      for dev in /dev ${ARBACE_OUT_DEV:+"$ARBACE_OUT_DEV"}; do
        case $d/ in "$dev"/*) t=$dev ;; esac
        case $t/ in "$dev"/*) echo "$who: refused: the output $p is under $dev" >&2; return 1 ;; esac
      done
      [ -L "$a" ] || break
      l=$(readlink "$a"); case $l in /*) a=$l ;; *) a=${a%/*}/$l ;; esac
    done
    if [ -e "$a" ] && [ ! -f "$a" ] && [ ! -d "$a" ]; then echo "$who: refused: the output $p is no file" >&2; return 1; fi
  done
}
arbace_out_dir_ok() {
  local who=$1 of= p r; shift
  if [ "${1:-}" = --of ]; then of=$2; shift 2; fi
  arbace_out_ok "$who" "$@" || return 1
  for p; do
    r=$(realpath -m -- "$p") || return 1
    [ "$r" != / ] || { echo "$who: refused: the output directory $p is /, and it is removed first" >&2; return 1; }
    case $(realpath -m -- "$root")/ in "$r"/*) echo "$who: refused: the checkout $root lies in the output directory $p, which is removed first" >&2; return 1 ;; esac
    [ -e "$r/.git" ] || [ -L "$r/.git" ] || continue
    if [ -n "$of" ] && [ -f "$r/.git" ]; then case $(head -1 "$r/.git") in "gitdir: $(realpath -m -- "$of")"/*) continue ;; esac; fi
    echo "$who: refused: the output directory $p holds a .git, and it is removed first" >&2; return 1
  done
}
