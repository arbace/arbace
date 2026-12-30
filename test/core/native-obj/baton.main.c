/* Our own writing. */
#include <stdio.h>
extern const int gccs_rule; long one(long), two(long, long), four(long, long, long, long), by_way(long, long, long (*)(long, long)), turned(long, long), mixed(long, long, long), run2(long, long); void shout(long, long);
struct crowd { char seats[1203]; }; void seated(struct crowd *, const struct crowd *);
long cheers;
#ifdef __aarch64__
__asm__(".text\n.globl run1\nrun1: add x0, x0, #7\nret\n.globl run2\nrun2: sub x0, x0, x1\nret\n.globl run4\nrun4: add x0, x0, x1\neor x0, x0, x2\nsub x0, x0, x3\nret\n"
  ".globl cheer\ncheer: adrp x9, cheers\nadd x9, x9, :lo12:cheers\nldr x10, [x9]\nadd x10, x10, x0\neor x10, x10, x1\nstr x10, [x9]\nmov x9, #0\nmov x10, #0\nmov x0, #0\nret\n");
/* (every callee here is an assembler's, and leaves its arguments as they came) f(a, b, c, d) with every other register a call may change cleared before; *left what they hold after it, x0 aside */
static long call(void *f, long a, long b, long c, long d, unsigned long *left) {
  register long x0 __asm__("x0") = a, x1 __asm__("x1") = b, x19 __asm__("x19") = (long) f; register long x2 __asm__("x2") = c, x3 __asm__("x3") = d;
  __asm__ volatile("mov x4, #0\nmov x5, #0\nmov x6, #0\nmov x7, #0\nmov x8, #0\nmov x9, #0\nmov x10, #0\nmov x11, #0\nmov x12, #0\nmov x13, #0\nmov x14, #0\nmov x15, #0\nmov x16, #0\nmov x17, #0\n"
    "blr x19\norr x2, x2, x1\norr x2, x2, x3\norr x2, x2, x4\norr x2, x2, x5\norr x2, x2, x6\norr x2, x2, x7\norr x2, x2, x8\norr x2, x2, x9\norr x2, x2, x10\norr x2, x2, x11\norr x2, x2, x12\norr x2, x2, x13\norr x2, x2, x14\n"
    "orr x2, x2, x15\norr x2, x2, x16\norr x2, x2, x17\n" : "+r"(x0), "+r"(x1), "+r"(x2), "+r"(x3) : "r"(x19) : "x4", "x5", "x6", "x7", "x8", "x9", "x10", "x11", "x12", "x13", "x14", "x15", "x16", "x17", "x30", "memory", "cc");
  *left = x2; return x0;
}
#else
__asm__(".text\n.globl run1\nrun1: leaq 7(%rdi), %rax\nret\n.globl run2\nrun2: movq %rdi, %rax\nsubq %rsi, %rax\nret\n.globl run4\nrun4: leaq (%rdi,%rsi), %rax\nxorq %rdx, %rax\nsubq %rcx, %rax\nret\n"
  ".globl cheer\ncheer: addq %rdi, cheers(%rip)\nxorq %rsi, cheers(%rip)\nxorl %eax, %eax\nret\n");
static long call(void *f, long a, long b, long c, long y, unsigned long *left) {
  long r; unsigned long d = c; long e = y;
  __asm__ volatile("leaq -128(%%rsp), %%rsp\nxorl %%eax, %%eax\nxorl %%r8d, %%r8d\nxorl %%r9d, %%r9d\nxorl %%r10d, %%r10d\nxorl %%r11d, %%r11d\ncall *%%rbx\n"
    "orq %%rcx, %%rdx\norq %%rsi, %%rdx\norq %%rdi, %%rdx\norq %%r8, %%rdx\norq %%r9, %%rdx\norq %%r10, %%rdx\norq %%r11, %%rdx\nleaq 128(%%rsp), %%rsp\n"
    : "=a"(r), "+d"(d), "+c"(e), "+D"(a), "+S"(b) : "b"(f) : "r8", "r9", "r10", "r11", "memory", "cc");
  *left = d; return r;
}
#endif
#define LEFT (gccs_rule ? left : 0)
int main(void) {
  static struct crowd here, there; unsigned long left;
  for (int i = 0; i < 1203; i++) there.seats[i] = i * 7;
  for (long a = -2; a < 9; a += 5) {
    long r = call(one, a, 0, 0, 0, &left); printf("%ld %lx | ", r, LEFT); r = call(two, a, 6, 0, 0, &left); printf("%ld %lx | ", r, LEFT);
    r = call(four, a, 12, 13, 14, &left); printf("%ld %lx | ", r, LEFT); call(shout, a, 3, 0, 0, &left); printf("%ld %lx | ", cheers, LEFT);
    r = call(by_way, a, 5, (long) run2, 0, &left); printf("%ld %lx | ", r, LEFT); r = call(turned, a, 9, 0, 0, &left); printf("%ld %lx | ", r, LEFT);
    r = call(mixed, a, 4, a, 0, &left); printf("%ld %lx\n", r, LEFT); }
  call(seated, (long) &here, (long) &there, 0, 0, &left); long s = 0; for (int i = 0; i < 1203; i++) s = s * 3 + here.seats[i]; printf("%ld\n", s); /* (the library's own copy leaves what it will) */
  return 0;
}
