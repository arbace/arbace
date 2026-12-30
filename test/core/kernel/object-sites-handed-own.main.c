/* The harness of object-sites-handed-own.c: the sizes handed to `carry`, what `look` counts and the bytes of the array. Arbace's own, EPL-1.0. */
#include <stdio.h>
#include <string.h>
struct barn { unsigned doors; int hands; };
struct load { long sacks[3]; };
struct cart { long wheels; struct load *top; };
struct crate { long mark; char eggs[8]; long tail; };
int stow_first(struct barn *), stow_given(struct barn *, struct cart *), stow_turn(struct barn *, struct crate *, unsigned);
static long pool[8]; static int looks;
int look(struct barn *b) { looks++; return b->doors & 1; }
void *fetch(unsigned long n) { printf("fetch %lu\n", n); return pool; }
void carry(void *p, unsigned long n) { printf("carry %lu\n", n); memset(p, 7, n); }
int main(void) {
  struct barn open = { 0, 5 }, shut = { 1, 6 }; struct cart c = { 4, 0 }; struct crate k; memset(&k, 0, sizeof k);
  printf("%d %d\n", stow_first(&open), stow_first(&shut));
  printf("%d %d %d\n", stow_given(&open, &c), stow_given(&shut, &c), c.top == (void *)pool);
  printf("%d %d\n", stow_turn(&open, &k, 7), stow_turn(&shut, &k, 1));
  for (int i = 0; i < 8; i++) printf("%d", k.eggs[i]);
  printf(" %d\n", looks); return 0; }
