/* object-sites-sided.c's harness (core-kernel c2r-objects-judge): the fixture is refused by gcc and by c2r, so it says who calls and never runs. Arbace's own, EPL-1.0. */
#include <stdio.h>
void note(int n) { printf("note %d\n", n); }
int declares(int), comma(int), calls(int), watched(int), chosen(int), points(int), plain(int);
int main(void) { printf("%ld %ld %ld %ld %ld %ld %ld\n", (long)declares(3), (long)comma(3), (long)calls(3), (long)watched(3), (long)chosen(3), (long)points(3), (long)plain(3)); return 0; }
