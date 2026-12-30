/* Our own writing. */
#include <stdio.h>
struct kettle { int litres, heat; }; int boil(struct kettle *, int), pour(struct kettle *, int), lid(struct kettle *, int), scale(struct kettle *), cook(struct kettle *, int), spill(struct kettle *);
int here(int n) { printf("here %d\n", n); return n; }
int main(void) { struct kettle k = { 3, 20 }; int h = boil(&k, 2); printf("%d %d\n", h, scale(&k)); for (int i = 0; i < 9; i++) { int p = pour(&k, i); printf("%d %d\n", p, lid(&k, i)); } for (int i = 0; i < 4; i++) printf("%d\n", cook(&k, i));
  printf("%d\n", boil(&k, 9)); printf("%d\n", scale(&k)); printf("%d\n", spill(&k)); printf("%d %d\n", k.litres, k.heat); return 0; }
