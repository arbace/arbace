/* Pending x86-64 hardware (queue 778, review 780's M1): no verdict of its own, out of ci-run's corpus (test/c/run/*.c) and
   its records until gcc 15.2's -O0 run on x86-64 is recorded (bin/ci record-ref on the main host, the oracle tier), then
   judged by that run as ci-run's programs without a verdict line are. The bits of long double's + - * / of two NaNs of
   equal significands and opposite signs, both orders: Intel's SDM vol. 1, Table 4-7, is silent on them. crt takes libgcc's
   soft-fp choice (i386 sfp-machine.h, _FP_CHOOSENAN: x's for + and *, y's for - and /), which governs soft-fp's formats,
   not the x87's arithmetic; SoftFloat's, Bochs' and QEMU's x87 models are said to take the positive NaN, and a rule by
   operand position would give a third answer. Prints each result's significand, sign and exponent; crt's output today:
     + qa,-qa c000000000001234 7fff
     + -qa,qa c000000000001234 ffff
     - qa,-qa c000000000001234 ffff
     - -qa,qa c000000000001234 7fff
     * qa,-qa c000000000001234 7fff
     * -qa,qa c000000000001234 ffff
     / qa,-qa c000000000001234 ffff
     / -qa,qa c000000000001234 7fff
   (the positive rule changes the second, third, sixth and seventh rows to 7fff). */
#include <stdio.h>
union L { long double l; struct { unsigned long long m; unsigned short se; } b; };
static long double mk(unsigned long long m, unsigned se) { union L u; u.l = 0; u.b.m = m; u.b.se = (unsigned short)se; return u.l; }
static void show(int op, const char *name, long double r) { union L u; u.l = r; printf("%c %s %016llx %04x\n", op, name, u.b.m, u.b.se); }
static long double ap(int op, long double x, long double y) {
  switch (op) { case '+': return x + y; case '-': return x - y; case '*': return x * y; default: return x / y; }
}
int main(void) {
  long double qa = mk(0xc000000000001234ull, 0x7fff), qan = mk(0xc000000000001234ull, 0xffff);
  const char *ops = "+-*/";
  for (int k = 0; k < 4; k++) {
    show(ops[k], "qa,-qa", ap(ops[k], qa, qan));
    show(ops[k], "-qa,qa", ap(ops[k], qan, qa));
  }
  return 0;
}
