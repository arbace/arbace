/* ci-run verdict: exit 0. Jumps out of GNU statement expressions, each taken and not taken (queue 680: ci ran a
   statement expression's body as a statement and dropped its result, so a return, break, continue or goto taken inside
   one was lost and the expression went on with its slot's stale value: 1 + ({ if (n < 0) return -100; n * 2; }) gave 1
   for n = -1). GNU C allows a jump out of a statement expression and refuses one into it (gcc's "jump into statement
   expression", "switch jumps into statement expression"); the expression is left at once, its operands not yet
   evaluated never are, and the jump goes where the same statement would go at the statement holding the expression.
   A break or continue in a loop's controlling expressions (while's and do's condition, for's condition and step) or in
   switch's belongs to the statement around the loop or switch: gcc's parser reads them before it enters the loop
   (c-parser.cc's c_parser_while_statement, c_parser_do_statement, c_parser_for_statement, c_parser_switch_statement
   set in_statement after them). The expected values were derived by hand from those rules; the pinned RISC-V gcc 16.2.0
   folds 70 of the 75 rows' expressions at -O2 (-std=gnu23 -march=rv64gc -mabi=lp64d -S, each row a function returning
   it) to the same constants; the other five (goto *p's two, the 100000 turns of "argument continue many", the setjmp
   function's two) stay code. A case or goto into a statement expression is an error, not a row: ci's checker gives
   gcc's. Checks itself; a difference returns 1. */
#include <setjmp.h>
#include <stdio.h>

static int fails;
static void row(const char *n, long long got, long long want) {
  printf("%-32s %lld\n", n, got);
  if (got != want) { printf("  expected %lld\n", want); fails++; }
}
#define R(n, e, w) row(n, (long long)(e), w)

struct S { int a, b; };
static int add3(int a, int b, int c) { return a + b + c; }

/* return: from an operand, an initializer, return's operand, a condition, && and ?: */
static int ret_op(int n) { return 1 + ({ if (n < 0) return -100; n * 2; }); }
static int ret_init(int n) { int x = ({ if (n < 0) return -100; n * 2; }); return x + 1; }
static int ret_ret(int n) { return ({ if (n) return 5; 3; }) + 1; }
static int ret_if(int n) { if (({ if (n == 1) return 77; n > 2; })) return 1; return 0; }
static int ret_and(int n) { return (n > 0 && ({ if (n == 5) return -5; 1; })) + 20; }
static int ret_cond(int n) { return n ? ({ if (n < 0) return -6; n * 4; }) : 9; }
/* the value's kinds: floating, wide (long double, __int128), void, aggregate */
static double ret_f(double x) { return 0.5 + ({ if (x < 0) return -1.5; x * 2; }); }
static long double ret_ld(int n) { return 1 + ({ if (n < 0) return -2.5L; (long double)n / 2; }); }
static __int128 ret_i128(int n) { return ((__int128)1 << 70) + ({ if (n < 0) return -3; (__int128)n; }); }
static int ret_void(int n) { int v = 1; ({ if (n) return 3; v = 9; (void)0; }); return v; }
static int ret_m(int n) { struct S s = ({ struct S t = {n, 2}; if (n < 0) return -7; t; }); return s.a + s.b; }
/* break and continue out of a loop's body, a switch's */
static int cont_body(int n) { int t = 0; for (int i = 0; i < n; i++) t += ({ int v = i; if (v == 2) continue; v; }); return t; }
static int brk_body(int n) { int t = 0; for (int i = 0; i < n; i++) t += ({ if (i == 3) break; i * 10; }); return t; }
static int brk_switch(int k, int n) { int t = 1; switch (k) { case 1: t = ({ if (n) break; 7; }); t += 100; break; default: t = 50; } return t; }
static long double cont_ld(int n) { long double s = 0; for (int i = 0; i < n; i++) s += ({ if (i % 2) continue; (long double)i; }); return s; }
static double cont_f(int n) { double s = 0; int i = 0; while (i < n) { i++; s += ({ if (i == 2) continue; i * 0.5; }); } return s; }
/* goto: forward, backward, computed */
static int goto_fwd(int n) { int t = 0; for (int i = 0; i < n; i++) { t += ({ if (i == 3) goto out; i; }); } return t; out: return -t; }
static int goto_back(int n) { int i = 0, t = 0; again: t += ({ i++; if (i < n) goto again; i * 10; }); return t; }
static int goto_ptr(int n) { void *p = &&out; int t = ({ if (n) goto *p; 5; }); return t; out: return -9; }
/* nested statement expressions */
static int nest(int n) { return 10 + ({ int a = ({ if (n == 1) return -1; n; }); if (n == 2) return -2; a * 3; }); }
static int nest_loop(int n) { return ({ int s = 0; for (int i = 0; i < n; i++) s += ({ if (i == 4) break; i; }); s; }) * 2; }
static int nest_cont(int n) { int t = 0; for (int i = 0; i < n; i++) t += ({ int a = ({ if (i & 1) continue; i; }); a * 10; }); return t; }
/* jumps that stay inside the expression */
static int inside(int n) { return ({ int s = 0; for (;;) { if (s > n) break; s++; } int k = 0; l: k++; if (k < 3) goto l; s * 10 + k; }); }
/* a loop's controlling expressions: the jump belongs to the statement around the loop */
static int while_brk(int n) { int t = 0; for (int j = 0; j < 3; j++) { int i = 0; while (({ if (i == n) break; i < 5; })) { t += 1; i++; } t += 100; } return t; }
static int while_cont(int n) { int t = 0; for (int j = 0; j < 3; j++) { int i = 0; while (({ if (i == n) continue; i < 5; })) { t += 1; i++; } t += 100; } return t; }
static int for_brk(int n) { int t = 0; for (int j = 0; j < 3; j++) { for (int i = 0; ({ if (i == n) break; i < 5; }); i++) t += 1; t += 100; } return t; }
static int step_brk(int n) { int t = 0; for (int j = 0; j < 3; j++) { for (int i = 0; i < 5; ({ if (i == n) break; i++; })) t += 1; t += 100; } return t; }
static int do_brk(int n) { int t = 0; for (int j = 0; j < 3; j++) { int i = 0; do { t += 1; i++; } while (({ if (i == n) break; i < 5; })); t += 100; } return t; }
static int do_cont(int n) { int t = 0; for (int j = 0; j < 3; j++) { int i = 0; do { t += 1; i++; } while (({ if (i == n) continue; i < 5; })); t += 100; } return t; }
static int for_ret(int n) { int t = 0; for (int i = 0; ({ if (i == n) return -t; i < 5; }); i++) t++; return t; }
static int for_goto(int n) { int t = 0; for (int i = 0; ({ if (i == n) goto out; i < 5; }); i++) t++; return t; out: return t + 1000; }
static int while_in_switch(int k, int n) { int t = 0; switch (k) { case 0: { int i = 0; while (({ if (i == n) break; i < 4; })) { t++; i++; } t += 100; } } return t; }
static int switch_brk(int n) { int t = 0; for (int j = 0; j < 3; j++) { switch (({ if (j == n) break; j; })) { case 0: t += 1; break; default: t += 10; } t += 100; } return t; }
/* a call's argument */
static int arg_ret(int n) { return add3(1, ({ if (n < 0) return -50; n; }), 100); }
static int arg_brk(int n) { int t = 0; for (int i = 0; i < n; i++) t += add3(i, ({ if (i == 2) break; 1; }), 0); return t; }
static long arg_many(int n) { long t = 0; for (int i = 0; i < n; i++) t += add3(i, ({ if (i & 1) continue; 1; }), add3(1, 1, ({ if (i == 6) continue; 1; }))); return t; }
/* in a function that calls setjmp */
static int sj_ret(int n) { jmp_buf b; if (setjmp(b)) return -1; return ({ if (n) return 40; 2; }) + 1; }

int main(void) {
  R("return operand taken", ret_op(-1), -100);
  R("return operand not taken", ret_op(4), 9);
  R("return initializer taken", ret_init(-1), -100);
  R("return initializer not taken", ret_init(3), 7);
  R("return in return taken", ret_ret(1), 5);
  R("return in return not taken", ret_ret(0), 4);
  R("return in if taken", ret_if(1), 77);
  R("return in if not taken", ret_if(3), 1);
  R("return in if not taken 0", ret_if(0), 0);
  R("return in && taken", ret_and(5), -5);
  R("return in && not taken", ret_and(3), 21);
  R("return in && skipped", ret_and(0), 20);
  R("return in ?: taken", ret_cond(-1), -6);
  R("return in ?: not taken", ret_cond(2), 8);
  R("return double taken", ret_f(-1) * 2, -3);
  R("return double not taken", ret_f(2) * 2, 9);
  R("return long double taken", ret_ld(-1) * 2, -5);
  R("return long double not taken", ret_ld(3) * 2, 5);
  R("return __int128 taken", ret_i128(-1), -3);
  R("return __int128 not taken", ret_i128(5) - ((__int128)1 << 70), 5);
  R("return void taken", ret_void(1), 3);
  R("return void not taken", ret_void(0), 9);
  R("return struct taken", ret_m(-1), -7);
  R("return struct not taken", ret_m(5), 7);
  R("continue body", cont_body(5), 8);
  R("continue body not taken", cont_body(2), 1);
  R("break body", brk_body(10), 30);
  R("break body not taken", brk_body(2), 10);
  R("break switch taken", brk_switch(1, 1), 1);
  R("break switch not taken", brk_switch(1, 0), 107);
  R("continue long double", cont_ld(5) * 2, 12);
  R("continue long double not taken", cont_ld(1) * 2, 0);
  R("continue double", cont_f(4) * 2, 8);
  R("continue double not taken", cont_f(1) * 2, 1);
  R("goto forward taken", goto_fwd(10), -3);
  R("goto forward not taken", goto_fwd(3), 3);
  R("goto backward taken", goto_back(3), 30);
  R("goto backward not taken", goto_back(1), 10);
  R("goto *p taken", goto_ptr(1), -9);
  R("goto *p not taken", goto_ptr(0), 5);
  R("nested inner taken", nest(1), -1);
  R("nested outer taken", nest(2), -2);
  R("nested not taken", nest(3), 19);
  R("nested loop break", nest_loop(10), 12);
  R("nested loop not taken", nest_loop(3), 6);
  R("nested continue", nest_cont(5), 60);
  R("nested continue not taken", nest_cont(1), 0);
  R("jumps inside", inside(4), 53);
  R("while condition break", while_brk(2), 2);
  R("while condition not taken", while_brk(9), 315);
  R("while condition continue", while_cont(2), 6);
  R("while condition continue not", while_cont(9), 315);
  R("for condition break", for_brk(2), 2);
  R("for condition not taken", for_brk(9), 315);
  R("for step break", step_brk(2), 3);
  R("for step not taken", step_brk(9), 315);
  R("do condition break", do_brk(2), 2);
  R("do condition not taken", do_brk(9), 315);
  R("do condition continue", do_cont(2), 6);
  R("do condition continue not", do_cont(9), 315);
  R("for condition return", for_ret(3), -3);
  R("for condition return not", for_ret(9), 5);
  R("for condition goto", for_goto(3), 1003);
  R("for condition goto not", for_goto(9), 5);
  R("while condition in switch", while_in_switch(0, 2), 2);
  R("while in switch not taken", while_in_switch(0, 9), 104);
  R("switch expression break", switch_brk(1), 101);
  R("switch expression not taken", switch_brk(9), 321);
  R("argument return taken", arg_ret(-1), -50);
  R("argument return not taken", arg_ret(2), 103);
  R("argument break", arg_brk(5), 3);
  R("argument break not taken", arg_brk(2), 3);
  R("argument continue many", arg_many(100000), 2500149990);
  R("setjmp function taken", sj_ret(1), 40);
  R("setjmp function not taken", sj_ret(0), 3);
  return fails ? 1 : 0;
}
