/* Scalar parameters in memory (queue 862, CR12-P42 (f), doc/core/BACKEND-PILOT.md §22): a parameter whose address its
   function takes lives in the callee's C frame, its caller storing it there by its type. A C program
   built without musl (CI_NO_MUSL=1 bin/ci nodes) into native-smem.nodes, raised into native-smem.core
   (arbace.kernel.cstruct/flat-text, unit name native-smem); its output through write(2). bin/core-kernel native-sample runs
   it natively against the evaluator and native-smem.out. */
long __syscall3(long, long, long, long);
static void say(const char *tag, unsigned long v) {
  char b[48]; int k = 0;
  while (*tag) b[k++] = *tag++;
  b[k++] = ' ';
  for (int i = 60; i >= 0; i -= 4) b[k++] = "0123456789abcdef"[(v >> i) & 15];
  b[k++] = '\n';
  __syscall3(1, 1, (long)b, k);
}
static void up(int *p) { *p = *p * 3 + 1; }
static void upl(long *p) { *p ^= 0x55; }
static void upd(double *p) { *p = *p / 3; }
static void upf(float *p) { *p = *p * 1.1f; }
static unsigned long fb(float f) { union { float f; unsigned u; } x; x.f = f; return x.u; }
static unsigned long db(double f) { union { double f; unsigned long u; } x; x.f = f; return x.u; }
static unsigned long all(signed char c, unsigned char uc, short s, unsigned short us, int i, unsigned u, long l, unsigned long ul,
                         _Bool b, char *p, float f, double d) {
  signed char *pc = &c; unsigned char *puc = &uc; short *ps = &s; unsigned short *pus = &us; _Bool *pb = &b; char **pp = &p;
  unsigned *pu = &u; unsigned long *pul = &ul;
  up(&i); upl(&l); upd(&d); upf(&f);
  *pc += 3; *puc += 3; *ps -= 7; *pus -= 7; *pb = !*pb; ++*pp; *pu += 9; *pul *= 5;
  return ((((((((c * 31ul + uc) * 31 + s) * 31 + us) * 31 + i) * 31 + u) * 31 + l) * 31 + ul) * 31 + b) * 31 + *p + fb(f) * 7 + db(d) * 11;
}
static unsigned long rec(int d, float f, double g) { float *pf = &f; double *pg = &g; if (!d) return fb(*pf) ^ db(*pg); *pf += d; *pg -= d; return rec(d - 1, *pf, *pg) * 3 + fb(f); }
/* a float's NaN, quiet or (the review of queue 862, F4) signaling: its bits as crt's conversion keeps them */
static unsigned long nanb(float f) { float *p = &f; return fb(*p); }
static float mk(unsigned u) { union { unsigned u; float f; } x; x.u = u; return x.f; }
int main(int argc, char **argv) {
  unsigned long h = 0;
  static char text[] = "abcdefghijklmnopqrstuvwxyz";
  for (long i = 0; i < 60; i++) {
    h = h * 31 + all(i * 77, i * 99, i * 1001, i * 3003, -i * 70001, i * 123456789u, i << 40, ~i, i & 1, text + i % 20, i / 7.0f, i / 9.0);
    h = h * 31 + rec(i % 5, i, -i);
    h = h * 31 + nanb(i & 1 ? mk(0x7fc00000u + i) : mk(0x3f800000u + i));
    h = h * 31 + nanb(mk((i & 1 ? 0x7f800001u : 0xff800001u) + i));
  }
  say("mem", h);
  return (int)(h & 0x3f);
}
