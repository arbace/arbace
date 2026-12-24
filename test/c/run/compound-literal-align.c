/* ci-run verdict: exit 0. (c-pp-dg-1224) an alignment specifier of a compound literal, refused before, in a function, a loop and at file scope;
   and __builtin_convertvector given a type by its name, or a compound literal's vector, refused too. */
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
typedef int V __attribute__((vector_size(16))); typedef float F __attribute__((vector_size(16)));
struct S { char c; int i; };
static char *page = (alignas(256) char[3]){1, 2, 3};
static struct S *file = &(static alignas(64) struct S){4, 5};
#define AT(p, a) do { if ((uintptr_t)(p) % (a)) { printf("line %d: %d\n", __LINE__, (int)((uintptr_t)(p) % (a))); abort(); } } while (0)
static int sum(int d) {
  char pad = d; struct S *p = &(alignas(128) struct S){d, d + 1}; int *q = (alignas(32) int[]){d, 2, 3};
  AT(p, 128); AT(q, 32);
  return d ? p->i + q[0] + sum(d - 1) + pad : 0;
}
#define CV(v, T) __builtin_convertvector(v, T)
int main(void) {
  AT(page, 256); AT(file, 64);
  static_assert(/* the type's, gcc says */ alignof((alignas(32) int){1}) == 4 && alignof (int){1} == 4 && sizeof (alignas(8) char){1} == 1);
  V v = {1, -2, 3, 16777217}; F f = __builtin_convertvector(v, F), g = CV(v + v, F); V w = __builtin_convertvector(f, __typeof__(V));
  if (f[1] != -2.0f || g[2] != 6.0f || w[3] != 16777216) abort();
  if (__builtin_convertvector((V){1, 2, 3, 4}, F)[3] != 4.0f || (CV(((V){5, 6, 7, 8}), F)[0]) != 5.0f) abort();
  printf("%d %d %d\n", sum(5), page[2], file->i);
  return 0;
}
