/* Our own writing (dup-key-1231): boxes.c's other side */
#include <stdio.h>
struct box { const struct box *inner; int eggs; char label[10]; };
int eggs_in (const struct box *); unsigned long room (struct box *, int);
int main (void) {
  struct box small = { 0, 4, "quail" }, middle = { &small, 600, "hen" }, big = { &middle, 1, "goose" };
  printf ("%d %d %d %lu\n", eggs_in (&small), eggs_in (&middle), eggs_in (&big), room (&big, 3));
  return 0;
}
