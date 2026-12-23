#include <stdarg.h>
#include <stddef.h>
#include <stdatomic.h>
#define NOLOOP __attribute__((noinline, optimize("no-tree-loop-distribute-patterns")))
#ifdef __clang__
#undef NOLOOP
#define NOLOOP __attribute__((noinline, no_builtin))
#endif
#if defined __x86_64__
#define START "xorl %ebp, %ebp\n\tandq $-16, %rsp\n\tcallq main\n\tmovl %eax, %edi\n\tmovl $231, %eax\n\tsyscall\n\thlt"
#elif defined __aarch64__
#define START "mov x29, #0\n\tmov x30, #0\n\tbl main\n\tmov x8, #94\n\tsvc #0\n\tbrk #1"
#else
#define START ".option push\n\t.option norelax\n\tla gp, __global_pointer$\n\t.option pop\n\tcall main\n\tli a7, 94\n\tecall\n\tebreak"
#endif
__asm__(".text\n.globl _start\n.type _start,%function\n_start:\n\t" START "\n.size _start,.-_start\n");
NOLOOP void *memcpy(void *restrict d, const void *restrict s, size_t n) { char *a = d; const char *b = s; while (n--) *a++ = *b++; return d; }
NOLOOP void *memmove(void *d, const void *s, size_t n) {
  char *a = d; const char *b = s;
  if (a < b) while (n--) *a++ = *b++; else while (n--) a[n] = b[n];
  return d;
}
NOLOOP void *memset(void *d, int c, size_t n) { char *a = d; while (n--) *a++ = c; return d; }
NOLOOP int memcmp(const void *x, const void *y, size_t n) {
  const unsigned char *a = x, *b = y;
  for (; n--; a++, b++) if (*a != *b) return *a - *b;
  return 0;
}
NOLOOP size_t strlen(const char *s) { const char *p = s; while (*p) p++; return p - s; }
static __attribute__((noinline)) void put(const char *s, long n) {
  /* the number in the instruction before it: a call whose number is known takes no writing of memory away (flat.ae's :takes) */
#if defined __x86_64__
  __asm__ volatile("movl $1, %%eax\n\tsyscall" :: "D"(1L), "S"(s), "d"(n) : "rax", "rcx", "r11", "memory");
#elif defined __aarch64__
  register long x0 __asm__("x0") = 1;
  register const char *x1 __asm__("x1") = s;
  register long x2 __asm__("x2") = n;
  __asm__ volatile("mov x8, #64\n\tsvc #0" : "+r"(x0) : "r"(x1), "r"(x2) : "x8", "memory");
#else
  register long a0 __asm__("a0") = 1;
  register const char *a1 __asm__("a1") = s;
  register long a2 __asm__("a2") = n;
  __asm__ volatile("li a7, 64\n\tecall" : "+r"(a0) : "r"(a1), "r"(a2) : "a7", "memory");
#endif
}
#if defined __x86_64__
double sqrt(double x) { __asm__("sqrtsd %1, %0" : "=x"(x) : "x"(x)); return x; }
float sqrtf(float x) { __asm__("sqrtss %1, %0" : "=x"(x) : "x"(x)); return x; }
long lrint(double x) { long r; __asm__("cvtsd2si %1, %0" : "=r"(r) : "x"(x)); return r; }
long lrintf(float x) { long r; __asm__("cvtss2si %1, %0" : "=r"(r) : "x"(x)); return r; }
#else
#if defined __aarch64__
double sqrt(double x) { __asm__("fsqrt %d0, %d1" : "=w"(x) : "w"(x)); return x; }
float sqrtf(float x) { __asm__("fsqrt %s0, %s1" : "=w"(x) : "w"(x)); return x; }
long lrint(double x) { long r; __asm__("frintx %d1, %d1\n\tfcvtzs %0, %d1" : "=r"(r), "+w"(x)); return r; }
long lrintf(float x) { long r; __asm__("frintx %s1, %s1\n\tfcvtzs %0, %s1" : "=r"(r), "+w"(x)); return r; }
#else
double sqrt(double x) { __asm__("fsqrt.d %0, %1" : "=f"(x) : "f"(x)); return x; }
float sqrtf(float x) { __asm__("fsqrt.s %0, %1" : "=f"(x) : "f"(x)); return x; }
long lrint(double x) { long r; __asm__("fcvt.l.d %0, %1, rne" : "=r"(r) : "f"(x)); return r; }
long lrintf(float x) { long r; __asm__("fcvt.l.s %0, %1, rne" : "=r"(r) : "f"(x)); return r; }
#endif
/* what a compiler calls for 128 bits, where no library of its own is at hand: the quotient a bit at a time, the conversions through two halves */
typedef __int128 ti;
typedef unsigned __int128 uti;
static __attribute__((noinline)) uti divide(uti a, uti b, uti *rest) {
  uti r = 0;
  for (int i = 0; i < 128; i++) {
    r = r << 1 | (unsigned long)(a >> 127);
    a <<= 1;
    if (r >= b) r -= b, a |= 1;
  }
  *rest = r;
  return a;
}
uti __udivti3(uti a, uti b) { uti r; return divide(a, b, &r); }
uti __umodti3(uti a, uti b) { uti r; divide(a, b, &r); return r; }
ti __divti3(ti a, ti b) { uti r, q = divide(a < 0 ? -(uti)a : (uti)a, b < 0 ? -(uti)b : (uti)b, &r); return (a < 0) != (b < 0) ? -q : q; }
ti __modti3(ti a, ti b) { uti r; divide(a < 0 ? -(uti)a : (uti)a, b < 0 ? -(uti)b : (uti)b, &r); return a < 0 ? -r : r; }
double __floatuntidf(uti a) { return (double)(unsigned long)(a >> 64) * 0x1p64 + (double)(unsigned long)a; }
double __floattidf(ti a) { return a < 0 ? -__floatuntidf(-(uti)a) : __floatuntidf(a); }
float __floatuntisf(uti a) { return (float)__floatuntidf(a); }
float __floattisf(ti a) { return (float)__floattidf(a); }
uti __fixunsdfti(double a) { unsigned long h = a >= 0x1p64 ? (unsigned long)(a * 0x1p-64) : 0; return (uti)h << 64 | (unsigned long)(a - (double)h * 0x1p64); }
ti __fixdfti(double a) { return a < 0 ? -__fixunsdfti(-a) : __fixunsdfti(a); }
uti __fixunssfti(float a) { return __fixunsdfti(a); }
ti __fixsfti(float a) { return __fixdfti(a); }
#endif
static unsigned long long h;
static int tr;
static __attribute__((noinline)) void line(int a, int c, int b, unsigned long long v) {
  char t[64], *p = t + sizeof t;
  *--p = '\n';
  for (int i = 0; i < 16; i++, v >>= 4) *--p = "0123456789abcdef"[v & 15];
  *--p = ' ';
  unsigned x = b;
  do *--p = '0' + x % 10; while (x /= 10);
  *--p = c;
  x = a;
  do *--p = '0' + x % 10; while (x /= 10);
  put(p, t + sizeof t - p);
}
static void ck(unsigned long long v) {
  h = (h ^ v) * 0x100000001b3ull;
  h ^= h >> 31;
#ifdef TRACE
  line(0, ':', tr++, v);
#endif
}
static void ckw(unsigned __int128 v) { ck((unsigned long long)v); ck((unsigned long long)(v >> 64)); }
static void ckd(double d) {
  unsigned long long u;
  memcpy(&u, &d, sizeof u);
  ck(u);
}
static void pt(int seed, int n) { line(seed, '.', n, h); }

/* seed 1, family swit */
__attribute__((noinline)) static unsigned long p1_sw1(unsigned long a, unsigned long b) {
  unsigned long r = b;
  int x = (int)a;
  for (int i = 0; i < 9; i++, x = (int)(x + 4)) {
  switch (x) {
  case 4: r = (r + a); break;
  case 5: r = (unsigned long)((unsigned long)(unsigned long)0x80000000u << 9); break;
  case 8: 
  case 24: r = (unsigned long)(int)a; break;
  case 34: r = (unsigned long)(unsigned)a; break;
  case 37: r = -r; break;
  case 40: r = ((unsigned char)a >= (unsigned char)(unsigned long)0xdeadbeefcafebabeuL ? (unsigned long)1 : a); break;
  case 42: r = (unsigned long)((long)a / 7); break;
  case 44: r = ((unsigned long)b % ((unsigned long)r | 1));
  case 46: r = ~b; break;
  case 49: r = (r & r);
  case 62: r = (r ^ (unsigned long)0x8000000000000000uL); break;
  case 68: r = ((int)r >= (int)(unsigned long)0x100000000L ? a : (unsigned long)2); break;
  case 74: r = r;
  case 79: 
  case 89: r = (unsigned long)((unsigned long)a / 5); break;
  case 108: r = (unsigned long)((unsigned short)b << 2);
  case 111: r = (a ^ b); break;
  case 116: r = -a; break;
  default: r += 73;
  }
  }
  return r;
}
__attribute__((noinline)) static unsigned long p1_sw3(unsigned long a, unsigned long b) {
  unsigned long r = b;
  unsigned x = (unsigned)a;
  static const void *const lab[] = {&&L0, &&L1, &&L2, &&L3};
  int fuel = 20;
  goto *lab[a % 4];
L0: r = ((unsigned short)a > (unsigned short)b); if (fuel-- == 0) return r; goto *lab[(r >> 3) % 4];
L1: r = (unsigned long)(unsigned short)(unsigned long)0x7fff; if (fuel-- == 0) return r; goto *lab[(r >> 3) % 4];
L2: r = (unsigned long)((unsigned char)a >> 7); if (fuel-- == 0) return r; goto *lab[(r >> 3) % 4];
L3: r = (unsigned long)((unsigned char)b % 7); if (fuel-- == 0) return r; goto *lab[(r >> 3) % 4];
  return r;
}
__attribute__((noinline)) static unsigned long p1_sw5(unsigned long a, unsigned long b) {
  unsigned long r = b;
  unsigned x = (unsigned)a;
  static const void *const lab[] = {&&L0, &&L1, &&L2, &&L3, &&L4, &&L5, &&L6, &&L7, &&L8, &&L9, &&L10, &&L11, &&L12, &&L13, &&L14, &&L15, &&L16};
  int fuel = 20;
  goto *lab[a % 17];
L0: r = a; if (fuel-- == 0) return r; goto *lab[(r >> 3) % 17];
L1: r = (unsigned long)-1; if (fuel-- == 0) return r; goto *lab[(r >> 3) % 17];
L2: r = ((unsigned long)b >= (unsigned long)b ? b : b); if (fuel-- == 0) return r; goto *lab[(r >> 3) % 17];
L3: r = ((unsigned long)0x80 | a); if (fuel-- == 0) return r; goto *lab[(r >> 3) % 17];
L4: r = ((unsigned long)0xffff >> (a & 63)); if (fuel-- == 0) return r; goto *lab[(r >> 3) % 17];
L5: r = (unsigned long)((short)(unsigned long)0x80 / 5); if (fuel-- == 0) return r; goto *lab[(r >> 3) % 17];
L6: r = (b ^ b); if (fuel-- == 0) return r; goto *lab[(r >> 3) % 17];
L7: r = ~b; if (fuel-- == 0) return r; goto *lab[(r >> 3) % 17];
L8: r = (b - a); if (fuel-- == 0) return r; goto *lab[(r >> 3) % 17];
L9: r = (unsigned long)((unsigned char)r / 7); if (fuel-- == 0) return r; goto *lab[(r >> 3) % 17];
L10: r = (unsigned long)((unsigned)a << 5); if (fuel-- == 0) return r; goto *lab[(r >> 3) % 17];
L11: r = (unsigned long)((signed char)r / 127); if (fuel-- == 0) return r; goto *lab[(r >> 3) % 17];
L12: r = ((unsigned)(unsigned long)0x100000000L <= (unsigned)b); if (fuel-- == 0) return r; goto *lab[(r >> 3) % 17];
L13: r = ((long)a <= (long)a ? r : b); if (fuel-- == 0) return r; goto *lab[(r >> 3) % 17];
L14: r = (unsigned long)((unsigned)r >> (r & 7)); if (fuel-- == 0) return r; goto *lab[(r >> 3) % 17];
L15: r = ~b; if (fuel-- == 0) return r; goto *lab[(r >> 3) % 17];
L16: r = ((long)r >= (long)a); if (fuel-- == 0) return r; goto *lab[(r >> 3) % 17];
  return r;
}
__attribute__((noinline)) static void p1_main(void) {
  for (long p1_i2 = -122; p1_i2 < -90; p1_i2++) ck(p1_sw1(p1_i2, p1_i2 * 77));
  ck(p1_sw1(-1, 3)); ck(p1_sw1(1L << 40, 3)); ck(p1_sw1(1000, 3));
  for (long p1_i4 = -2; p1_i4 < 30; p1_i4++) ck(p1_sw3(p1_i4, p1_i4 * 77));
  ck(p1_sw3(-1, 3)); ck(p1_sw3(1L << 40, 3)); ck(p1_sw3(1000, 3));
  pt(1, 1);
  for (long p1_i6 = -2; p1_i6 < 30; p1_i6++) ck(p1_sw5(p1_i6, p1_i6 * 77));
  ck(p1_sw5(-1, 3)); ck(p1_sw5(1L << 40, 3)); ck(p1_sw5(1000, 3));
  pt(1, 99);
}

int main(void) {
  h = 14695981039346656037ull; tr = 0; p1_main();
  return 0;
}
