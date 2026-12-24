# The run level's time budget of a program (CS216): ci_budget ID prints its seconds, 10 unless test/c/check-budget.edn
# (CI_BUDGETS: another file) lists the id, one `"ID" SECONDS` per line (the first with the map's brace). Sourced by bin/ci check and check --aot.
ci_budget() {
  local f=${CI_BUDGETS:-${root:-.}/test/c/check-budget.edn} b
  b=$(sed -n "s|^[{ ]*\"$1\" *\\([0-9][0-9]*\\).*|\\1|p" "$f" 2>/dev/null | sed -n 1p)
  echo "${b:-10}"
}
# A program's standard input (the review of b0cac56b92, F1): ci_stdin ID DEFAULT prints test/c/run/NAME.stdin for ci-run/NAME.c when
# that file is there (a row that reads its standard input as a regular file holding bytes), else DEFAULT (the empty file).
ci_stdin() {
  local n=${1#ci-run/}
  case $1 in ci-run/*.c) [ -f "${root:-.}/test/c/run/${n%.c}.stdin" ] && { echo "${root:-.}/test/c/run/${n%.c}.stdin"; return; } ;; esac
  echo "$2"
}
# ci_close: the harness's own descriptors above 2 closed (musl's forms lock, the heavy lock's slots), to be called in the subshell that
# starts a program: since crt-spawn-1224 a program has the descriptors it is started with, as on Linux. 255 is bash's own, close-on-exec.
ci_close() {
  local f n
  for f in /proc/"$BASHPID"/fd/*; do n=${f##*/}
    # the redirection inside the loop: around it bash would keep the real 2 at a number of its own, which the loop would close
    case $n in 0|1|2|255|*[!0-9]*) ;; *) { eval "exec $n>&-"; } 2>/dev/null ;; esac
  done
  return 0
}
