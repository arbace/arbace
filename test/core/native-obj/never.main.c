/* Our own writing: never.c's other side. */
#include <stdio.h>
struct parcel { int grams, zone; struct parcel *next; };
int sack(const struct parcel *), overseas(int), next_zone(int *), counter(void);
int main(void) {
  struct parcel c = { 1999, 11, 0 }, b = { 40, 0, &c }, a = { 350, 3, &b };
  int zone = 2, first = next_zone(&zone), second = next_zone(&zone);
  printf("sacks %d %d %d\n", sack(&a), sack(&c), sack(0));
  printf("overseas %d, then %d and %d, now zone %d\n", overseas(120), first, second, zone);
  printf("at the counter %d\n", counter());
  return 0;
}
