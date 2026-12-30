/* object-table.c's hosted harness (core-kernel c2r-objects-judge). Arbace's own, EPL-1.0. */
#include <stdio.h>
#include <string.h>
int run(int, int), room_left(void), cell(int, int), calls(int); void change(int);
extern double real[40]; extern char room[96], third[60]; extern int *stops[32], half[8], brief[6];
struct deep { int lead; union { int words[25]; char bytes[100]; } u; struct { short code; char pad; long wide; } row[50]; };
extern struct deep deep;
struct head { struct head *next, *prev; };
extern struct head heads[24];
static void bytes(const void *p, unsigned long n) { unsigned long h = 5381; for (unsigned long i = 0; i < n; i++) h = h * 33 ^ ((const unsigned char *)p)[i]; printf("%016lx\n", h); }
int main(void) {
  for (int i = 0; i < 200; i++) printf("%d ", run(i, 50));
  change(8); printf("\n%d %d %d\n", run(8, 1), run(9, 1), room_left());
  bytes(real, sizeof real); bytes(room, sizeof room); bytes(third, sizeof third); bytes(half, sizeof half); bytes(brief, sizeof brief);
  bytes(&deep.u, sizeof deep.u);
  for (int i = 0; i < 50; i++) printf("%d %d %ld ", deep.row[i].code, deep.row[i].pad, deep.row[i].wide);
  printf("\n%d", deep.lead);
  for (int i = 0; i < 20; i++) for (int j = 0; j < 30; j++) printf(" %d", cell(i, j));
  printf("\n");
  for (int i = 0; i < 24; i++) printf("%d,%d ", heads[i].next ? (int)(heads[i].next - heads) : -1, heads[i].prev ? (int)(heads[i].prev - heads) : -1);
  for (int i = 0; i < 32; i++) printf("%d ", stops[i] ? *stops[i] : -7);
  for (int i = 0; i < 70; i++) printf("%d ", calls(i));
  printf("\n%zu\n", strlen(room));
  return 0;
}
