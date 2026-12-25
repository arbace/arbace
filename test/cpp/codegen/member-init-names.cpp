// A default member initializer is read in its class, not in the constructor's parameters or template parameters (10 for 3).
extern "C" int printf(const char *, ...);
int k = 3; constexpr int n = 4; struct P { char c[20]; }; struct Bs { int q = k; Bs(int k) {} Bs() {} };
struct S : Bs { int y = k; int z = n * 2; int w = [this] { return k + y; }(); int arr[2] = {k, y}; int u = sizeof(P); S(int k, long n) { struct P { char d[2]; }; } S(char *y) : S(7, 8) { this->z += this->y; } template <class P> S(P k, int) {} S(double k, double) : y(k) {} int m() { return k; } };
struct U { union { int a = k; long b; }; int c{k}; U(int k) {} };
int main() { S s(10, 20L), t((char *)0), v('a', 1), w(1.5, 2.5); S *ps[] = {&s, &t, &v, &w}; for (S *p : ps) printf("%d %d %d %d %d %d %d\n", p->q, p->y, p->z, p->w, p->arr[0], p->arr[1], p->u); U x(9); printf("%d %d\n", x.a, x.c); }
