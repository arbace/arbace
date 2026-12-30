/* Our own writing: the registers the convention keeps hold their values over the calls. */
#include <stdio.h>
long deep(const long *), deep_twice(const long *, long); int deep_mixed(const unsigned char *, const char *, long, long);
long part(long k) { return k * k - 1; }
static long kept(long (*f)(const long *), const long *a, long *same) {
#ifdef __aarch64__
  register long r __asm__("x0") = (long)a, c __asm__("x19") = 11, d __asm__("x22") = 12, e __asm__("x25") = 13, g __asm__("x28") = 14;
  __asm__ volatile("blr %[f]" : "+r"(r), "+r"(c), "+r"(d), "+r"(e), "+r"(g) : [f] "r"(f) : "x1", "x2", "x3", "x4", "x5", "x6", "x7", "x8", "x9", "x10", "x11", "x12", "x13", "x14", "x15", "x16", "x17", "x30", "memory", "cc");
#else
  long r; register long c __asm__("r12") = 11, d __asm__("r13") = 12, e __asm__("r14") = 13, g __asm__("r15") = 14;
  __asm__ volatile("call *%[f]" : "=a"(r), "+D"(a), "+r"(c), "+r"(d), "+r"(e), "+r"(g) : [f] "b"(f) : "rcx", "rdx", "rsi", "r8", "r9", "r10", "r11", "memory", "cc");
#endif
  *same = c == 11 && d == 12 && e == 13 && g == 14; return r;
}
static int turn;
static long __attribute__((noinline)) mixed(const long *a) { (void)a; return deep_mixed((const unsigned char *)"some bytes", "0123456789abcdef", 10, turn); }
int main(void) {
  long a[13], same; for (int t = 0; t < 5; t++) { for (int i = 0; i < 13; i++) a[i] = (i * 7 + t * 13) % 23 - 9; printf("%ld ", kept(deep, a, &same)); printf("%ld %ld ", same, deep_twice(a, t)); turn = t; printf("%ld ", kept(mixed, a, &same)); printf("%ld\n", same); }
  return 0;
}
