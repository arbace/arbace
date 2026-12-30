/* Our own writing. */
#include <stdio.h>
#include <stdlib.h>
struct pair { long coat, hat; };
long hang(const char *, long), lend(long), count(long, long), early(long, long), skipped(long, long), begin(long); void store(long *, long); struct pair both(long, long);
long look(const char *hooks, long n) { long s = 0; for (long i = 0; i < n; i++) s = s * 3 + hooks[i]; return s; }
#ifdef __aarch64__
unsigned long __stack_chk_guard = 0x1122334455667700;
void __stack_chk_fail(void) { printf("noticed\n"); exit(0); }
/* (f calls nothing: what a callee of another file leaves is not asked) f(a, b) with every other register a call may change cleared before; *left what they hold after it, x0 aside */
static long call(void *f, long a, long b, unsigned long *left) {
  register long x0 __asm__("x0") = a, x1 __asm__("x1") = b, x19 __asm__("x19") = (long) f; register unsigned long x2 __asm__("x2");
  __asm__ volatile("mov x2, #0\nmov x3, #0\nmov x4, #0\nmov x5, #0\nmov x6, #0\nmov x7, #0\nmov x8, #0\nmov x9, #0\nmov x10, #0\nmov x11, #0\nmov x12, #0\nmov x13, #0\nmov x14, #0\nmov x15, #0\nmov x16, #0\nmov x17, #0\n"
    "blr x19\norr x2, x2, x1\norr x2, x2, x3\norr x2, x2, x4\norr x2, x2, x5\norr x2, x2, x6\norr x2, x2, x7\norr x2, x2, x8\norr x2, x2, x9\norr x2, x2, x10\norr x2, x2, x11\norr x2, x2, x12\norr x2, x2, x13\norr x2, x2, x14\n"
    "orr x2, x2, x15\norr x2, x2, x16\norr x2, x2, x17\n" : "+r"(x0), "+r"(x1), "=r"(x2) : "r"(x19) : "x3", "x4", "x5", "x6", "x7", "x8", "x9", "x10", "x11", "x12", "x13", "x14", "x15", "x16", "x17", "x30", "memory", "cc");
  *left = x2; return x0;
}
#else
#include <signal.h>
#include <unistd.h>
/* (musl's __stack_chk_fail stops the program by a fault) */
static void fault(int s) { write(1, "noticed\n", 8); _exit(0); }
static long call(void *f, long a, long b, unsigned long *left) {
  long r; unsigned long d;
  __asm__ volatile("leaq -128(%%rsp), %%rsp\nxorl %%eax, %%eax\nxorl %%ecx, %%ecx\nxorl %%edx, %%edx\nxorl %%r8d, %%r8d\nxorl %%r9d, %%r9d\nxorl %%r10d, %%r10d\nxorl %%r11d, %%r11d\ncall *%%rbx\n"
    "orq %%rcx, %%rdx\norq %%rsi, %%rdx\norq %%rdi, %%rdx\norq %%r8, %%rdx\norq %%r9, %%rdx\norq %%r10, %%rdx\norq %%r11, %%rdx\nleaq 128(%%rsp), %%rsp\n"
    : "=a"(r), "=d"(d), "+D"(a), "+S"(b) : "b"(f) : "rcx", "r8", "r9", "r10", "r11", "memory", "cc");
  *left = d; return r;
}
#endif
/* two callees of an assembler's writing, that leave something behind */
extern const int gccs_rule; long poured(long, long), dyed(long, long);
#ifdef __aarch64__
__asm__(".text\n.globl pour\npour: mov x16, #7\nmov x17, #8\nret\n.globl dye\ndye: mov x12, #7\nmov x13, #8\nret\n");
#else
__asm__(".text\n.globl pour\npour: movl $8, %r11d\nret\n.globl dye\ndye: movl $7, %r11d\nret\n");
#endif
int main(void) {
  static const char coats[64] = "the quick brown fox jumps over the lazy dog, twice a day, ever"; long at[2]; unsigned long left;
  for (long n = 0; n <= 16; n += 4) printf("%ld ", hang(coats, n));
  for (long a = -3; a < 9; a += 4) {
    long r = call(count, a, 6, &left); printf("| %ld %lx", r, left); r = call(early, a, 5, &left); printf(" %ld %lx", r, left); printf(" %ld", lend(a));
    r = call(store, (long) at, a, &left); printf(" %lx %lx %ld %ld", r, left, at[0], at[1]); struct pair p = both(a, 4); printf(" %ld %ld %ld ", p.coat, p.hat, skipped(a, 2));
  }
  { long r = call(poured, 3, 4, &left); printf("poured %ld %lx", r, gccs_rule ? left : 0); r = call(dyed, 3, 4, &left); printf(" dyed %ld %lx | ", r, gccs_rule ? left : 0); }
  printf("%ld %ld\n", begin(5), hang(coats, 9));
#ifndef __aarch64__
  signal(SIGSEGV, fault); signal(SIGILL, fault); signal(SIGABRT, fault); fflush(stdout);
#endif
  hang(coats, 40); printf("nothing noticed\n");
  return 0;
}
