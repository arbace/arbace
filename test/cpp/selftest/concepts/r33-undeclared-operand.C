// { dg-do compile { target c++20 } }
// cpp-diff-6-1224: an undeclared name that is an operand of a template argument ([basic.lookup.unqual])
template <int N> struct il { static const int v = N; };
constexpr int a = 7;
il<a < undeclared> g1; // { dg-error "not declared" }
il<(a < undeclared)> g2; // { dg-error "not declared" }
il<a + undeclared> g3; // { dg-error "not declared" }
void f() { il<a < undeclared> k; } // { dg-error "not declared" }
struct M { static const int k = 2; int f() { return il<k + a>::v + il<a < k>::v; } };
template <int I, class T> struct Q { il<I + 1> x; il<I < a> y; il<(int)sizeof(T) + I> z; il<T::v + I> w; };
Q<1, il<4>> q;
