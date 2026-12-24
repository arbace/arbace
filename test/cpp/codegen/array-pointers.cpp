// A pointer to an array gains its elements' qualifiers with no const above them ([conv.qual]/3, [basic.type.qualifier]/3), and a
// reference binds a temporary of a bit-field's value ([dcl.init.ref]/5.1). Its output is g++ 15.2's.
extern "C" int printf(const char *, ...);
int f(volatile int (*)[3]) { return 1; } int f(...) { return 2; } int g(const int (*)[2][3]) { return 1; } int g(...) { return 2; }
int h(volatile int (*)[2][3]) { return 1; } int h(...) { return 2; } int k(const int *(*)[2]) { return 1; } int k(...) { return 2; }
int m(const int *const (*)[2]) { return 1; } int m(...) { return 2; } int n(int *volatile (*)[2]) { return 1; } int n(...) { return 2; }
int o(volatile int (*const *)[3]) { return 1; } int o(...) { return 2; } int s(volatile int (**)[3]) { return 1; } int s(...) { return 2; }
struct M { int a[3]; }; int t(volatile int (M::*)[3]) { return 1; } int t(...) { return 2; }
int w(const int (*)[3]) { return 1; } int w(volatile int (*)[3]) { return 2; } int w(int (*)[3]) { return 3; } int x(const int (*)[3]) { return 1; } int x(const volatile int (*)[3]) { return 2; }
void arrays() { int a[3], b[2][3], *p[2], (*q)[3] = &a; printf("%d%d%d%d%d%d%d%d%d %d%d\n", f(&a), g(&b), h(&b), k(&p), m(&p), n(&p), o(&q), s(&q), t(&M::a), w(&a), x(&a));
  volatile int (*z)[3] = &a; printf("%d\n", z == &a); }
struct B { int x : 3; int y; unsigned z : 5; };
int e(const int &a) { return a; } int gr(int &&a) { return a; } int kr(const unsigned &) { return 1; } int kr(...) { return 2; }
template <class T> concept NC = requires(T t, void (*h)(int &)) { h(t.x); }; template <class T> concept NY = requires(T t, void (*h)(int &)) { h(t.y); };
int main() {
  arrays();
  B b{1, 2, 9}; const B c{3, 4, 7}; const int &r = b.x; b.x = 2; const int &q = b.y; b.y = 5; const unsigned &u = c.z;
  printf("%d%d%d %d%d %d%d%d %d%d\n", r, q, (int)u, e(b.x), e(c.x), gr(B{3, 4, 5}.x), kr(b.z), gr(static_cast<B &&>(b).x), NC<B>, NY<B>);
}
