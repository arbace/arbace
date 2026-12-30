/* object-shim-names.c's hosted harness (core-kernel c2r-objects-judge). Arbace's own, EPL-1.0. */
#include <stdio.h>
struct box { int carry; };
int swept(int), others(int), digest(long), plain(struct box *, int), add_more(int), added(int), room_of(int), laid(int), warmer(void);
int main(void) {
  struct box b = { 40 };
  printf("%d %d ", digest(1000), digest(-250)); printf("%d\n", plain(&b, 2));
  printf("%d ", swept(5)); printf("%d ", swept(0)); printf("%d ", others(3)); printf("%d\n", others(3));
  printf("%d ", added(1)); printf("%d ", add_more(4)); printf("%d\n", added(2));
  printf("%d ", room_of(1)); printf("%d ", room_of(1)); printf("%d ", laid(2)); printf("%d ", warmer()); printf("%d\n", room_of(0));
  return 0;
}
