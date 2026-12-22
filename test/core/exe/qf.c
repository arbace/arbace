/* binary128 in a static executable, by c/exe/softfp.c's routines (doc/core/BACKEND-PILOT.md §29.3): a line an operation and a
   rounding direction, the hash of 400 results and their flags over operands of every kind; qf.out gcc 15.2.0's output (libgcc's).
   gcc -O0 -frounding-math -fsignaling-nans -std=gnu23 -static */
#include <stdio.h>
#include <fenv.h>
typedef unsigned long u64; typedef __int128 i128; typedef unsigned __int128 u128; typedef _Float128 q;
union Q { q v; u64 w[2]; }; union D { double v; u64 u; }; union F { float v; unsigned u; }; union L { long double v; u64 w[2]; };
static u64 s, h;
static u64 rnd(void) { s ^= s << 13; s ^= s >> 7; s ^= s << 17; return s * 0x2545f4914f6cdd1dul; }
static u64 part(void) { u64 r = rnd(); switch (r & 7) { case 0: return 0; case 1: return ~0ul; case 2: return 1ul << (r >> 8 & 63); case 3: return -(1ul << (r >> 8 & 63)); default: return rnd(); } }
static q val(void) {
  static u64 e; u64 r = rnd(); union Q x;
  switch (r & 7) { case 0: e = 0; break; case 1: e = 0x7fff; break; case 2: e = r >> 8 & 127; break; case 3: e = 0x7fff - (r >> 8 & 31); break;
                   case 4: e = 16383 - 1040 + (r >> 8 & 2047); break; default: e = 16383 - 64 + (r >> 8 & 191); }
  x.w[0] = part(); x.w[1] = part() >> 16 | e << 48 | rnd() << 63; return x.v;
}
static void mix(const void *p, int n) { const unsigned char *b = p; for (int i = 0; i < n; i++) h = (h ^ b[i]) * 0x100000001b3ul; h = (h ^ (fetestexcept(FE_ALL_EXCEPT) & 61)) * 0x100000001b3ul; feclearexcept(FE_ALL_EXCEPT); }
#define T(name, body) s = 0x9e3779b97f4a7c15ul; h = 0xcbf29ce484222325ul; feclearexcept(FE_ALL_EXCEPT); \
  for (int i = 0; i < 400; i++) { volatile q a = val(), b = val(); feclearexcept(FE_ALL_EXCEPT); body } printf(" %s %016lx", name, h);
#define B(name, op) T(name, { volatile q r = a op b; mix((void *)&r, 16); })
#define C(name, op) T(name, { volatile int r = a op b; mix((void *)&r, 4); })
int main(void) {
  static const int modes[] = { FE_TONEAREST, FE_DOWNWARD, FE_UPWARD, FE_TOWARDZERO };
  for (int m = 0; m < 4; m++) {
    fesetround(modes[m]);
    printf("arith%d", m); B("add", +) B("sub", -) B("mul", *) B("div", /) printf("\n");
    printf("narrow%d", m); T("d", { volatile double r = a; mix((void *)&r, 8); }) T("f", { volatile float r = a; mix((void *)&r, 4); })
    T("l", { volatile union L r; r.w[1] = 0; r.v = a; mix((void *)&r, 10); }) printf("\n");
    printf("ints%d", m); T("i128", { i128 v = (i128)((u128)part() << 64 | part()) >> (rnd() & 127); volatile q r = v; mix((void *)&r, 16); })
    T("u128", { u128 v = ((u128)part() << 64 | part()) >> (rnd() & 127); volatile q r = v; mix((void *)&r, 16); })
    T("i64", { volatile q r = (long)part(); mix((void *)&r, 16); }) T("u64", { volatile q r = part(); mix((void *)&r, 16); })
    T("i32", { volatile q r = (int)part(); mix((void *)&r, 16); }) printf("\n");
  }
  fesetround(FE_TONEAREST);
  printf("compare"); C("eq", ==) C("ne", !=) C("lt", <) C("le", <=) C("gt", >) C("ge", >=) T("not", { volatile int r = !a; mix((void *)&r, 4); }) printf("\n");
  printf("toint"); T("i128", { volatile i128 r = a; mix((void *)&r, 16); }) T("u128", { volatile u128 r = a; mix((void *)&r, 16); })
  T("i64", { volatile long r = a; mix((void *)&r, 8); }) T("u64", { volatile u64 r = a; mix((void *)&r, 8); })
  T("i32", { volatile int r = a; mix((void *)&r, 4); }) T("u32", { volatile unsigned r = a; mix((void *)&r, 4); }) printf("\n");
  printf("widen"); T("d", { union D d; d.u = part(); volatile q r = d.v; mix((void *)&r, 16); }) T("f", { union F f; f.u = part(); volatile q r = f.v; mix((void *)&r, 16); })
  T("l", { union L l; l.w[0] = part() | 1ul << 63; l.w[1] = part() & 0xffff | 1; volatile q r = l.v; mix((void *)&r, 16); }) printf("\n");
  printf("sign"); T("neg", { volatile q r = -a; mix((void *)&r, 16); }) printf("\n");
  return 17;
}
