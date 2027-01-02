/* Our own writing: slabs.c's other side: rooms that stand at a multiple of 4, of 2 and of 1 alone. */
#include <stdio.h>
#include <string.h>
typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32; typedef unsigned long u64;
struct edge { u32 a, b, c; }; struct slab { u32 weight; struct edge side; u16 cut; }; struct chip { u16 a, b, c; }; struct dust { char grain[7]; }; struct yard { u32 rows[50]; };
union face { u32 tone[3]; u16 half[5]; };
void lay(struct slab *, const struct slab *), turn(struct edge *, int, int), sweep(struct chip *, const struct chip *, struct dust *, const struct dust *), haul(struct yard *, const struct yard *), piece(int), clear(struct yard *, struct dust *, union face *);
int name(int), sign(int, struct chip *), over(int, const struct slab *), pick(int); u32 count(const struct yard *);
void lent(const void *p, int n) { const u8 *b = p; for (int i = 0; i < n; i++) printf("%d ", b[i]); printf("\n"); }
void spell(char *w, int n) { lent(w, n); w[0] = 'A'; w[12] = 'z'; }
static u32 room[2][64] __attribute__((aligned(16)));
int main(void) {
  u8 *a = (u8 *)room[0], *b = (u8 *)room[1]; for (int i = 0; i < 256; i++) b[i] = i * 7 + 1;
  lay((struct slab *)(a + 4), (struct slab *)(b + 12)); lent(a, 28);
  haul((struct yard *)(a + 4), (struct yard *)(b + 4)); lent(a, 208);
  turn((struct edge *)(a + 4), 0, 1); turn((struct edge *)(a + 4), 2, 2); turn((struct edge *)(a + 4), 3, 0); lent(a, 60);
  sweep((struct chip *)(a + 2), (struct chip *)(b + 6), (struct dust *)(a + 9), (struct dust *)(b + 3)); lent(a, 28);
  printf("%d %d\n", name(0), name(12)); printf("%d\n", sign(3, (struct chip *)(b + 2))); piece(9); printf("%d\n", over(6, (struct slab *)(b + 4)));
  printf("%u\n", count((struct yard *)(b + 4))); printf("%d %d\n", pick(1), pick(2));
  clear((struct yard *)(a + 4), (struct dust *)(b + 5), (union face *)(b + 20)); lent(a, 210); lent(b, 40);
  return 0;
}
