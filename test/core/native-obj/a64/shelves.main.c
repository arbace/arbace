/* Our own writing: shelves.c's other side. */
#include <stdio.h>
typedef struct { unsigned char lid, body, foot; } jar; typedef struct { unsigned char c[29]; } crock; typedef struct { short lid, rim, foot; } pot;
int kept(jar *, int), turned(jar *, int); void sorted(crock *, int); void given(jar *, crock *, int), written(jar *, pot *, int);
static void lent(const void *p, int n) { const unsigned char *b = p; for (int i = 0; i < n; i++) printf("%d ", b[i]); printf("\n"); }
jar made(int n) { return (jar){ n, n * 3, 200 }; } crock fired(int n) { crock r; for (int i = 0; i < 29; i++) r.c[i] = i * n + 1; return r; }
static unsigned char room[240] __attribute__((aligned(16)));
int main(void) {
  for (int o = 0; o < 4; o++) for (int n = 0; n < 3; n++) { printf("%d\n", kept((jar *)(room + o), n)); given((jar *)(room + 20 + o), (crock *)(room + 40 + o), n); printf("%d\n", turned((jar *)(room + 225 + o), n)); sorted((crock *)(room + 131 - o), 0); written((jar *)(room + 160 + o), (pot *)(room + 180 + o * 2), n); lent(room, 240); }
  return 0; }
