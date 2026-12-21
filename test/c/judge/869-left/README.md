# C's link where gcc 15.2 keeps or drops a function at -O0: after-tags 252, 253 and 273 (queue 884)

ci follows gcc, C's reference (test/c/ref-gcc15.edn; decision 86: C's link drops what gcc 15.2 drops at -O0, and only that).
869's review read these nine from gcc's source; the main host ran them (data/880/for-gcc/869-left, 2026-12-20: x86_64, Alpine gcc
15.2.0 and clang 23.1.5 at their pins), each compiled alone and linked:

    for f in *.c; do b=${f%.c}; gcc -std=gnu23 -w -O0 -c $f -o d.o && nm -u d.o | grep -E ' (nowhere|roundeven)$'; echo "$b nm=$?"; gcc -std=gnu23 -w -O0 $f -o d.out 2>&1 | grep -c 'undefined reference'; done

`answers.tsv`: the name the object leaves undefined (`-`: none) and whether the link fails, gcc's and clang's (clang's recorded,
never followed). a252: an asm operand alone names the static inline u, which calls nowhere; b252: `noinline` then
`always_inline`, gcc ignores the second and emits u; c252 the other order, u always_inline, not emitted; d273: a block-scope
`extern` declaration makes the static inline u a constructor; e253, f253, g253: `nowhere;`, `(void) nowhere;` and `&nowhere;`
as statements, which gcc drops; h253: `__builtin_roundeven (2.5)`, folded; i253: `__builtin_roundeven (d)` with the unit's own
static roundeven, which gcc's call binds to. The status column is the program's exit status where it links, from C's semantics
(gcc's runs not recorded: h253's folded 2, i253's static roundeven giving 3.5 for 2.5).

`c.judge-test/link-869-left` (bin/ci judge-test) requires C's link (arbace.c.build's kept-refs and unresolved-fns) to leave
undefined exactly gcc's name, the programs gcc links to link (without musl) and to run with the status. The rules: doc/c/SPEC.md
§7.8, "Dead code and the link".
Arbace's own, under the EPL-1.0 (LICENSE.md: test/c/judge/).
