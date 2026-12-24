// cpp-diff-3-1223: a pointer to an array converts to one of more qualified elements, [conv.qual]/3 with [basic.type.qualifier]/3; a const
// reference to a bit-field binds a temporary; and a conversion function called by its qualified name.
extern "C" int printf(const char *, ...);
#define P(e) printf("%d %s\n", (int)(e), #e)
#define TR(a, b) P(__is_convertible(a, b))
namespace pointer {
int f(volatile int (*p)[3]) { return (*p)[1]; } void run() { int a[3] = {1, 2, 3}; printf("%d\n", f(&a)); }
}
namespace arrays {
int f(volatile int (*)[3]) { return 1; } int f(...) { return 2; } int f2(const int (*)[3]) { return 1; } int f2(...) { return 2; }
int g(volatile int (&)[3]) { return 1; } int g(...) { return 2; } int h(volatile int (*)[2][3]) { return 1; }
int h(...) { return 2; } int k(const int (*)[2][3]) { return 1; } int k(...) { return 2; }
int m(const volatile int (*)[3]) { return 1; } int m(...) { return 2; } struct A { int d[3]; };
int n(volatile int (A::*)[3]) { return 1; } int n(...) { return 2; } int o(volatile int (*)[]) { return 1; } int o(...) { return 2;
}
void run() { int a[3], b[2][3]; const int c[3] = {};
printf("%d%d%d%d%d%d%d%d%d\n", f(&a), f2(&a), g(a), h(&b), k(&b), m(&a), m(&c), n(&A::d), o(&a)); volatile int (*p)[3]; p = &a;
volatile int (*q)[3] = b; printf("%d%d%d\n", p == &a, q == b, (int)requires { static_cast<volatile int (*)[3]>(&a); }); }
}
namespace traits {
typedef int I3[3]; typedef const int C3[3]; typedef volatile int V3[3]; typedef const volatile int W3[3];
int r(const int (*)[3]) { return 1; } int r(volatile int (*)[3]) { return 2; }
template <class T> int det(T x) { return requires { r(x); }; }
int q(const int (*)[3]) { return 1; } int q(const volatile int (*)[3]) { return 2; } int w(const int (&)[3]) { return 1; }
int w(volatile int (&)[3]) { return 2; } template <class T> int dw() { return requires (T &x) { w(x); }; }
int y(int (&)[3]) { return 1; } int y(const int (&)[3]) { return 2; } int u(const int *) { return 1; }
int u(volatile int *) { return 2; } template <class T> int du(T x) { return requires { u(x); }; }
void run() { TR(I3 *, C3 *); TR(C3 *, I3 *); TR(C3 *, V3 *); TR(V3 *, C3 *); TR(V3 *, W3 *); TR(W3 *, V3 *); TR(I3 **, C3 **);
TR(I3 &, C3 &); TR(C3 &, V3 &); TR(V3 &, C3 &); TR(C3 &, W3 &); I3 a = {}; C3 c = {}; V3 v = {}; W3 x = {}; P(det(&a)); P(det(&c));
P(det(&v)); P(det(&x)); P(q(&a)); P(q(&c)); P(q(&v)); P(dw<I3>()); P(dw<C3>()); P(dw<V3>()); P(y(a)); P(y(c)); P(du(a)); P(du(c));
P(du(v)); }
}
namespace bit_field {
struct Bf { int a : 4; }; void run() { Bf f{-3}; const int &r = f.a; f.a = 1; printf("%d\n", r); }
}
namespace conversion_function {
struct A { operator int() const { return 4; } }; struct B : A { int f() { return A::operator int(); } };
void run() { printf("%d\n", B().f()); }
}
int main() { pointer::run(); arrays::run(); traits::run(); bit_field::run(); conversion_function::run(); }
