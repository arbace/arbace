// A value moved is no operation (native-nan-1230): a signaling NaN of float, double and long double loaded, stored, copied in a
// struct, passed, returned, chosen and held in an atomic keeps its bits and raises nothing; a conversion of it raises FE_INVALID.
// moves.gcc: gcc 15.2's output at -O0, the same at -O2 -frounding-math -ftrapping-math
#include <fenv.h>
#include <stdarg.h>
#include <stdio.h>
#include <string.h>
typedef struct { float f, g; double d; long double l; } S;
typedef struct { float a[40]; } B;
static unsigned fb = 0x7f800001u, fn = 0xffa00005u; static unsigned long long db = 0x7ff0000000000001ull;
static volatile float vf, vg; static volatile double vd, ve; static volatile long double vl, vm; static volatile int no, yes = 1;
static _Atomic float af; static _Atomic double ad;
static float F(float x) { return x; }
static double D(double x) { return x; }
static long double L(long double x) { return x; }
static float F12(int a, float b, float c, float d, float e, float f, float g, float h, float i, float j, float k, float x) { return a ? x : b; }
static S St(S s) { return s; }
static B Bt(B b) { return b; }
static float chosen(int c, float x, float y) { return c ? x : y; }
static float held(float x, int n) { float y = 0; for (int i = 0; i < n; i++) { float t = x; x = y; y = t; } return n & 1 ? y : x; }
static double heldd(double x, int n) { double y = 0; for (int i = 0; i < n; i++) { double t = x; x = y; y = t; } return n & 1 ? y : x; }
static double va(int n, ...) { va_list l; va_start(l, n); double d = va_arg(l, double); va_end(l); return d; }
static long double val(int n, ...) { va_list l; va_start(l, n); long double d = va_arg(l, long double); va_end(l); return d; }
static void said(const char *w) { printf("%-9s %x", w, fetestexcept(FE_ALL_EXCEPT)); }
static void f4(const char *w, const volatile float *p) { unsigned u; said(w); memcpy(&u, (const void *)p, 4); printf(" %08x\n", u); feclearexcept(FE_ALL_EXCEPT); }
static void d8(const char *w, const volatile double *p) { unsigned long long u; said(w); memcpy(&u, (const void *)p, 8); printf(" %016llx\n", u); feclearexcept(FE_ALL_EXCEPT); }
static void l10(const char *w, const volatile long double *p) {
  unsigned long long m; unsigned short e; said(w); memcpy(&m, (const void *)p, 8); memcpy(&e, (const char *)p + 8, 2);
  printf(" %04x%016llx\n", e, m); feclearexcept(FE_ALL_EXCEPT);
}
int main(void) {
  S s, t; B b, c; float (*pf)(float) = F; double (*pd)(double) = D;
  memset(&s, 0, sizeof s); memset(&b, 0, sizeof b);
  memcpy((void *)&vf, &fb, 4); memcpy((void *)&vd, &db, 8); memcpy((void *)&vl, &(unsigned long long){0x8000000000000001ull}, 8);
  memcpy((char *)&vl + 8, &(unsigned short){0x7fff}, 2);
  feclearexcept(FE_ALL_EXCEPT);
  vg = vf; f4("float", &vg);
  ve = vd; d8("double", &ve);
  vm = vl; l10("long", &vm);
  memcpy((void *)&vg, &fn, 4); s.g = vg; f4("negative", &s.g);
  s.f = vf; s.d = vd; s.l = vl; t = s; f4("struct f", &t.f); d8("struct d", &t.d); l10("struct l", &t.l);
  t = St(s); f4("passed f", &t.f); d8("passed d", &t.d); l10("passed l", &t.l);
  b.a[39] = vf; c = Bt(b); f4("array", &c.a[39]);
  vg = F(vf); f4("call f", &vg);
  ve = D(vd); d8("call d", &ve);
  vm = L(vl); l10("call l", &vm);
  vg = pf(vf); f4("pointer f", &vg);
  ve = pd(vd); d8("pointer d", &ve);
  vg = F12(1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, vf); f4("far", &vg);
  ve = va(1, vd); d8("va d", &ve);
  vm = val(1, vl); l10("va l", &vm);
  vg = yes ? vf : 1.0f; f4("select f", &vg);
  ve = no ? 1.0 : vd; d8("select d", &ve);
  vm = yes ? vl : 1.0L; l10("select l", &vm);
  vg = chosen(yes, vf, 1.0f); f4("chosen", &vg);
  vg = held(vf, 7); f4("held f", &vg);
  ve = heldd(vd, 7); d8("held d", &ve);
  af = vf; vg = af; f4("atomic f", &vg);
  ad = vd; ve = ad; d8("atomic d", &ve);
  vg = -vf; f4("minus", &vg);
  // and what is an operation
  ve = vf; d8("f to d", &ve);
  vg = vd; f4("d to f", &vg);
  vm = vf; l10("f to l", &vm);
  vm = vd; l10("d to l", &vm);
  ve = vl; d8("l to d", &ve);
  vg = vf + 1; f4("sum", &vg);
  yes = vf == vf; said("equal"); printf(" %d\n", yes); feclearexcept(FE_ALL_EXCEPT);
  // numbers kept: no flag of a float's moves, a subnormal's and an infinity's among them
  for (int i = 0; i < 5; i++) { static const unsigned u[] = {1, 0x007fffff, 0x7f7fffff, 0x7f800000, 0xff800000}; memcpy((void *)&vf, &u[i], 4); vg = F(vf); f4("number", &vg); }
}
