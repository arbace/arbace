/* object-retaddr-forward.c's hosted harness (core-kernel c2r-objects-judge): each call written in assembly, so that the address after it has a
   name. An address is never printed, only what it equals. Arbace's own, EPL-1.0. */
#include <stdio.h>
typedef void *P;
#define CALL(f) __asm__(".text\n.globl at_" #f "\nat_" #f ": sub $8, %rsp\n call " #f "\n.globl " #f "_at\n" #f "_at: add $8, %rsp\n ret\n"); extern char f##_at[]; P at_##f(long, long)
CALL(borrow); CALL(keep_longer); CALL(reader); CALL(student); CALL(family); CALL(visitor); CALL(form); CALL(newcomer);
__asm__(".globl at_letters\nat_letters: sub $8, %rsp\n call letters\n.globl letters_at\nletters_at: add $8, %rsp\n ret\n"); extern char letters_at[]; void at_letters(int *, int);
__asm__(".globl at_nudge\nat_nudge: sub $8, %rsp\n call nudge\n.globl nudge_at\nnudge_at: add $8, %rsp\n ret\n"); extern char nudge_at[]; void at_nudge(int *);
__asm__(".globl at_counter\nat_counter: sub $8, %rsp\n call *counter(%rip)\n.globl counter_at\ncounter_at: add $8, %rsp\n ret\n"); extern char counter_at[]; P at_counter(long, long);
extern P (*const counter)(long, long);
static long lent; static P asked[8]; static int letters_sent;
P lend(long book, long days, int desk, P who, _Bool late) { lent = book * 1000 + days * 10 + desk + late; return who; }
void remind(int *card, unsigned long size, P who) { asked[letters_sent++ & 7] = who; *card += (int)size; }
long shelf(long n) { return n & 7; }
long names = 1, streets = 2, towns = 3, years = 4, fines = 5, loans = 6, seats = 7;
P enrol(long book, long a, long b, long c, long d, long e, long f, long g, P who) { lent = book + a + b * 2 + c * 3 + d * 4 + e * 5 + f * 6 + g * 7; return who; }
int main(void) {
#define EQ(f, a, b) do { P p = at_##f(a, b); printf(#f " %d %ld\n", p == (P)f##_at, lent); } while (0)
  EQ(borrow, 3, 9); EQ(keep_longer, 4, 0); EQ(reader, 5, 0); EQ(student, 6, 0); EQ(student, 1, 0); EQ(family, 7, 0); EQ(visitor, 8, 0); EQ(counter, 2, 5); EQ(form, 8, 0); EQ(newcomer, 9, 0);
  int cards[3] = { 1, 2, 3 };
  at_letters(cards, 3); at_nudge(cards);
  printf("%d %d %d %d, %d\n", asked[0] == (P)letters_at, asked[1] == (P)letters_at, asked[2] == (P)letters_at, asked[3] == (P)nudge_at, cards[0] + cards[1] + cards[2]);
  return 0;
}
