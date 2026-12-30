/* Our own writing. */
#include <stdio.h>
extern const int gccs_rule; void pour(void); long direct(long, long), by_way(void (*)(void), long), none(long, long);
struct crate { char goods[1203]; }; void carried(struct crate *, const struct crate *);
/* an assembler's callee, that leaves something behind */
__asm__(".text\n.globl pour\npour: mov x16, #7\nmov x17, #8\nret\n");
static long call(void *f, long a, long b, unsigned long *left) {
  register long x0 __asm__("x0") = a, x1 __asm__("x1") = b, x19 __asm__("x19") = (long) f; register unsigned long x2 __asm__("x2");
  __asm__ volatile("mov x16, #0x40\nmov x17, #0x80\nmov x5, #0\nblr x19\norr x2, x16, x17\norr x2, x2, x5\n" : "+r"(x0), "+r"(x1), "=r"(x2) : "r"(x19)
    : "x3", "x4", "x5", "x6", "x7", "x8", "x9", "x10", "x11", "x12", "x13", "x14", "x15", "x16", "x17", "x30", "memory", "cc");
  *left = x2; return x0;
}
int main(void) {
  unsigned long left; long r = call(direct, 3, 4, &left); printf("%ld %lx ", r, gccs_rule ? left : 0);
  r = call(by_way, (long) pour, 4, &left); printf("%ld %lx ", r, gccs_rule ? left : 0); r = call(none, 3, 4, &left); printf("%ld ", r);
  static struct crate a, b; for (int i = 0; i < 1203; i++) b.goods[i] = i * 7 + 1; call(carried, (long) &a, (long) &b, &left);
  long same = 0; for (int i = 0; i < 1203; i++) same += a.goods[i] == b.goods[i]; printf("%ld %lx\n", same, gccs_rule ? left : 0);
  return 0;
}
