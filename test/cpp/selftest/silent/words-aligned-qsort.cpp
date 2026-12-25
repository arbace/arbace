// cpp-words-2-1224 (ab0c's j3): aligned functions given to qsort and called through a pointer, no address an integer, compiled
// (cf1e2e309f had refused them); g++'s and clang++'s output (<cstdlib> and <cstdio> as their two declarations: no library in
// the silent rows)
extern "C" void qsort(void *, unsigned long, unsigned long, int (*)(const void *, const void *));
extern "C" int printf(const char *, ...);
__attribute__((aligned(16))) int cmp(const void *a, const void *b) { return *(const int *)a - *(const int *)b; } __attribute__((aligned(64))) int hot(int x) { return x + 1; }
int main() { int a[4] = {3, 1, 4, 2}; qsort(a, 4, sizeof(int), cmp); int (*p)(int) = hot; printf("%d %d %d\n", a[0], a[3], p(1)); }
