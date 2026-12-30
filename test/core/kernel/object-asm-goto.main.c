/* The harness of object-asm-goto.c: every way taken, the keys' branches turned by their entries. Arbace's own, EPL-1.0. */
#include <stdio.h>
#include <string.h>
#include <sys/mman.h>
struct key { int hits, on; };
extern struct key fast, slow;
struct turnout { int which, there, at; };
extern struct turnout __start_turnouts[], __stop_turnouts[];
int keyed(int), collatz(int), sum(const int *, int), tangled(int), stored(int), always(void);
/* every turnout of k becomes the other kind of instruction */
static void turn(struct key *k) {
  static const unsigned char straight[5] = { 0x66, 0x0f, 0x1f, 0x40, 0x01 };
  int n = 0;
  k->on = !k->on;
  for (struct turnout *t = __start_turnouts; t < __stop_turnouts; t++) {
    unsigned char *at = (unsigned char *)&t->at + t->at, jump[5] = { 0xe9 };
    int far = (int)((char *)&t->there + t->there - (char *)(at + 5));
    if ((char *)&t->which + t->which != (char *)k) continue;
    memcpy(jump + 1, &far, 4);
    if (memcmp(at, k->on ? straight : jump, 5)) printf("(not what stood here)");
    if (mprotect((void *)((long)at & -4096), 8192, PROT_READ | PROT_WRITE | PROT_EXEC)) return;
    memcpy(at, k->on ? jump : straight, 5);
    n++;
  }
  if (!n) printf("(no such key)");
}
int main(void) {
  static const int a[] = { 1, 2, 0, 4, 3, 0 }, b[] = { 5, 8, -4, 9 };
  printf("%d", keyed(4));
  turn(&slow); printf(" %d", keyed(4));
  turn(&fast); printf(" %d", keyed(4));
  turn(&slow); turn(&fast); printf(" %d\n", keyed(4));
  printf("%d %d %d\n", collatz(6), collatz(27), collatz(4096));
  printf("%d %d\n", sum(a, 6), sum(b, 4));
  for (int v = 1; v < 9; v++) printf("%d ", tangled(v));
  printf("\n%d %d %d\n", stored(9), stored(-9), always());
  return 0;
}
