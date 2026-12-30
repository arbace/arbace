/* object-retaddr.c's hosted harness (core-kernel c2r-objects-judge): each call written in assembly, so that the address after it has a
   name. An address is never printed, only what it equals. Arbace's own, EPL-1.0. */
#include <stdarg.h>
#include <stdio.h>
typedef void *P;
struct one { unsigned long v; };
struct pair { long a; int b; };
struct wide { long a[4]; P from; };
/* at_F calls F with its own arguments; F_at is the address its call returns to */
#define CALL(f) __asm__(".text\n.globl at_" #f "\nat_" #f ": sub $8, %rsp\n call " #f "\n.globl " #f "_at\n" #f "_at: add $8, %rsp\n ret\n"); extern char f##_at[]
CALL(none); CALL(first); CALL(fifth); CALL(paired); CALL(memory); CALL(nothing); CALL(listed); CALL(twice); CALL(placed); CALL(through); CALL(calls); CALL(direct); CALL(holds);
/* one that copies N words of its own stack arguments below the call */
#define CALL_S(f, n, pad) __asm__(".text\n.globl at_" #f "\nat_" #f ": sub $" #pad ", %rsp\n .rept " #n "\n push 8*" #n "+" #pad "(%rsp)\n .endr\n call " #f "\n.globl " #f "_at\n" #f "_at: add $8*" #n "+" #pad ", %rsp\n ret\n"); extern char f##_at[]
CALL(sixth); CALL_S(seventh, 1, 0); CALL_S(eighth, 2, 8); CALL_S(stacked, 6, 8); CALL_S(before, 5, 0);
__asm__(".globl at_pointer\nat_pointer: sub $8, %rsp\n call *%rdi\n.globl pointer_at\npointer_at: add $8, %rsp\n ret\n");
extern char pointer_at[];
P at_none(void), at_first(int), at_fifth(long, char, void *, struct one, unsigned, double), at_paired(struct pair, long), at_listed(const char *, va_list), at_direct(void), at_holds(int);
P at_calls(void), at_pointer(P (*)(void)), calls(void);
struct wide at_memory(struct one), at_stacked(struct wide, int, int, int, int, int, int);
P at_sixth(int, int, int, int, int, int), at_seventh(int, int, int, int, int, int, signed char), at_eighth(int, int, int, int, int, int, int, char *), at_before(struct wide, int);
void at_nothing(void);
int at_twice(int);
unsigned long at_placed(int), at_through(void);
P (*pointer(void))(void);
static P noted;
void note(P from) { noted = from; }
static P list(const char *f, ...) { va_list ap; va_start(ap, f); P p = at_listed(f, ap); va_end(ap); return p; }
int main(void) {
  struct wide w = at_memory((struct one){ 5 });
  struct wide in = { { 10, 20, 30, 40 }, 0 };
  char eight = 0;
  P p;
  printf("none %d\n", at_none() == none_at);
  printf("first %d\n", at_first(7) == first_at);
  printf("fifth %d\n", at_fifth(1, 2, 0, (struct one){ 4 }, 5, 0.5) == fifth_at);
  printf("paired %d\n", at_paired((struct pair){ 1, 2 }, 3) == paired_at);
  printf("memory %d %ld %ld\n", w.from == memory_at, w.a[0], w.a[3]);
  printf("sixth %d\n", at_sixth(1, 2, 3, 4, 5, 6) == sixth_at);
  printf("seventh %d\n", at_seventh(1, 2, 3, 4, 5, 6, -7) == seventh_at);
  p = at_eighth(1, 2, 3, 4, 5, 6, 7, &eight); printf("eighth %d %d\n", p == eighth_at, eight);
  w = at_stacked(in, 1, 2, 3, 4, 5, 6); printf("stacked %d %ld %ld %ld %ld\n", w.from == stacked_at, w.a[0], w.a[1], w.a[2], w.a[3]);
  printf("before %d\n", at_before(in, 1) == before_at);
  at_nothing(); printf("nothing %d\n", noted == nothing_at);
  printf("listed %d\n", list("x", 9) == listed_at);
  printf("twice %d", at_twice(1)); printf(" %d\n", noted == twice_at);
  printf("placed %d\n", at_placed(40) == (unsigned long)placed_at);
  printf("through %d\n", at_through() == (unsigned long)through_at);
  p = at_calls(); printf("calls %d %d %d\n", p != calls_at, (char *)p > (char *)calls && (char *)p < (char *)calls + 64, p == noted);
  printf("pointer %d\n", at_pointer(pointer()) == pointer_at);
  printf("direct %d\n", at_direct() == direct_at);
  printf("holds %d\n", at_holds(6) == holds_at);
  return 0;
}
