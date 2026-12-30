/* object-retaddr-variadic.c's hosted harness (core-kernel c2r-objects-judge): `via` calls F with six integer registers, eight floating ones, how many of these
   hold an argument in `al`, and N words of the stack, and leaves in `came` the address after its call. No address is printed. Arbace's own, EPL-1.0. */
#include <stdarg.h>
#include <stdio.h>
typedef unsigned long word;
word came, seen;
long via(void *f, const word *regs, const double *floats, const word *stack, long n, long used);
__asm__(".text\n.globl via\nvia:\n push %rbp\n mov %rsp, %rbp\n push %rbx\n push %rbx\n mov %rdi, %r10\n mov %rsi, %r11\n mov %r9, %rax\n"
        " lea 1(%r8), %rbx\n and $-2, %rbx\n shl $3, %rbx\n sub %rbx, %rsp\n"
        "1: test %r8, %r8\n je 2f\n dec %r8\n mov (%rcx,%r8,8), %rbx\n mov %rbx, (%rsp,%r8,8)\n jmp 1b\n"
        "2: movsd (%rdx), %xmm0\n movsd 8(%rdx), %xmm1\n movsd 16(%rdx), %xmm2\n movsd 24(%rdx), %xmm3\n movsd 32(%rdx), %xmm4\n movsd 40(%rdx), %xmm5\n movsd 48(%rdx), %xmm6\n movsd 56(%rdx), %xmm7\n"
        " lea 3f(%rip), %rbx\n mov %rbx, came(%rip)\n mov (%r11), %rdi\n mov 8(%r11), %rsi\n mov 16(%r11), %rdx\n mov 24(%r11), %rcx\n mov 32(%r11), %r8\n mov 40(%r11), %r9\n call *%r10\n"
        "3: lea -16(%rbp), %rsp\n pop %rbx\n pop %rbx\n pop %rbp\n ret\n"
        ".globl stir\nstir:\n mov $90, %eax\n mov $91, %edi\n mov $92, %esi\n mov $93, %edx\n mov $94, %ecx\n mov $95, %r8d\n mov $96, %r9d\n mov $97, %r10d\n mov $98, %r11d\n"
        " movd %eax, %xmm0\n movd %eax, %xmm1\n movd %eax, %xmm2\n movd %eax, %xmm3\n movd %eax, %xmm4\n movd %eax, %xmm5\n movd %eax, %xmm6\n movd %eax, %xmm7\n ret\n");
long weigh(const char *kinds, va_list l)
{
  long t = 0;
  for (; *kinds; kinds++) t = t * 7 + (*kinds == 'i' ? va_arg(l, int) : *kinds == 'l' ? va_arg(l, long) : *kinds == 'd' ? (long)(va_arg(l, double) * 4) : *va_arg(l, int *));
  return t;
}
struct quad { long v[4]; };
int not_mine(void);
#define EACH(X) X(tally) X(most) X(mixed) X(paired) X(spread) X(through) X(unread)
#define DECLARE(n) extern char n[];
EACH(DECLARE)
static void say(const char *n, void *f, const word *r, const double *d, long used, const word *s, long k) {
  seen = 0;
  long w = via(f, r, d, s, k, used);
  if (f == (void *)spread) w = w == (long)r[0];      /* a result in memory: its address */
  printf("%s: %ld, %s\n", n, w, seen == came ? "the way back" : seen ? "another" : "none");
}
#define SAY(f, used, d, k, s, ...) say(#f, f, (const word[8]){ __VA_ARGS__ }, (const double[8]) d, used, (const word[]) s, k)
#define S(...) { __VA_ARGS__ }
int main(void) {
  struct quad q; int five = 5, eleven = 11;
  word five_halves; { double x = 2.5; __builtin_memcpy(&five_halves, &x, 8); }
  SAY(tally, 0, S(0), 0, S(0), 2, (word)"");
  SAY(tally, 0, S(0), 0, S(0), 1, (word)"ilp", 3, -4, (word)&five);
  /* four in registers, and three on the stack */
  SAY(tally, 0, S(0), 3, S((word)&eleven, 78, -9), 1, (word)"ilpipil", 3, -4, (word)&five, 6);
  SAY(tally, 2, S(1.5, -2.25), 0, S(0), 1, (word)"dild", 3, -4);
  /* the floating ones run out too: the ninth stands between two of the others */
  SAY(tally, 8, S(1, 2, 3, 4, 5, 6, 7, 8), 3, S(77, five_halves, (word)&five), 1, (word)"iiiiddddddddldp", 1, 2, 3, 4);
  SAY(most, 0, S(0), 3, S(9, (word)&five, 10), 1, 2, 3, (word)"iilpl", 7, 8);
  SAY(mixed, 4, S(0.5, 1.5, 2.5, 3.5), 0, S(0), (word)"didl", 21, 22);
  SAY(paired, 0, S(0), 1, S((word)&eleven), 100, 30, (word)"iiip", 1, 2, 3);
  SAY(spread, 0, S(0), 0, S(0), (word)&q, 4, 21, 22, 23); printf("%ld %ld %ld %ld\n", q.v[0], q.v[1], q.v[2], q.v[3]);
  SAY(through, 0, S(0), 0, S(0), 6, 60);
  SAY(unread, 0, S(0), 0, S(0), 17);
  printf("not mine %d\n", not_mine());
  return 0;
}
