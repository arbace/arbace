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

Item 387 (decision (a)): a label that a `__label__` of a block declares is seen from the functions nested in the block
(c-decl.cc's declare_label, C_DECLARED_LABEL_FLAG), and a goto or an asm goto there to it is a nonlocal goto that
lookup_label_for_goto returns at once. g1-asm-goto-nonlocal-label.c, an asm goto in GNU nested `inner` to its enclosing `outer`'s
`out` (test/core/kernel/c2r-asm-goto-escape.c's shape, K2's), and g2-asm-goto-undefined.c, item 352's case beside it, are
data/k2c's, byte for byte; main's gcc 15.2 compiles g1 and runs it at -O0 and -O2, printing `4 0`, and refuses g2, "label 'out'
used but not defined" at 4:3 (data/k2c/answers-amd64.txt, 2026-12-21 20:31 UTC, x86_64; clang 23 refuses g1, which has no nested
functions, and is not followed). ci's checker refused g1 too, "14: label 'out' used but not defined", until item 387
(`declare-labels!`, `own-gotos`). An asm goto is out of ci's eval (doc/c/SPEC.md §14), so g1's row is its check's, `ok`, and its
run is gcc's alone.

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
line; item 380: each line since, data/885t/answers-chk-lines-amd64.txt, 2026-12-21 19:04 UTC, 885v's command, ci's on each). gcc refuses an ordinary identifier that the same C block (the file, a block, or a definition's parameters and its
body's outermost block) declares already as another kind of symbol, "'SK' redeclared as different kind of symbol": an
enumerator after an object (k12, k16 at file scope), a typedef against an enumerator or an object (k13, k14, k17, k24), an
object or a function after an enumerator (k15, k18 to k21, k26), a parameter after its list's enumerator (k22), and a
parameter that the body's outermost block redeclares (k28, item 369: "'a' redeclared as different kind of symbol", not
"redefinition of parameter"); an object that a block defines again after a statement is "redefinition of 'a'" (k29, item
370); a `for` clause's object may shadow the block's enumerator (k25, ok). ci's checker accepted k12 to k17, k19, k21, k22,
k28 and k29 until this round, and refused k24 at its use ("unexpected type name 'SK'").

Items 372 to 376: k23 (data/885t/chk's, its line since item 380) and data/885u/chk's k32 to k45, byte for byte,
with main's gcc 15.2 answers (data/885u/answers-amd64.txt, 2026-12-21 18:12 UTC, the same command with each error's line).
k23, `{ typedef int SK; int SK = 2; return SK; }` (item 372): ci's reader took `SK` at `return SK` as the typedef name still
("unexpected identifier, expected primary expression") until the omit round; the object's declarator hides it (C11 6.2.1), and
the checker gives gcc's "'SK' redeclared as different kind of symbol". An object with no linkage that the same block declares
again, not both initialized, is "redeclaration of 'a' with no linkage" (k33 after a statement, line 2; k34, line 1: item 373);
an enumerator the block declares again after a statement is "redeclaration of enumerator 'A'" (k32, line 2: item 374); an
object and a function of one name in one scope are "'x' redeclared as different kind of symbol" (k39, line 2: item 375, where ci
said "conflicting types for 'x'"); a prototype's parameter named as its list's earlier enumerator is refused as a definition's
is (k36, line 1: item 376). ci accepted k32 to k34 and k36 until then. The other nine were gcc's already: k35, k37, k40 to k44
"redeclared as different kind of symbol", k45 "redefinition of 'a'", and k38 ok (a block's `extern int x;` and a file-scope
enumerator `x` after it).

Item 379 and k54: data/885v/chk's k53, k54 and k60, byte for byte, with main's gcc 15.2 answers (data/885v/answers-amd64.txt,
2026-12-21 19:04 UTC, the same command with each error's line). An object, a statement, then a function of its name in one
block, `int x; g (); int x (void);`, is "'x' redeclared as different kind of symbol" (k53, line 2), as k39's are in one scope; a
block's `extern int x (void);` against the file's `int x;` is the same error (k54, line 2), where ci said "conflicting types for
'x'"; and `int a;` at file scope, then `extern int a; int a;` in a function, is "redeclaration of 'a' with no linkage" (k60, line
2): the block's extern is merged with the file's definition, so the object follows no extern declaration. ci took k53 and k60
until item 379.

`answers.tsv`: each program read and checked at -std=gnu23 -w, ci's answer (`ok`, or `error LINE: MESSAGE`, the checker's first
error), and gcc 15.2's (`ok`, `error LINE: MESSAGE`, or `error: MESSAGE` where main's command printed the message alone).
n1-shim.c is data/865f/gcc/n1-shim.c, byte for byte; gcc's answer is main's (2026-12-21 13:30 UTC, x86_64, gcc 15.2.0 at its
pin):

    gcc -std=gnu23 -w -c n1-shim.c -o s.o

Beside n1-shim.c, k4, k9, k9b, k27, k12 to k29, k32 to k45, k53, k54, k60, g1 and g2 (above), the other six are the VM's own, data/885p's asm/ (the five of item 340's round and f3); main's gcc 15.2 answered them
(data/885p/answers-amd64.txt, 2026-12-21 14:36 UTC, the same command, the first `error: ` line kept): each error as ci's,
`nfile`'s "undeclared here (not in a function)", `declared.c` compiles, f3 "label 'missing' used but not defined". clang 23's
answers are recorded there, never followed (it refuses file-scope-undeclared with "expected ')'"). `c.judge-test/asm-operand-names`
(bin/ci judge-test) requires ci's column, and gcc's answer: `ok` for `ok`, else a message that begins with ci's, on ci's line
where gcc's gives one.
Arbace's own, under the EPL-1.0 (LICENSE.md: test/c/judge/), but n1-shim.c, printed by repr/c from K3-S6's shim (Arbace's own too).

Items 382 and 392: data/885w/run's v98 to v101, byte for byte, with main's gcc 15.2 answers (data/885w/answers-amd64.txt,
2026-12-21 20:00 UTC, run/'s command, the error alone): a case label whose value hides a side effect (`case __imag__ sidei
():`, v98; `case __imag__ (sidei () + 1i):`, v101) is "case label does not reduce to an integer constant", and a block-scope
static's initializer of the kind (`static double x = __imag__ vd;` of a volatile vd, v99; `__imag__ (vd + 1.0i)`, v100) is
"initializer element is not constant". ci took all four (17 to 20) until then. x1 and x2 are the VM's own (item 359's round
A's probes, `case __builtin_isless (d, 2.0):` and `case __builtin_isnan (d):` of a file-scope double d), whose build threw a
NullPointerException; c-common.cc's check_case_value gives them the same error, main's gcc 15.2 answers data/885b chk/'s b1 and
b2 (2026-12-21 22:33 UTC, line 1 each; the same programs byte for byte), as it does b3, `case k:` of a file-scope int (byte for
byte). b4 and b5, data/885b chk/'s too: a block-scope static's initializer that calls a function the unit defines (`static int x
= g ();`) or reads an object (`static int x = v;`, a volatile v) is "initializer element is not constant" (line 1 each), where
ci evaluated it at run time until then.

Item 382's fix-up: data/885b chk/'s b27 and b28, byte for byte, with main's gcc 15.2 answers (2026-12-21 23:29 UTC): `case k:`
of a file-scope `const int k = 3;` is "case label does not reduce to an integer constant" (line 2; a C const is no integer
constant expression; clang accepts it), and `case s.a:` of a C23 constexpr struct is accepted, the member's value given, as
gcc.dg's c23-constexpr-1.c (line 325) and gnu23-constexpr-1.c (line 15), which 85aec7e69 refused (the round's census).

Item 384: data/885w/chk's k61 to k69, byte for byte, with main's gcc 15.2 answers (data/885w/answers-amd64.txt, 2026-12-21
20:00 UTC, the chk command with each error's line). A block's `int x (void);` with no storage class against the file's `int x;`
is "'x' redeclared as different kind of symbol" (k61, line 2), as an extern one is (k54); `extern int a; int a;` in a block
with no file-scope declaration (k63, line 1) or after a file-scope `extern int a;` (k65, line 2) is "declaration of 'a' with no
linkage follows extern declaration"; and `int a;`, then `extern int a; static int a;` in a function, is "redeclaration of 'a'
with no linkage" (k64, line 2), as k60 is. ci took the four until then. k62, k66, k67 and k69 (refused) and k68 (ok), which ci
built at the last round before gcc answered, are gcc's answers too.

Item 384's probes: data/885b chk/'s b6 and b7, byte for byte, with main's gcc 15.2 answers (2026-12-21 22:33 UTC, line 1 each):
`extern int a; static int a;` in a block with no file-scope a (b6), and `extern int a; int a;` in main before the file's `int a;`
(b7), are "declaration of 'a' with no linkage follows extern declaration": no definition merged with the block's extern yet.

Item 389: data/885b chk/'s b21 to b24, byte for byte, with main's gcc 15.2 answers (2026-12-21 22:56 UTC; clang refuses nested
functions, and its messages are not followed): a label that a `__label__` declares, used only by a nested function's goto and
never defined, is "label 'out' used but not defined" at the declaration (b21, line 1: c-decl.cc's pop_scope); a label defined
twice is "duplicate label 'a'" at the second (b22, line 3: define_label); a label declared twice in one `__label__` is
"duplicate label declaration 'a'" (b23, line 2: declare_label; the reader now keeps the declaration's line); and a nested
function's definition of its enclosing function's declared label is "duplicate label 'out'" (b24, line 3: define_label finds
the other function's label, C_DECLARED_LABEL_FLAG). ci accepted the four at aeca3484d.
