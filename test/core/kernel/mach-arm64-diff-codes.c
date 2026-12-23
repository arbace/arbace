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

/* seed 9, family swit */
__attribute__((noinline)) static unsigned long p9_sw1(unsigned long a, unsigned long b) {
  unsigned long r = b;
  long x = (long)a;
  for (int i = 0; i < 9; i++, x = (long)(x + 2)) {
  switch (x) {
  case 0: r = -a; break;
  case 1: r = (unsigned long)((unsigned long)r / 10); break;
  case 2: r = (unsigned long)7; break;
  case 3: r = ((unsigned long)0x100000000L + a); break;
  case 4: r = (unsigned long)((unsigned char)b << 6); break;
  case 5: 
  case 6: r = (r << (b & 63)); break;
  case 90: r = (unsigned long)(short)b; break;
  case 91: r = (r & r);
  case 92: 
  case 93: 
  case 94: r = ((unsigned short)a <= (unsigned short)b); break;
  case 95: r = b;
  case 96: r = ~b; break;
  case 97: r = (b << ((unsigned long)0x7fff & 63)); break;
  default: r += 14;
  }
  }
  return r;
}
__attribute__((noinline)) static unsigned long p9_sw3(unsigned long a, unsigned long b) {
  unsigned long r = b;
  unsigned char x = (unsigned char)a;
  for (int i = 0; i < 9; i++, x = (unsigned char)(x + 4)) {
  switch (x) {
  case 1: r = (b + r);
  case 9: 
  case 14: r = (unsigned long)((unsigned char)(unsigned long)0x0123456789abcdefL % 127); break;
  case 20: r = ((signed char)a <= (signed char)r); break;
  case 32: r = -a;
  case 39: r = a; break;
  case 44: r = (unsigned long)(int)a; break;
  case 49: r = ((unsigned short)a >= (unsigned short)r); break;
  case 57: r = (a - b); break;
  case 64: 
  case 68: r = (unsigned long)((unsigned short)a >> 8); break;
  case 83: 
  case 89: r = (unsigned long)(int)r; break;
  case 94: r = ((unsigned long)0x7f >> (r & 63)); break;
  case 100: r = b; break;
  case 109: r = b; break;
  case 110: r = ((unsigned short)r != (unsigned short)(unsigned long)0x100000000L); break;
  case 114: r = ((unsigned long)b % ((unsigned long)r | 1)); break;
  default: r += 87;
  }
  }
  return r;
}
__attribute__((noinline)) static void p9_main(void) {
  for (long p9_i2 = -2; p9_i2 < 30; p9_i2++) ck(p9_sw1(p9_i2, p9_i2 * 77));
  ck(p9_sw1(-1, 3)); ck(p9_sw1(1L << 40, 3)); ck(p9_sw1(1000, 3));
  for (long p9_i4 = -2; p9_i4 < 30; p9_i4++) ck(p9_sw3(p9_i4, p9_i4 * 77));
  ck(p9_sw3(-1, 3)); ck(p9_sw3(1L << 40, 3)); ck(p9_sw3(1000, 3));
  pt(9, 1);
  pt(9, 99);
}

int main(void) {
  h = 14695981039346656037ull; tr = 0; p9_main();
  return 0;
}
