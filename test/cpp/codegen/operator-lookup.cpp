// An operator's candidates ([over.match.oper]/3.2, [over.call.object]): the call of an object takes its class's operators only, never the
// enclosing class's `operator()(A &&...)` with the object as an argument (std::bind's _Bind); and an operator's unqualified lookup ignores
// member functions, so a class's own operator+ hides none outside it.
extern "C" int printf(const char *, ...);
struct M { int operator()(long) { return 1; } }; typedef int (*PF)(long); struct W { operator PF() const { return [](long) { return 5; }; } };
struct B { template <class... A> int operator()(A &&...) { return 2; } int g() { return M()(1); } int h() { return (*this)(1); } };
template <class T> struct C { template <class... A> int operator()(A &&...) { return 3; } int operator()(T, int) { return 4; } int g() { return T()(1); } };
struct D : B { int g() { return M()(1); } int k() { auto l = [](long x) { return (int)x; }; return l(7); } };
int calls() { B b; C<M> c; D d; printf("%d %d %d %d %d\n", b.g(), b.h(), c.g(), d.g(), d.k()); return 0; }
namespace a { struct N { int v; }; }
int operator+(a::N x, a::N y) { return x.v + y.v; } template <class T> int operator-(a::N x, T) { return x.v * 100; } int operator!(a::N) { return 77; }
struct P { int operator+(int) { return 0; } template <class T> int operator-(T) { return 1; } void operator!() {} template <class... A> int operator[](A &&...) { return 9; }
  int g() { a::N n{3}; return n + n; } int h() { a::N n{3}; return n - 1; } int i() { a::N n{1}; return !n; } int j() { return *this - 1; } };
struct S { int operator[](long) { return 5; } S *operator->() { return this; } int q = 6; S &operator=(int k) { q = k; return *this; } };
struct Q : P { int operator[](S) { return 8; } S operator->() { return S(); } int f() { S s; int r = s[1] * 10 + s->q; s = 4; return r * 10 + s.q; } };
int main() { calls(); P b; Q q; printf("%d %d %d %d %d\n", b.g(), b.h(), b.i(), b.j(), q.f()); }
