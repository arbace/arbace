/* The harness of object-bytes-through.c. Arbace's own, EPL-1.0. */
#include <stdio.h>
#include <stdlib.h>
struct bars { int many; short tone; unsigned char beats[6], rests[6]; };
struct tune { long number; const struct bars *bars; };
long sung(const struct tune *); char *price_tag(long, unsigned); void asked_kept(void **, unsigned);
void *fetch(unsigned long n) { return calloc(1, n); }
void drop(void *p) { free(p); }
void note(long a, long b) { printf(" %ld,%ld", a, b); }
int main(void) {
  static const struct bars slow = { 3, 40, { 4, 2, 7 }, { 1, 0, 3 } }, quick = { 6, 9, { 1, 1, 5, 0, 1, 3 }, { 0, 2, 1, 1, 0, 1 } };
  struct tune all[] = { { 1, &slow }, { 2, &quick }, { 3, 0 } };
  for (int k = 0; k < 3; k++) printf(" = %ld\n", sung(&all[k]));
  char *tag = price_tag(9075, 10); printf(" = %s\n", tag); free(tag);
  tag = price_tag(-255, 16); printf(" = %s\n", tag); free(tag);
  tag = price_tag(1l << 40, 2); printf(" = %d\n", tag != 0);
  void *kept = all; asked_kept(&kept, 4); printf("\n");
  return 0;
}
