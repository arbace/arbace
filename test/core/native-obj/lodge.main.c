/* Our own writing. */
#include <stdio.h>
#include <stdlib.h>
long porter(long, long), night(long, long), day(long, long); void sweep(long *, long); extern long (*const by_name)(long, long);
#ifdef __aarch64__
/* f(a, b) with every other register a call may change cleared before; *left what they hold after it, x0 aside */
static long call(void *f, long a, long b, unsigned long *left) {
  register long x0 __asm__("x0") = a, x1 __asm__("x1") = b, x19 __asm__("x19") = (long) f; register unsigned long x2 __asm__("x2");
  __asm__ volatile("mov x2, #0\nmov x3, #0\nmov x4, #0\nmov x5, #0\nmov x6, #0\nmov x7, #0\nmov x8, #0\nmov x9, #0\nmov x10, #0\nmov x11, #0\nmov x12, #0\nmov x13, #0\nmov x14, #0\nmov x15, #0\nmov x16, #0\nmov x17, #0\n"
    "blr x19\norr x2, x2, x1\norr x2, x2, x3\norr x2, x2, x4\norr x2, x2, x5\norr x2, x2, x6\norr x2, x2, x7\norr x2, x2, x8\norr x2, x2, x9\norr x2, x2, x10\norr x2, x2, x11\norr x2, x2, x12\norr x2, x2, x13\norr x2, x2, x14\n"
    "orr x2, x2, x15\norr x2, x2, x16\norr x2, x2, x17\n" : "+r"(x0), "+r"(x1), "=r"(x2) : "r"(x19) : "x3", "x4", "x5", "x6", "x7", "x8", "x9", "x10", "x11", "x12", "x13", "x14", "x15", "x16", "x17", "x30", "memory", "cc");
  *left = x2; return x0;
}
#else
static long call(void *f, long a, long b, unsigned long *left) {
  long r; unsigned long d;
  __asm__ volatile("leaq -128(%%rsp), %%rsp\nxorl %%eax, %%eax\nxorl %%ecx, %%ecx\nxorl %%edx, %%edx\nxorl %%r8d, %%r8d\nxorl %%r9d, %%r9d\nxorl %%r10d, %%r10d\nxorl %%r11d, %%r11d\ncall *%%rbx\n"
    "orq %%rcx, %%rdx\norq %%rsi, %%rdx\norq %%rdi, %%rdx\norq %%r8, %%rdx\norq %%r9, %%rdx\norq %%r10, %%rdx\norq %%r11, %%rdx\nleaq 128(%%rsp), %%rsp\n"
    : "=a"(r), "=d"(d), "+D"(a), "+S"(b) : "b"(f) : "rcx", "r8", "r9", "r10", "r11", "memory", "cc");
  *left = d; return r;
}
#endif
int main(void) {
  unsigned long left; long at[2];
  for (long a = -3; a < 14; a += 4) {
    long r = call(porter, a, 6, &left); printf("%ld %lx", r, left); r = call(night, a, 5, &left); printf(" | %ld %lx", r, left);
    call(sweep, (long) at, a, &left); printf(" | %ld %ld %lx", at[0], at[1], left); r = call(day, a, 9, &left); printf(" | %ld %lx", r, left);
    r = call(by_name, a, 3, &left); printf(" | %ld %lx\n", r, left); }
  return 0;
}
