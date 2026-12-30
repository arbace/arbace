# Questions to a command's output that are asked of the whole of it (test/gate/ask-test.bash). Sourced; needs bash alone. Here among the
# core's libraries because no executable's key takes them (bin/lib/version.bash, arbace_crop_paths): a change here costs no build.
#
# WRITER | grep -q X, under pipefail, answers "no" now and then though X is there: grep leaves at its first match, the writer, still
# writing (two writes are enough), dies of SIGPIPE, and the pipe's status is 141. Behind a `!`, or in `W | grep -q BAD && bad || ok`, that
# "no" is a pass. A here-string (grep -q X <<< "$(WRITER)") cures that and brings two faults of its own: a writer that fails looks like one
# that found nothing, and a writer that wrote nothing gives one empty line, to which grep -qv X, grep -q '' and grep -c '' say yes.
#
#   out_has   GREP-ARGUMENT... -- WRITER [ARGUMENT...]     true: the writer succeeded and a line of its output matches
#   out_lacks GREP-ARGUMENT... -- WRITER [ARGUMENT...]     true: the writer succeeded and no line of its output matches
#
# WRITER runs to its end and its output is taken whole, then grep -q is asked. Status 0 true, 1 false, 3 no answer (the writer failed, grep
# refused its arguments, a wrong call), said on stderr. So both are false when there is no answer: ask for the GOOD state
# (`out_lacks -w "$name" -- nm -u unit.o || fail`), never `! out_has` or `! out_lacks`, which would make a pass of "no answer" again.
# A writer that is a pipe is a function: w() { cut -f1 "$list" | sort -u; }; out_has -xF "$id" -- w. pipefail is on in it, errexit off. A
# grep as a writer's stage has the status 1 when it selects nothing, a failure under pipefail: write `sift` there. The output is text:
# bash drops NUL bytes (it says so).
# A writer that waits for input it never gets, or never ends (yes, tail -f), is not one to take whole. The text of a variable needs none of
# this: grep -q X <<< "$x", where X cannot match the one empty line that an empty $x gives.
# In a child made by bash -c: export -f out_has out_lacks ask_whole sift.
# The first lines of a writer's output: WRITER | sed -n 1p, or 1,20p, which reads all; not head, sed 1q, grep -m1 or an awk that exits.
out_has() { ask_whole out_has "$@"; }
out_lacks() {
  local ask_ls=0; ask_whole out_lacks "$@" || ask_ls=$?
  case $ask_ls in 0) return 1 ;; 1) return 0 ;; *) return "$ask_ls" ;; esac
}
# sift GREP-ARGUMENT...: grep, nothing selected no failure
sift() { grep "$@" || [ $? = 1 ]; }
ask_whole() { # ask_whole NAME GREP-ARGUMENT... -- WRITER...: 0 a line matches, 1 none, 3 no answer
  local ask_me=$1 ask_t ask_st=0; local -a ask_g=(); shift # (names no writer has: a writer's function sees them)
  while [ $# -gt 0 ] && [ "$1" != -- ]; do ask_g+=("$1"); shift; done
  if [ $# -lt 2 ] || [ ${#ask_g[@]} = 0 ]; then echo "$ask_me: usage: $ask_me GREP-ARGUMENT... -- WRITER [ARGUMENT...]" >&2; return 3; fi
  shift
  # (the x keeps the output's last newlines, and so nothing written apart from one empty line)
  ask_t=$(set -o pipefail; ask_st=0; "$@" || ask_st=$?; printf x; exit "$ask_st") || ask_st=$?
  [ "$ask_st" = 0 ] || { echo "$ask_me: no answer: status $ask_st of the writer: $*" >&2; return 3; }
  ask_t=${ask_t%x}
  if [ -z "$ask_t" ]; then grep -q "${ask_g[@]}" < /dev/null || ask_st=$? # (no line at all: a here-string would be an empty one)
  else grep -q "${ask_g[@]}" <<< "${ask_t%$'\n'}" || ask_st=$?; fi
  [ "$ask_st" -le 1 ] || { echo "$ask_me: no answer: grep's status $ask_st: ${ask_g[*]}" >&2; return 3; }
  return "$ask_st"
}
