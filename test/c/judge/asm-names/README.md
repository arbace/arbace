# An asm's operands are expressions (item 340's C side)

gcc parses each operand of an asm, output or input, as an expression (c-parser.cc's c_parser_asm_operands), whatever the
template, so a name no declaration in scope declares is an error: main's gcc 15.2 refuses data/865f's n1-shim.c, K3-S6's C
shim, with `'gobj' undeclared (first use in this function)` (`asm goto ("jmp %l[y]" : : "r" (v), "r" (gobj) : : y)`). ci's
checker checked the operands of an empty template alone (queue 884, after-tag 252) and accepted it. Since item 340 it checks
every asm's operands as any expression (`asm-operand-exprs!`, doc/c/SPEC.md §7.9), a file-scope asm's too, and an `asm goto`'s
labels are gotos (gcc's lookup_label_for_goto: a jump into the scope of a variably modified identifier is an error).

`answers.tsv`: each program read and checked at -std=gnu23 -w, ci's answer (`ok`, or `error LINE: MESSAGE`, the checker's first
error), and gcc 15.2's where the main host ran it (`-`: not asked yet). n1-shim.c is data/865f/gcc/n1-shim.c, byte for byte; gcc's
answer is main's (2026-12-21 13:30 UTC, x86_64, gcc 15.2.0 at its pin):

    gcc -std=gnu23 -w -c n1-shim.c -o s.o

The other five are the VM's own; their gcc answers are owed (expected: each error as ci's, `nfile`'s as "undeclared here (not in
a function)", and `declared.c` compiles). `c.judge-test/asm-operand-names` (bin/ci judge-test) requires ci's column, and where
gcc answered, gcc's line and a message that begins with ci's.
Arbace's own, under the EPL-1.0 (LICENSE.md: test/c/judge/), but n1-shim.c, printed by repr/c from K3-S6's shim (Arbace's own too).
