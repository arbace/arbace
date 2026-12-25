// cpp-macro-heads-1225: a default member initializer had been read in the constructor's scope, its parameters hiding the global names (10 20 1)
extern "C" int printf(const char *, ...);
int k = 3; struct P { char c[20]; };
struct S { int y = k; int u = sizeof(P); S(int k) {} template <class P> S(P, long) {} };
int main() { S s(10), t('a', 1L); printf("%d %d %d\n", s.y, s.u, t.u); }
