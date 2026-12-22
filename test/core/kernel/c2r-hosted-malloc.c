/* Queue 887's fix round (the non-author review's finding 1, its probe h1; doc/core/SPEC.md §15.3): a whole program (no harness:
   the hosted shape) replacing malloc and free with a bump allocator, as glibc's and musl's manuals allow, and using alloca and
   a VLA. In the hosted shape c2r prints the program's malloc and free as private Rust items under Rust symbols, so c2r_rt's
   own calls (alloca's and the VLA's blocks) reach musl's, and ci's alloca and VLA reach neither: reserved-lib applies in the
   TU shape only, and this program translates and runs as ci runs it ("9 0 16", "1", "4 1", status 0). Item 480: the pool is
   an array of unsigned long long, 8-aligned by its type, where it was a char array `aligned(16)`: since K3-S7 a static aligned
   over its type is not yet (aligned-bar: no Rust static carries it), and the bump allocator needs no more than 8 here.
   c2r-run: equal
   Arbace's own, EPL-1.0. */
#include <stdio.h>
#include <stddef.h>
static unsigned long long pool[512];
static size_t used;
static int frees;
void *malloc(size_t n) { void *p = (unsigned char *)pool + used; used += (n + 15) & ~(size_t)15; return p; }
void free(void *p) { (void)p; frees++; }
static int vla(int n) { int a[n]; for (int i = 0; i < n; i++) a[i] = i; return a[n - 1]; }
int main(void) {
  int *a = malloc(4 * sizeof *a);
  for (int i = 0; i < 4; i++) a[i] = i * i;
  printf("%d %d %zu\n", a[3], frees, used);
  free(a);
  printf("%d\n", frees);
  char *q = __builtin_alloca(3); q[0] = 5;
  printf("%d %d\n", vla(6) - q[0] + 4, frees);
  return 0;
}
