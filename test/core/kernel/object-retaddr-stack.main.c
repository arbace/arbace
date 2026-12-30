/* object-retaddr-stack.c's hosted harness (core-kernel c2r-objects-judge): each call written in assembly, which copies the N words of its
   own stack arguments below the call, so that the address after it has a name. No address is printed. Arbace's own, EPL-1.0. */
#include <stdio.h>
typedef void *P;
struct three { char c[3]; };
struct two { long v; P from; };
struct wide { long a[4]; P from; };
#define CALL(f, n, pad) __asm__(".text\n.globl at_" #f "\nat_" #f ": sub $" #pad ", %rsp\n .rept " #n "\n push 8*" #n "+" #pad "(%rsp)\n .endr\n call " #f "\n.globl " #f "_at\n" #f "_at: add $8*" #n "+" #pad ", %rsp\n ret\n"); extern char f##_at[]
CALL(none, 0, 8); CALL(one, 1, 0); CALL(two, 2, 8); CALL(three, 3, 0); CALL(both, 1, 0); CALL(long_, 1, 0); CALL(real, 1, 0); CALL(hidden, 1, 0);
__asm__(".globl level\nlevel: mov %esp, %eax\n and $15, %eax\n ret\n");
P at_none(int, int, int, int, int, int), at_one(int, int, int, int, int, int, _Bool), at_two(int, int, int, int, int, int, short, struct three);
P at_three(int, int, int, int, int, int, unsigned char, double, long, float, unsigned);
struct two at_both(int, int, int, int, int, int, int);
__int128 at_long_(int, int, int, int, int, int, long);
double at_real(int, int, int, int, int, int, int);
struct wide at_hidden(int, int, int, int, int, int);
static P noted;
void note(P from) { noted = from; }
int main(void) {
  struct two t; struct wide w; __int128 l; double d;
  printf("none %d\n", at_none(1, 2, 3, 4, 5, 6) == none_at);
  printf("one %d\n", at_one(1, 2, 3, 4, 5, 6, 1) == one_at);
  printf("two %d\n", at_two(1, 2, 3, 4, 5, 6, -7, (struct three){ { 7, 8, 9 } }) == two_at);
  printf("three %d\n", at_three(1, 2, 3, 4, 5, 6, 200, 0.5, 8, 1.5f, 9) == three_at);
  t = at_both(1, 2, 3, 4, 5, 6, 7); printf("both %d %ld\n", t.from == both_at, t.v);
  l = at_long_(1, 2, 3, 4, 5, 6, -7); printf("long %d %ld %ld\n", noted == long__at, (long)(l >> 64), (long)l);
  d = at_real(1, 2, 3, 4, 5, 6, 7); printf("real %d %g\n", noted == real_at, d);
  w = at_hidden(1, 2, 3, 4, 5, 6); printf("hidden %d %ld %ld %ld %ld\n", w.from == hidden_at, w.a[0], w.a[1], w.a[2], w.a[3]);
  return 0;
}
