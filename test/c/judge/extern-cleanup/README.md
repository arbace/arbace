# A block's `extern` declaration with cleanup (queue 880, item 272)

ci follows gcc, C's reference (test/c/ref-gcc15.edn): gcc 15.2 runs the handler, with the object's address, when no definition
of the object, a tentative one included, precedes the block's declaration in the unit; clang 23.1.5 never runs it.
`answers.tsv` holds each program's exit status under both, the main host's runs of 2026-12-20 (x86_64, Alpine gcc 15.2.0 and
clang 23.1.5, -std=gnu23 -O0, linked and run; gcc gave no warning):

    for f in *.c; do gcc -std=gnu23 -O0 $f -o c.out && ./c.out; echo "$f $?"; done

c1 a later definition; c2 one before; c3 a tentative definition before, the definition later; c4 a declaration before, the
definition later; c5 a block before the definition and one after (a*10 + n: 55 when only the first runs); c6 the value changed
in the block; c7 a tentative definition only, after. extern-cleanup.c is queue 879's program (data/879/for-gcc), g-extern-local.c
870's program g. `c.judge-test/extern-cleanup` (bin/ci judge-test) runs each on ci and requires gcc's status.
Arbace's own, under the EPL-1.0 (LICENSE.md: test/c/judge/).
