# budget_run VAR [--cd DIR] [--time FORMAT FILE] BUDGET ERR CMD...: CMD... under timeout(1)'s BUDGET, its standard input and output
# the caller's, its standard error the file ERR (-: its standard output's); VAR set to "timeout" when the budget ran out, else to
# CMD's status (a signal's 128 + N, the shell's way). --cd: CMD runs in DIR (ERR and FILE named from the caller's directory);
# --time: GNU time(1)'s -f FORMAT -o FILE around timeout, as the runners measured. Sourced; needs nothing but TMPDIR.
#
# Why one function (leftovers-1222 row 33 and its review, gate-rows-1222): a program may end with 124 itself, and timeout -v's line
# written into the program's own standard error is defeated by a last line without its newline ("partialtimeout: sending signal")
# and forged by a program that prints timeout's words. Here timeout has a standard error of its own, a file of TMPDIR removed
# after, and the program's goes to ERR through descriptor 3: only timeout's own line in timeout's own file says the time ran out.
# CMD's status is never budget_run's own, so a caller under set -e goes on (it ended there, without a word, until 2026-12-30).
# timeout signals the program's whole process group, so a grandchild that would outlive its killed parent holds no pipe open.
budget_run() {
  local _br_var=$1 _br_dir= _br_tm=() _br_b _br_err _br_to _br_st=0; shift
  [ "${1-}" = --cd ] && { _br_dir=$2; shift 2; }
  [ "${1-}" = --time ] && { _br_tm=(/usr/bin/time -f "$2" -o "$3"); shift 3; }
  _br_b=$1 _br_err=$2; shift 2
  _br_to=$(mktemp "${TMPDIR:-/tmp}/run-budget.XXXXXX") || { printf -v "$_br_var" '%s' 125; return 1; }
  if [ "$_br_err" = - ]; then
    ( [ -z "$_br_dir" ] || cd "$_br_dir" || exit 125
      exec ${_br_tm[@]+"${_br_tm[@]}"} timeout -v "$_br_b" /bin/sh -c 'exec 2>&3 3>&-; exec "$@"' budget_run "$@" ) 3>&1 2> "$_br_to" || _br_st=$?
  else
    ( [ -z "$_br_dir" ] || cd "$_br_dir" || exit 125
      exec ${_br_tm[@]+"${_br_tm[@]}"} timeout -v "$_br_b" /bin/sh -c 'exec 2>&3 3>&-; exec "$@"' budget_run "$@" ) 3> "$_br_err" 2> "$_br_to" || _br_st=$?
  fi
  if [ "$_br_st" = 124 ] && grep -q '^timeout: sending signal ' "$_br_to"; then _br_st=timeout; fi
  rm -f "$_br_to"
  printf -v "$_br_var" '%s' "$_br_st"
}
