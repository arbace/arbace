# What gcc 15.2 drops at -O0: C's link rule's table (queue 880, decision 86)

The user's ruling (2026-12-20): C's link drops the references gcc 15.2 drops at -O0, and only those. 92 programs, each with one
dead or not quite dead place holding a reference to `und` (g05 to its own static `h`, g07 and g08 to the variable `ug`) that
nothing defines. `gcc-15.2-amd64.tsv` holds gcc's answer for each, the main host's run of 2026-12-20 (x86_64, Alpine gcc 15.2.0,
the pin of tools/gcc/gcc-apks.sha256): whether the object refers to the name (`nm -u`), at -std=gnu23 -O0 (the rule), at -O2 and
at -std=gnu17 -O0 (which refuses s05, s24 and s26). The command, in this directory:

    for o in -O0 -O2; do for f in *.c; do b=${f%.c}; gcc -std=gnu23 -w $o -c $f -o /tmp/d.o 2>/dev/null && { nm -u /tmp/d.o | grep -qE ' (und|ug|h)$' && echo "$o $b kept" || echo "$o $b dropped"; } || echo "$o $b error"; done; done

e are expressions, s statements, w switch, u code after a jump or a call that does not return, g file level. 84 dropped and 8
kept at -O0; the five kept at -O2 too (e09, e28, s20, u09, u19) are live code, the controls.

x01 to x12 (queue 884; data/880/for-gcc/880-dead, the main host's run of the same command, 2026-12-20; -O0 and -O2 only, `-` in
the gnu17 column): the forms 880 left outside the table, each a reference to `und`: `side () && 0` (x01), `(side (), 0)` (x02),
`side () && 0 && und (n)` (x03), `n * 0` (x04), the address of an object the unit only declares (x05) and of a weak one (x06),
`_Exit` (x07), `_exit` (x08), a volatile object before `&& 0` (x09), `side () || 1` (x10), the address of a local (x11), `n >= n`
(x12). gcc drops every one but x06. So 95 dropped and 9 kept of the 104.

y01 to y19 (queue 884's shapes beside the rules, data/884/dead; the main host's run of 2026-12-21, the same command with
`(und|ug)` at -std=gnu23 and -std=c23, -O0 and -O2; `-` in the gnu17 column): `ug;` (y01), `(void) ug;` (y02), `&ug;` (y03), an
object only declared; `(und, 0);` (y04), `*und;` (y05), `und == 0;` (y06), `if (!und)` (y07), `side () * 0` (y08), `side () & 0`
(y09), `0 * n` (y10), `!(n <= n)` (y11), `n < n` (y12), `n > n` (y13), `_exit (0); und (1);` (y14), `!&gs.b` (y15), an asm's
operand under `if (0)` (y16), `({ und; })`'s value (y17), `({ und; 1; })` (y18), a volatile `vn * 0` (y19). gcc -O0 drops every
one but y17 at gnu23, and y14 too is kept at c23 (`_exit` no builtin there): `c23-amd64.tsv`, gcc's and clang's c23 columns. So
113 dropped and 10 kept of the 123 at gnu23. Queue 885 made ci follow gcc on y01 to y09, y15 and y19 (ci kept them, or did not ask
objects); on y08, y09 and y19 what the condition evaluates (`side`, `vn`) stays, its `und` goes.

q01 to q14 (item 433, decision 86; data/c134, byte for byte, c134's probes in their own header; the main host's run of 2026-12-22,
data/c134/answers-amd64.txt, gcc and clang at -O0 and -O2; `-` in the gnu17 column): `switch (n * 0)` (q01), `switch (n & 0)`
(q02), `switch ((n, 2))` (q03), `switch (!&gv)` (q04), `switch (__builtin_constant_p (n))` (q05), `switch (sc)` of a `const`
object (q06), `__builtin_longjmp (jb, 1); und (1);` (q07), `__builtin_return (r); und (1);` (q08), `goto *&&a;` past `b: und
(1);`, b's address taken (q09), medce-1.c's case label in an `if (0)` body (q10), c23-unreachable-1.c's `unreachable ();
und (1);` (q11), `und (1); __builtin_unreachable ();` (q12), `switch (n == n)` (q13), `switch (live (1) * 0)` (q14). gcc -O0
drops every one but q06 and q12. So 125 dropped and 12 kept of the 137 at gnu23. Item 433 made ci follow gcc on q01 to q05,
q07 to q09, q13 and q14 (ci kept them; doc/c/SPEC.md §7.8). q15 to q19 (items 433 and 434; data/c433, byte for byte,
the main host's run of 2026-12-22, gcc's and clang's answers alike at -O0 and -O2): a case label reviving an `if (0)` body
(q15) and the one item 433's folded index selects (q16), a label whose address a static initializer takes reached by an unknown
computed goto, `goto *t[0]`, beside a known one (q18), and `und (1); __builtin_longjmp (jb, 1);` (q19), each kept; and q17,
dropped: `b: und (1);` past the returns, b's address taken in a static initializer and no computed goto in the function. So 126
dropped and 16 kept of the 142. Item 433 made ci follow gcc on q17 too.

q20 to q22 (item 442, decision 86; data/c442's q01 to q03, byte for byte, the main host's run of 2026-12-22, gcc's and clang's
answers): a switch whose case label lies outside the controlling expression's own type, before promotion: `case 2` of a
`_Bool` (q20), `case 300` of an `unsigned char` (q21), `case -1` of `(unsigned char) n` (q22). gcc drops each at -O0 and -O2
(gimple.cc's preprocess_case_label_vec_for_gimple removes the label); clang 23 keeps each at -O0. So 129 dropped and 16 kept of
the 145. Item 442 made ci follow gcc (data/c442's q04 to q07, kept by both, stay probes; q07's shape is link-134's control).

`clang-23-amd64.tsv`: clang 23.1.5's answers (the main host's, 2026-12-20, data/880/clang-23-amd64.tsv and the x's), at -O0 and
-O2, recorded beside gcc's and never followed: of the 92 it keeps 25 at -O0, and differs from gcc's -O0 on 23 (doc/c/SPEC.md §7.8
lists them); of the x's it keeps x01 to x04 and x09 to x12 besides x06; of the y's y08 to y13, y17 and y19 (and y14 at c23); of the q's q01 to q03, q05, q10, q12 to q16 and q18 to q22 (q08 an error).

`c.judge-test/dead-code-link` (bin/ci judge-test) requires C's link (arbace.c.build's kept-refs and unresolved-fns, and since
queue 885 kept-obj-refs for the objects) to name `und`, `ug` or `h` exactly where gcc's -O0 column says kept, at -std=gnu23 and,
for the y's, -std=c23, and counts clang's columns. The rule: doc/c/SPEC.md §7.8, "Dead code
and the link".
Arbace's own, under the EPL-1.0 (LICENSE.md: test/c/judge/).
