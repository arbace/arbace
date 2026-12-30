/* The harness of object-asm-key.c: it calls everything, turns the forks of the keys that ask for it into jumps, and calls everything again.
   Arbace's own, EPL-1.0. */
#define _GNU_SOURCE
#include <stdio.h>
#include <string.h>
#include <sys/mman.h>

struct key { int on, hits; } other = { 1, 0 };
struct fork { int label, at; long key; };
struct place { int nop, number; };
extern struct fork __start_forks[], __stop_forks[];
extern struct place __start_places[], __stop_places[];
int first(int), second(int), third(int), again(int), choose(int), sums(void), own(int), count(void), hits(void), calls(int);
void notes(void);

static void round_of_calls(void) {
  printf("%d ", first(5));
  printf("%d ", second(6));
  printf("%d ", third(7));
  printf("%d ", again(8));
  printf("%d ", choose(3));
  printf("%d\n", sums());
}

int main(void) {
  round_of_calls();
  int forks = __stop_forks - __start_forks, turned = 0;
  for (struct fork *f = __start_forks; f < __stop_forks; f++) {
    long which = (long)&f->key + f->key;
    struct key *key = (struct key *)(which & -4);
    int inverse = (which & 2) != 0;
    if (!key->on == !inverse) continue;
    char *at = (char *)&f->at + f->at, *label = (char *)&f->label + f->label;
    int far = label - (at + 5);
    if (mprotect((void *)((long)at & -4096), 8192, PROT_READ | PROT_WRITE | PROT_EXEC)) return 3;
    at[0] = 0xe9;
    memcpy(at + 1, &far, 4);
    turned++;
  }
  printf("eight forks or more: %d, some turned: %d\n", forks >= 8, turned > 0);
  round_of_calls();
  printf("%d ", own(1));
  printf("%d ", own(2));
  printf("%d\n", count());
  notes();
  int sum = 0;
  for (struct place *p = __start_places; p < __stop_places; p++) if (*((unsigned char *)&p->nop + p->nop) == 0x90) sum += p->number;
  printf("%d\n", sum);
  printf("%d ", hits());
  printf("%d ", other.hits);
  printf("%d\n", calls(9));
  return 0;
}
