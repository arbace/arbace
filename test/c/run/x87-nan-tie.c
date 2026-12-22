/* ci-run verdict: exit 0. The bits of long double's + - * / of two NaNs of equal significands and opposite signs, both
   orders (queue 778, review 780's M1; held in test/c/run/pending/ until x86-64's answer): Intel's SDM vol. 1, Table 4-7, is
   silent on them. gcc 15.2's -O0 run on x86-64 (main's host; the queue's data/x87a, tie-answers-amd64.txt, read by main's
   cr12-x87-1222) gives the positive NaN in all eight rows, significand c000000000001234 and sign-exponent 7fff, whatever the
   operation and the order; so do SoftFloat's, Bochs' and QEMU's x87 models. crt had taken libgcc's soft-fp choice (i386
   sfp-machine.h, _FP_CHOOSENAN: x's for + and *, y's for - and /), which governs soft-fp's formats (binary128), not the x87's
   arithmetic, and gave ffff in the second, third, sixth and seventh rows; queue 854's qprop (c-reconcile-1222) took the
   positive one (cr12-x87u-1222, item 454's widening). Each row prints the result's significand, sign and exponent and is
   checked; the last line counts the rows that differ, the status too. */
#include <stdio.h>
union L { long double l; struct { unsigned long long m; unsigned short se; } b; };
static long double mk(unsigned long long m, unsigned se) { union L u; u.l = 0; u.b.m = m; u.b.se = (unsigned short)se; return u.l; }
static int bad;
static void show(int op, const char *name, long double r) {
  union L u; u.l = r;
  int ok = u.b.m == 0xc000000000001234ull && u.b.se == 0x7fff;
  printf("%c %s %016llx %04x%s\n", op, name, u.b.m, u.b.se, ok ? "" : " (gcc 15.2: c000000000001234 7fff)");
  bad += !ok;
}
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
  printf("%d rows differ\n", bad);
  return bad;
}
