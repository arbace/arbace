# An asm with no output evaluates its inputs (queue 885, after-tag 295)

An empty-template asm runs no instruction, so its meaning is its operands' alone (doc/c/SPEC.md §7.8, §14). ci evaluated the
operands of an asm with an output (lower-asm's C forms) and none of one without: `__asm__ ("" :: "r" (f ()))` never called f.
Since queue 885 the builder evaluates such an asm's inputs that have a side effect, in order, as gcc 15.2's gimplify_asm_expr
gimplifies them (`asm-refs!`, `effects?`); a `volatile` one alike. An `asm goto` is out of eval (§14) and refused as before.

`answers.tsv`: each program's exit status, gcc 15.2's and clang 23.1.5's at -std=gnu23 -O0 (`-`: not run yet) and ci's.
r17-asm-input-call.c is data/884/run's, run by the main host (2026-12-21, x86_64, Alpine gcc 15.2.0 and clang 23.1.5 at their
pins): 5 with both. asm-inputs-ordered.c (two inputs in order, a volatile asm, an increment outside lower-asm's grammar, an
input of no effect) is owed gcc's run (the branch author's .tmp/for-main/885/); C's semantics give 223 (`seq` 123, `n` 1).

    for f in *.c; do gcc -std=gnu23 -w -O0 $f -o d.out && ./d.out; echo "${f%.c} $?"; done

`c.judge-test/asm-input-operands` (bin/ci judge-test) builds and runs each on cirun and requires ci's column.
Arbace's own, under the EPL-1.0 (LICENSE.md: test/c/judge/).
