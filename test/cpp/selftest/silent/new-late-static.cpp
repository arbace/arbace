extern "C" int printf(const char *, ...);
using sz = decltype(sizeof 0); struct P { char b[64]; }; P pool; void *operator new(sz, P *, long) { printf("L"); return pool.b; } struct Z { friend int adl(Z, long) { printf("l"); return 1; } };
template <class T> struct C { static int *sd; static int k; }; template <> struct C<Z> { static int *sd; static int k; }; int *C<Z>::sd = new (&pool, 1) int; int C<Z>::k = adl(Z(), 1);
template <> int *C<int>::sd = new (&pool, 1) int; template <> int C<int>::k = adl(Z(), 1); template <class T> int *v = nullptr; template <> int *v<int> = new (&pool, 1) int; template <class T> int u = 0; template <> int u<int> = adl(Z(), 1);
void *operator new(sz, P *, int) { printf("I"); return pool.b; } int adl(Z, int) { printf("i"); return 2; }
int main() { printf(" %d%d%d\n", C<Z>::k, C<int>::k, u<int>); }
