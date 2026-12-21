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

`clang-23-amd64.tsv`: clang 23.1.5's answers (the main host's, 2026-12-20, data/880/clang-23-amd64.tsv and the x's), at -O0 and
-O2, recorded beside gcc's and never followed: of the 92 it keeps 25 at -O0, and differs from gcc's -O0 on 23 (doc/c/SPEC.md §7.8
lists them); of the x's it keeps x01 to x04 and x09 to x12 besides x06.

`c.judge-test/dead-code-link` (bin/ci judge-test) requires C's link (arbace.c.build's kept-refs and unresolved-fns) to name
`und`, `ug` or `h` exactly where gcc's -O0 column says kept, and counts clang's column. The rule: doc/c/SPEC.md §7.8, "Dead code
and the link".
Arbace's own, under the EPL-1.0 (LICENSE.md: test/c/judge/).
