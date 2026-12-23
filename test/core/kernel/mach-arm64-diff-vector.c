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

/* seed 31, family nums */
__attribute__((noinline)) static float p31_n1(float a, float b, unsigned long r) {
  float z = a;
  z = (float)(float)b;
  r += __builtin_isnan(b) + 2 * __builtin_isinf_sign(b);
  z = __builtin_copysignf(a, z);
  r += __builtin_isnan(b) + 2 * __builtin_isinf_sign(b);
  ck(r);
  return z;
}
__attribute__((noinline)) static float p31_n2(float a, float b, unsigned long r) {
  float z = a;
  r += a >= 0 && a < 1.8e19 ? (unsigned long)a : 1;
  z = __builtin_fabsf(z);
  r = r * 3 + (z > a);
  r += __builtin_lrintf(z < 1e9f && z > -1e9f ? z : 1);
  z = (float)(float)a;
  r += __builtin_lrintf(a < 1e9f && a > -1e9f ? a : 1);
  ck(r);
  return z;
}
__attribute__((noinline)) static void p31_main(void) {
  ckd(p31_n1((float)0.1, (float)1e300, (unsigned long)-1));
  ckd(p31_n1((float)4294967295.0, (float)-2147483648.0, (unsigned long)0x80));
  ckd(p31_n1((float)-2147483648.0, (float)1e-45, (unsigned long)0xffff));
  ckd(p31_n1((float)-0.0, (float)1.0e19, (unsigned long)0x7fffffff));
  pt(31, 1);
  ckd(p31_n1((float)2147483647.0, (float)-2.5, (unsigned long)0xdeadbeefcafebabeuL));
  ckd(p31_n1((float)0.0, (float)1e-45, (unsigned long)0xffff));
  ckd(p31_n1((float)0.5, (float)0.5, (unsigned long)0xff));
  ckd(p31_n1((float)2.5, (float)__builtin_inf(), (unsigned long)0x100000000L));
  pt(31, 2);
  ckd(p31_n1((float)2.5, (float)__builtin_nan(""), (unsigned long)0x80000000u));
  ckd(p31_n1((float)2.5, (float)__builtin_nan(""), (unsigned long)0x7fff));
  ckd(p31_n1((float)3.0e9, (float)16777217.0, (unsigned long)0));
  ckd(p31_n1((float)0.0, (float)1.0e19, (unsigned long)2));
  pt(31, 3);
  ckd(p31_n2((float)3.0e9, (float)1.0, (unsigned long)0xdeadbeefcafebabeuL));
  ckd(p31_n2((float)3.0e9, (float)-__builtin_inf(), (unsigned long)0xffff));
  ckd(p31_n2((float)1.5, (float)4294967295.0, (unsigned long)0x8000000000000000uL));
  ckd(p31_n2((float)__builtin_nan(""), (float)1.5, (unsigned long)2));
  pt(31, 4);
  ckd(p31_n2((float)-1.0, (float)-0.0, (unsigned long)7));
  ckd(p31_n2((float)4294967295.0, (float)0.1, (unsigned long)0x7fffffff));
  ckd(p31_n2((float)0.0, (float)1.0e19, (unsigned long)0x80));
  ckd(p31_n2((float)1e-310, (float)1.0, (unsigned long)0x7fffffff));
  pt(31, 5);
  ckd(p31_n2((float)-3.0e9, (float)1e-310, (unsigned long)0));
  ckd(p31_n2((float)1e-45, (float)-123.456, (unsigned long)0x8000000000000000uL));
  ckd(p31_n2((float)__builtin_inf(), (float)-3.0e9, (unsigned long)1));
  ckd(p31_n2((float)-__builtin_inf(), (float)3.0e9, (unsigned long)0x80));
  pt(31, 6);
  pt(31, 99);
}

int main(void) {
  h = 14695981039346656037ull; tr = 0; p31_main();
  return 0;
}
