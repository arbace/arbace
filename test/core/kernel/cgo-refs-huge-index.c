// cgo's reference rungs (doc/core/SPEC.md §15.7.2): cfacts failing here (an index past long's range) leaves the program raised
// with nothing printed (Go pointers: off), the reason in its row; from the review of cfacts-1222 (its a23).
static int f(const int *p, int c) { return c ? p[18446744073709551615u] : p[0]; }
int main(void) { int a[3] = {1,2,3}; return f(a, 0) != 1; }
