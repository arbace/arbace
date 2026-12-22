long __syscall3(long, long, long, long);
static void say(const char *tag, unsigned long v) {
  char b[40];
  int k = 0;
  while (*tag) b[k++] = *tag++;
  b[k++] = ' ';
  for (int i = 60; i >= 0; i -= 4) b[k++] = "0123456789abcdef"[(v >> i) & 15];
  b[k++] = '\n';
  __syscall3(1, 1, (long)b, k);
}
/* a function that stays (a label): an address passed to it escapes */
static void far_store(int *p, int i, int v) { if (i > 100) goto out; p[i] = v; out:; }
/* bytes an earlier call leaves on the stack */
static void dirt(int n) { int a[16]; for (int i = 0; i < 16; i++) a[i] = 0x5a5a + n; far_store(a, 3, a[2] + 1); }
/* Item 3, E3: a value that raises a flag, the flags cleared by a call, the same value again: cse must compute it again.
   cse-fenv (a call taken to end only the loads) shares it and the flag stays clear. 0 * inf is FE_INVALID in ci (crt's fnan). */
int feclearexcept(int);
int fetestexcept(int);
static long flags(double a, double b, double c) {
  double x = a * b + c;
  feclearexcept(63);
  double y = a * b + c;
  long f = fetestexcept(1);
  return f * 100 + (x != x) * 10 + (y != y);
}
int main(int argc, char **argv) {
  double z = argc - 1.0;
  say("flags", flags(z, 1.0 / z, 2.0));
  return 0;
}
