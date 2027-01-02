/* Our own writing: tiles.c's other side: rooms at a multiple of 4 that is none of 8, and of 8. */
#include <stdio.h>
struct tile { int x, y, z; }; struct row { struct tile t[5]; }; struct floor { struct row r[4]; int tail; };
void put(struct tile *, const struct tile *), along(struct row *, const struct row *), over(struct floor *, const struct floor *), wipe(struct tile *, struct row *, struct floor *); int shuffle(const struct floor *, int), both(struct tile *, int); void moved(struct row *, const struct row *, int);
void lent(const void *p, int n) { const int *b = p; for (int i = 0; i < n / 4; i++) printf("%d ", b[i]); printf("\n"); }
static int a[2][80] __attribute__((aligned(16)));
int main(void) {
  for (int i = 0; i < 80; i++) a[1][i] = i * i + 1;
  for (int i = 0; i < 4; i++) { int *to = a[0] + (i & 1), *from = a[1] + 2 + (i >> 1);
    over((struct floor *)to, (struct floor *)from); lent(a[0], 260); along((struct row *)(to + 3), (struct row *)from); put((struct tile *)(to + 20), (struct tile *)(from + 1)); lent(a[0], 100);
    printf("%d\n", shuffle((struct floor *)to, i & 1)); wipe((struct tile *)(to + 1), (struct row *)(to + 7), (struct floor *)(from + 9)); lent(a[0], 260); lent(a[1], 320); for (int k = 0; k < 80; k++) a[1][k] = k * 7 + i; }
  for (int n = 0; n < 2; n++) { moved((struct row *)(a[0] + 1), (struct row *)(a[1] + 1 + n), n); printf("%d\n", both((struct tile *)(a[0] + 61 + n), n)); lent(a[0], 320); }
  over((struct floor *)(a[1] + 1), (struct floor *)(a[1] + 1)); lent(a[1], 320); return 0;
}
