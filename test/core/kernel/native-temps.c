/* amd64's six temporaries (mlir-native-1222, doc/core/SPEC.md §35.11): a call whose argument is a long double takes all six of
   amd64's integer temporaries in its native call (the arena's three, the value's two limbs, the C frame's host address), and
   scf.or and scf.and held one across their right side, so a function with such a call there was refused whole on amd64. musl's
   atan2 and atan2f are such functions (isnan(x) || isnan(y), whose macro's long double arm is a call of __fpclassifyl): every
   MLIR program that links them, and every C program of that shape. The calls here: on the right side of || and of &&, nested
   two deep, and as a branch's condition; and values used after the and/or (ar, arg, chain). A C program built without musl (CI_NO_MUSL=1 bin/ci nodes) into native-temps.nodes,
   raised into native-temps.core (arbace.kernel.cstruct/flat-text, unit name native-temps); its output through write(2), its
   status the number of true results. bin/core-kernel native-sample emits it for amd64 and arm64, no function refused (with
   emit --andor-hold, the control, amd64's refuses the eight), runs it on the evaluator against native-temps.out and natively
   against the evaluator. */
long __syscall3(long, long, long, long);
static void say(const char *tag, const int *v, int n) {
  char b[32];
  int k = 0;
  while (*tag) b[k++] = *tag++;
  b[k++] = ' ';
  for (int i = 0; i < n; i++) b[k++] = (char)('0' + v[i]);
  b[k++] = '\n';
  __syscall3(1, 1, (long)b, k);
}
static int dneg(double d) { return d < 0; }
static int ldbig(long double x) { return x > 1e400L; }
static int lor(double a, long double b) { return dneg(a) || ldbig(b); }
static int land(double a, long double b) { return dneg(a) && ldbig(b); }
static int deep(double a, double b, long double c) { return dneg(a) || (dneg(b) && ldbig(c)); }
static int deep2(double a, double b, long double c) { return dneg(a) && (dneg(b) || ldbig(c)); }
/* the and/or's value used after it (the review's F1, from its andor.c): arithmetic with values live around it, three of them a
   call's arguments, one the left side of another; the temporary taken back after the right side is one the code after uses, so
   a temporary owned twice gives a wrong value (ar) or a register allocated twice (arg, chain) */
static int sum3(int a, int b, int c) { return a * 100 + b * 10 + c; }
static int ar(int x, double a, long double l) { int y = x * 7; int z = y + (dneg(a) || ldbig(l)) * 3 + x; return z - y; }
static int arg(double a, double b, long double x, long double y) { return sum3(dneg(a) || ldbig(x), dneg(b) && ldbig(y), ldbig(x) || ldbig(y)); }
static int chain(double a, long double x, long double y) { return (dneg(a) || ldbig(x)) && ldbig(y); }
static int cond(double a, long double b) {
  if (dneg(a) || ldbig(b)) return 7;
  return 3;
}

int main(void) {
  double as[2] = { -1.0, 1.0 };
  long double ls[2] = { 2.0L, 1e500L };
  int v[16], n, ones = 0;
  n = 0; for (int i = 0; i < 2; i++) for (int j = 0; j < 2; j++) ones += v[n++] = lor(as[i], ls[j]);
  say("lor", v, n);
  n = 0; for (int i = 0; i < 2; i++) for (int j = 0; j < 2; j++) ones += v[n++] = land(as[i], ls[j]);
  say("land", v, n);
  n = 0; for (int i = 0; i < 2; i++) for (int j = 0; j < 2; j++) v[n++] = cond(as[i], ls[j]);
  say("cond", v, n);
  n = 0; for (int i = 0; i < 2; i++) for (int j = 0; j < 2; j++) for (int k = 0; k < 2; k++) ones += v[n++] = deep(as[i], as[j], ls[k]);
  say("deep", v, n);
  n = 0; for (int i = 0; i < 2; i++) for (int j = 0; j < 2; j++) for (int k = 0; k < 2; k++) ones += v[n++] = deep2(as[i], as[j], ls[k]);
  say("deep2", v, n);
  n = 0; for (int i = 0; i < 2; i++) for (int j = 0; j < 2; j++) v[n++] = ar(i + 2, as[i], ls[j]);
  say("ar", v, n);
  n = 0; for (int i = 0; i < 2; i++) for (int j = 0; j < 2; j++) { int r = arg(as[i], as[j], ls[i], ls[j]); v[n++] = r / 100; v[n++] = r / 10 % 10; v[n++] = r % 10; }
  say("arg", v, n);
  n = 0; for (int i = 0; i < 2; i++) for (int j = 0; j < 2; j++) for (int k = 0; k < 2; k++) v[n++] = chain(as[i], ls[j], ls[k]);
  say("chain", v, n);
  return ones;
}
