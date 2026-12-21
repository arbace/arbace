# An asm's operands are expressions (item 340's C side)

gcc parses each operand of an asm, output or input, as an expression (c-parser.cc's c_parser_asm_operands), whatever the
template, so a name no declaration in scope declares is an error: main's gcc 15.2 refuses data/865f's n1-shim.c, K3-S6's C
shim, with `'gobj' undeclared (first use in this function)` (`asm goto ("jmp %l[y]" : : "r" (v), "r" (gobj) : : y)`). ci's
checker checked the operands of an empty template alone (queue 884, after-tag 252) and accepted it. Since item 340 it checks
every asm's operands as any expression (`asm-operand-exprs!`, doc/c/SPEC.md §7.9), a file-scope asm's too, and an `asm goto`'s
labels are gotos (gcc's lookup_label_for_goto: a jump into the scope of a variably modified identifier is an error).

Item 352: an `asm goto`'s label that the function never defines is an error, gcc's c-decl.cc "label 'L' used but not defined"
at the label's first use (f3-asm-goto-undefined-label.c, data/885p's: `__asm__ goto ("" : : : : missing)`). ci's reader
refuses a plain `goto` to an undefined label, but read the asm goto's and its checker accepted it until item 352
(`check-jumps!`).

Item 360: an enumerator (and a tag) that a function definition's parameter list declares has the body's block scope (C11
6.2.1p4), k4-param-enum.c, data/357/gcc's byte for byte: `static int par_enum(enum { PK = 2 } k, int v) { int pl[PK] = {v};
asm goto(...); ... }`. gcc 15.2 compiles it with a warning ("anonymous enum declared inside parameter list will not be
visible outside of this definition or declaration"; ci emits no warnings) and prints 5 (data/357/answers-amd64.txt, main's,
2026-12-21 15:50 UTC). ci's checker refused it, "4: 'PK' undeclared", until item 360.

Item 367: an object that a block declares where the same block has the name as an enumerator is an error, gcc's c-decl.cc
"'SK' redeclared as different kind of symbol" (diagnose_mismatched_decls). k9-param-enum-redeclared.c, `static int f (enum {
SK = 1 } k) { int SK = 2; ... }` (the definition's parameter list's enumerator, the body's block scope since item 360), and
k9b-block-enum-redeclared.c, `int main (void) { enum { SK = 1 }; int SK = 2; return SK; }`, are data/885s/chk's, byte for
byte; main's gcc 15.2 refuses both (data/885s/answers-amd64.txt, 2026-12-21 16:31 UTC, `gcc -std=gnu23 -w -c`, the first
`error: ` line) and clang 23 too ("redefinition of 'SK' as different kind of symbol"). ci's checker accepted both until item
367. k27-block-enum-stmt-object.c is the VM's (a statement between the enumerator and the object, the same block: the
converter's second `let`), data/885t/chk's k27 byte for byte, which gcc refuses alike.

Items 367's other orders and kinds, 369, 370 and 371: data/885t/chk's k12 to k29 but k23, byte for byte, with main's gcc 15.2
answers (data/885t/answers-amd64.txt, 2026-12-21 17:09 UTC, the same command; the first `error: ` line, printed without its
line). gcc refuses an ordinary identifier that the same C block (the file, a block, or a definition's parameters and its
body's outermost block) declares already as another kind of symbol, "'SK' redeclared as different kind of symbol": an
enumerator after an object (k12, k16 at file scope), a typedef against an enumerator or an object (k13, k14, k17, k24), an
object or a function after an enumerator (k15, k18 to k21, k26), a parameter after its list's enumerator (k22), and a
parameter that the body's outermost block redeclares (k28, item 369: "'a' redeclared as different kind of symbol", not
"redefinition of parameter"); an object that a block defines again after a statement is "redefinition of 'a'" (k29, item
370); a `for` clause's object may shadow the block's enumerator (k25, ok). ci's checker accepted k12 to k17, k19, k21, k22,
k28 and k29 until this round, and refused k24 at its use ("unexpected type name 'SK'"). k23, `{ typedef int SK; int SK = 2;
return SK; }` (item 371), is no row: ci's reader refuses it before the checker sees it ("unexpected identifier, expected
primary expression" at `return SK`), while gcc's first error is the redeclaration.

`answers.tsv`: each program read and checked at -std=gnu23 -w, ci's answer (`ok`, or `error LINE: MESSAGE`, the checker's first
error), and gcc 15.2's (`ok`, `error LINE: MESSAGE`, or `error: MESSAGE` where main's command printed the message alone).
n1-shim.c is data/865f/gcc/n1-shim.c, byte for byte; gcc's answer is main's (2026-12-21 13:30 UTC, x86_64, gcc 15.2.0 at its
pin):

    gcc -std=gnu23 -w -c n1-shim.c -o s.o

Beside n1-shim.c, k4, k9, k9b, k27 and k12 to k29 (above), the other six are the VM's own, data/885p's asm/ (the five of item 340's round and f3); main's gcc 15.2 answered them
(data/885p/answers-amd64.txt, 2026-12-21 14:36 UTC, the same command, the first `error: ` line kept): each error as ci's,
`nfile`'s "undeclared here (not in a function)", `declared.c` compiles, f3 "label 'missing' used but not defined". clang 23's
answers are recorded there, never followed (it refuses file-scope-undeclared with "expected ')'"). `c.judge-test/asm-operand-names`
(bin/ci judge-test) requires ci's column, and gcc's answer: `ok` for `ok`, else a message that begins with ci's, on ci's line
where gcc's gives one.
Arbace's own, under the EPL-1.0 (LICENSE.md: test/c/judge/), but n1-shim.c, printed by repr/c from K3-S6's shim (Arbace's own too).
