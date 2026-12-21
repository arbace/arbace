# 884's programs run, and the shapes beside C's link's rules (queue 885)

Queue 884 (data/884/run) wrote nineteen programs for the shapes beside C's link's rules, and the main host ran them with gcc 15.2
and clang 23 (data/884/answers-amd64.txt, 2026-12-21, x86_64, Alpine gcc 15.2.0 and clang 23.1.5 at their pins):

    for f in r*.c; do b=${f%.c}; if gcc -std=gnu23 -w -O0 $f -o d.out 2>e.txt; then ./d.out; echo "$b status $?"; else echo "$b error: $(grep -m1 -E 'error|undefined reference' e.txt)"; fi; done

and the same with `clang`. Queue 885 makes ci follow gcc's answer on each: r12 (`roundeven` declared by its plain name and
called on a constant: folded as the builtin, 2), r17 (an asm with no output evaluates its input, 5: test/c/judge/asm-inputs/)
and r19 (an object only declared and read: the link refuses `ug`). The other sixteen were gcc's already.

The rest are queue 885's, beside those rules; gcc's answers are owed (the branch author's .tmp/for-main/885/, the same command
with each row's `-std`), `-` until then:

- y-shapes-run.c: 884's y01 to y09, y15 and y19 (test/c/judge/dead-code/) as statements of one program that defines neither
  `und` nor `ug`: gcc drops every reference to them, so it links; `side ()` is called twice all the same (status 2).
- r12 and roundeven-plain-spellings.c at -std=c17: the plain names are no builtins before C23 in ISO C (builtins.def's
  DEF_C23_BUILTIN), so musl's missing roundeven refuses the link; at gnu23 the three spellings fold (4 + 20 - 200 + 400 = 224).
  roundeven-plain-defined.c: the unit's definition is the function called (12); roundeven-plain-volatile.c: not a constant, the
  library's function called, which musl lacks.
- obj-*.c, C's link's object rule (doc/c/SPEC.md §7.8): an undefined object referenced from what gcc -O0 keeps refuses the link
  (obj-array-unknown, an `extern int ug[]`; obj-initializer, a file-scope `&ug`; obj-static-fn, an uncalled static function's
  read, gcc -O0 emitting it); a weak one does not (obj-weak, obj-block-weak: address 0), nor a tentative definition
  (obj-tentative), a definition after the use (obj-defined-later, obj-array-defined), a reference gcc drops (obj-dead,
  obj-addr-cond: `!&ug` folded false; obj-statements: `ug; (void) ug; &ug;`, neither built nor run), an uncalled static inline
  function's (obj-static-inline), or musl's objects (obj-libc: errno, environ, stdin, stdout, optind).

`answers.tsv`: each program, its `-std`, gcc's answer, clang's and ci's: `status N` (the exit status), `link NAMES` (the link
refuses the names), `error` (the compiler's error; ci's checker refuses r14 as gcc does). clang's is recorded, never followed: it
differs from gcc's on twelve of 884's nineteen (doc/c/SPEC.md §7.8).

`c.judge-test/link-884-run` (bin/ci judge-test) reads each, links it with musl under its id (arbace.c.runtime/check-unresolved),
runs it on cirun, and requires ci's column, and gcc's wherever gcc answered.
Arbace's own, under the EPL-1.0 (LICENSE.md: test/c/judge/), but the r's, queue 884's (data/884/run), Arbace's own as well.
