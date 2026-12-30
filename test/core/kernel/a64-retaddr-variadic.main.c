/* a64-retaddr-variadic.c's harness (doc/core/SPEC.md §15.36): `via` calls F with eight registers, N words of the stack and x8, and leaves in `came` the address
   after its call. a64-retaddr-variadic.out is gcc 15.2.0's. Arbace's own, EPL-1.0. */
#include <stdarg.h>
#include <stdio.h>
typedef unsigned long word;
word came, seen;
long via(void *f, const word *regs, const word *stack, long n, void *x8);
__asm__(".text\n.balign 4\n.globl via\nvia:\n stp x29, x30, [sp, -16]!\n mov x29, sp\n mov x10, x0\n mov x11, x1\n mov x8, x4\n add x14, x3, 1\n and x14, x14, -2\n sub sp, sp, x14, lsl 3\n"
        "1: cbz x3, 2f\n sub x3, x3, 1\n ldr x15, [x2, x3, lsl 3]\n str x15, [sp, x3, lsl 3]\n b 1b\n"
        "2: adr x9, 3f\n adrp x15, came\n str x9, [x15, :lo12:came]\n ldp x0, x1, [x11]\n ldp x2, x3, [x11, 16]\n ldp x4, x5, [x11, 32]\n ldp x6, x7, [x11, 48]\n blr x10\n"
        "3: mov sp, x29\n ldp x29, x30, [sp], 16\n ret\n"
        ".globl stir\nstir:\n mov x0, 90\n mov x1, 91\n mov x2, 92\n mov x3, 93\n mov x4, 94\n mov x5, 95\n mov x6, 96\n mov x7, 97\n mov x8, 98\n mov x9, 99\n mov x16, 100\n mov x17, 101\n ret\n");
long weigh(const char *kinds, va_list l)
{
  long t = 0;
  for (; *kinds; kinds++) t = t * 7 + (*kinds == 'i' ? va_arg(l, int) : *kinds == 'l' ? va_arg(l, long) : *va_arg(l, int *));
  return t;
}
struct quad { long v[4]; };
int not_mine(void);
#define EACH(X) X(tally) X(most) X(paired) X(spread) X(through) X(unread)
#define DECLARE(n) extern char n[];
EACH(DECLARE)
static void say(const char *n, void *f, const word *r, const word *s, long k, void *x8) {
  seen = 0;
  long w = via(f, r, s, k, x8);
  if (x8) { const struct quad *q = x8; printf("%s: %ld %ld %ld %ld", n, q->v[0], q->v[1], q->v[2], q->v[3]); } else printf("%s: %ld", n, w);
  printf(", %s\n", seen == came ? "the way back" : seen ? "another" : "none");
}
#define SAY(f, x8, k, s, ...) say(#f, f, (const word[8]){ __VA_ARGS__ }, (const word[]) s, k, x8)
#define S(...) { __VA_ARGS__ }
int main(void) {
  struct quad q; int five = 5, eleven = 11;
  SAY(tally, 0, 0, S(0), 2, (word)"");
  SAY(tally, 0, 0, S(0), 1, (word)"ilp", 3, -4, (word)&five);
  /* six in registers, and three on the stack */
  SAY(tally, 0, 3, S((word)&eleven, 78, -9), 1, (word)"ilpiilpil", 3, -4, (word)&five, 6, 7, 8);
  SAY(most, 0, 3, S(9, (word)&five, 10), 1, 2, 3, 4, 5, (word)"iilpl", 7, 8);
  SAY(paired, 0, 1, S((word)&eleven), 100, 30, (word)"iiillp", 1, 2, 3, 4, 5);
  SAY(spread, &q, 0, S(0), 4, 21, 22, 23);
  SAY(through, 0, 0, S(0), 6, 60);
  SAY(unread, 0, 0, S(0), 17);
  printf("not mine %d\n", not_mine());
  return 0;
}
