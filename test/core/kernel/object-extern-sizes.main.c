/* object-extern-sizes.c's harness, plain C: each function at each index. Arbace's own, EPL-1.0. */
#include <stdio.h>
struct jar { int full, grams; } shelf[4] = { { 1, 100 }, { 0, 250 }, { 1, 500 }, { 0, 750 } };
unsigned char tag[6] = "jar-7"; int bins[5] = { 3, 1, 4, 1, 5 };
int near(int), far(int), early(int), late(int), early2(int), one(int), two(int);
void fill(int, int);
const unsigned char *last(void);
int main(void) {
  for (int i = 0; i < 4; i++) printf("%d %d\n", near(i), far(i));
  fill(3, 33); fill(1, 11);
  for (int i = 0; i < 4; i++) printf("%d %d\n", near(i), far(i));
  for (int i = 0; i < 5; i++) printf("%d %d %d %d %d\n", early(i), late(i), early2(i), one(i), two(i));
  printf("%d\n", (int)(last() - tag));
  return 0;
}
