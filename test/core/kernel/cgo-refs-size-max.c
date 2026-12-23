// cgo's reference rungs (doc/core/SPEC.md §15.7.3): cfacts failing here ((size_t)-1) leaves the program raised with nothing
// printed (Go pointers: off), the reason in its row; from the review of cfacts-1222 (its d02).
#include <stddef.h>
static int f(const int *p, size_t n) { size_t best = (size_t)-1; for (size_t i = 0; i < n; i++) if (p[i] == 3) best = i; return best == (size_t)-1 ? 0 : p[best]; }
int main(void) { int a[4] = {1,2,3,4}; return f(a, 4) != 3; }
