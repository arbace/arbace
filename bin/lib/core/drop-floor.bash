# The random-program runs' floor on what their generator lost (gen-seeds-1224, doc/core/SPEC.md §56.1): a program its own reference
# refuses, or on which the references disagree, is the generator's fault, dropped and counted. It is not judged on any road, so a
# generator gone wrong would leave a run that passes on what little is left. Sourced by c-diff, cpp-diff, java-diff and llvm-diff;
# test/rust/diff/judge.py has the same floor.
#
#   drop_floor WHO DROPPED KEPT
#       A line `   FAIL WHO: ...` and status 1 when more than one in ten of the DROPPED + KEPT programs was dropped.
drop_floor() {
  [ $(($2 * 10)) -gt $(($2 + $3)) ] || return 0
  echo "   FAIL $1: $2 of $(($2 + $3)) programs dropped as the generator's: more than one in ten, the run says too little"; return 1
}
