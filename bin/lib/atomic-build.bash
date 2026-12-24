# An executable built whole into its place (flat-build-atomic-1224; built as recommended, not ruled by the user). Sourced; needs $root.
# Go's `go build -o OUT` moves its link onto OUT by a rename when its work directory ($GOTMPDIR, else $TMPDIR) is on OUT's
# filesystem, else unlinks OUT and writes it afresh under that name (cmd/go/internal/work/shell.go, moveOrCopyFile and CopyFile):
# a run holding the old file keeps it either way, but in the second a reader opening OUT mid-copy reads half a file, and a builder's
# own check that fails after go build is past the old file. Here the build goes to a name of its own beside OUT and replaces OUT by
# one rename, the old file left in place until then: a new reader sees the old file or the new one, never a part.
#
#   ab_lock LOCK [WHO]          the builder's lock, exclusive, on a descriptor the shell keeps (AB_FD): a second builder waits for
#                               the first (then finds its build fresh by its own key); at most AB_LOCK_WAIT seconds (default 3600),
#                               then fails by name. Taken once a shell (a second call is no wait).
#   ab_read LOCK WHO CMD ARGS   CMD run under a reader's lock on LOCK, shared with other readers, never beside the builder, in a
#                               subshell, so the lock ends with CMD (a reader that went on to call the builder would otherwise wait
#                               on itself); at most AB_READ_WAIT seconds for the lock (default 1800: longer than a cold build under
#                               load), then fails naming LOCK. A reader whose parent holds LOCK exclusively would wait for its
#                               parent: none may (each caller's comment says so).
#   ab_build OUT BUILD [CHECK]  runs the function BUILD with a private name beside OUT (OUT.new.PID) as its one argument, its output
#                               there; then the function CHECK when given (the builder's key asked again, say); when both pass, the
#                               private file replaces OUT by one rename (mv -f), else it is removed and OUT stays as it was. Status
#                               BUILD's or CHECK's. Call it under ab_lock: it first removes the private files of builds whose
#                               process is gone. A builder removes its key file before ab_build and writes it after: a crash between
#                               them leaves no key over another build's executable.
#   ab_sweep OUT                OUT.new.PID removed for each PID whose process is gone (a build killed; PID all digits, a process
#                               that exists but may not be signalled alive), and any NAME.new.PID beside
#                               OUT a day old whose process is gone (a killed build of another key): for a builder that names
#                               its private file itself
# AB_MUTANT, the control's mutants (test/gate/atomic-build-test.bash): in-place, BUILD given OUT itself; no-lock, ab_lock takes
# no lock.
. "${BASH_SOURCE[0]%/*}/root-guard.bash" && arbace_root_guard || return 1
ab_lock() {
  local who=${2:-${0##*/}}
  [ -z "${AB_FD:-}" ] || return 0
  mkdir -p "$(dirname "$1")" && exec {AB_FD}>>"$1" || { echo "$who: no lock file $1" >&2; return 1; }
  [ "${AB_MUTANT:-}" != no-lock ] || return 0
  timeout "${AB_LOCK_WAIT:-3600}" flock "$AB_FD" ||
    { echo "$who: the build's lock $1 not taken in ${AB_LOCK_WAIT:-3600} s (another build holds it: AB_LOCK_WAIT)" >&2; exec {AB_FD}>&-; AB_FD=; return 1; }
}
ab_read() {
  local lock=$1 who=$2; shift 2
  ( mkdir -p "$(dirname "$lock")" && exec {fd}>>"$lock" || { echo "$who: no lock file $lock" >&2; exit 1; }
    timeout "${AB_READ_WAIT:-1800}" flock -s "$fd" ||
      { echo "$who: $lock held by a builder for more than ${AB_READ_WAIT:-1800} s, not read (AB_READ_WAIT)" >&2; exit 1; }
    "$@" )
}
ab_build() {
  local ab_o=$1 ab_b=$2 ab_c=${3:-} ab_n ab_s
  ab_n=$ab_o.new.$BASHPID
  [ "${AB_MUTANT:-}" != in-place ] || ab_n=$ab_o
  ab_sweep "$ab_o"
  rm -f "$ab_n"
  "$ab_b" "$ab_n"; ab_s=$?
  [ $ab_s != 0 ] || [ -z "$ab_c" ] || { "$ab_c"; ab_s=$?; }
  if [ "$ab_n" = "$ab_o" ]; then [ $ab_s = 0 ] || rm -f "$ab_o"; return $ab_s; fi
  if [ $ab_s = 0 ] && [ -f "$ab_n" ]; then mv -f "$ab_n" "$ab_o" || { rm -f "$ab_n"; return 1; }
  else rm -f "$ab_n"; [ $ab_s != 0 ] || ab_s=1; fi
  return $ab_s
}
ab_sweep() {
  local ab_f ab_p
  { for ab_f in "$1".new.*; do echo "$ab_f"; done; find "${1%/*}" -maxdepth 1 -name '*.new.[0-9]*' -mmin +1440 2>/dev/null; } |
    while IFS= read -r ab_f; do
      ab_p=${ab_f##*.}
      [[ $ab_p =~ ^[0-9]+$ ]] && [ -e "$ab_f" ] && ! ab_alive "$ab_p" && rm -f "$ab_f"
    done; return 0
}
# ab_alive PID: the process exists, one this shell may not signal (EPERM) too
ab_alive() { kill -0 "$1" 2>/dev/null || kill -0 "$1" 2>&1 | grep -qi 'not permitted'; }
