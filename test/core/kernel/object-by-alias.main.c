/* object-by-alias.c's hosted harness (core-kernel c2r-objects-judge). Arbace's own, EPL-1.0. */
#include <stdio.h>
typedef int four __attribute__((__vector_size__(16)));
struct bits { unsigned int low : 5, high : 7; };
struct __attribute__((__packed__)) entry { unsigned char tag; struct bits in; };
int out_vector(four, int), out_weak(four, int), out_packed(struct entry, int), out_plain(long, int), other(int);
int main(void) {
  for (int i = 1; i < 4; i++) {
    four v = { i, 20, 300 + i, 4000 };
    struct entry e = { 200 + i, { i, 100 + i } };
    printf("%d %d %d %d %d\n", out_vector(v, i), out_weak(v, i), out_packed(e, i), out_plain(i * 5L, i), other(i));
  }
  return 0;
}
