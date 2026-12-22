// Parameters without a name in front of a pointer and around it (C23 6.9.2p6): a fact's place counts them, the printed body has no
// operation for them (SPEC.md §15.7.2). From refs-go-1222.
// c2r-refs: unbuilt E0061 c2r drops a parameter without a name from the signature and not from the calls (c2r-left-1222's e2e0c1132)
// c2r-ref: second.p ref-mut
// c2r-ref: around.v slice
// c2r-ref: behind.q ref-mut
// c2r-ref: mixed.a ref
// c2r-ref: mixed.b ref-mut
// c2r-ref-safe: second around behind mixed
#include <stdio.h>
static int second(int, int *p) { *p += 1; return *p; }
static int around(int, const int *v, long) { return v[0] * 10 + v[1]; }
static int behind(const char *, int *q) { *q *= 2; return *q; }
static int mixed(const int *a, int, int *b) { *b += *a; return *b; }
int main(void) {
  int x = 1, y = 5, z = 6, w = 7, v[2] = {3, 4};
  printf("%d\n", second(9, &x)); printf("%d\n", around(8, v, 7L)); printf("%d\n", behind("s", &y)); printf("%d\n", mixed(&z, 0, &w));
  printf("%d %d %d %d\n", x, y, z, w);
  return 0;
}
