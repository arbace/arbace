// cpp-list-elision-1224: list-initialization of a class that is no aggregate from a prvalue of itself makes no other object (CWG 2311, as g++ and clang++):
// `R r{mk()}` had moved once more. An initializer-list constructor goes first; an lvalue and an xvalue are copied and moved.
#include <initializer_list>
extern "C" int printf(const char *, ...);
int n; struct R { int k; R(int k) : k(k) { n += 1; } R(const R &o) : k(o.k) { n += 100; } R(R &&o) : k(o.k) { n += 1000; } ~R() { n += 10000; } }; R mk() { return R(1); } const R cmk() { return R(2); }
struct N { int k; explicit N(int k) : k(k) { n++; } N(N &&) = delete; }; N mn() { return N{3}; } struct H { R r; H() : r{mk()} {} }; struct D { R r{mk()}; }; struct A { R r; }; R ret() { return {mk()}; } int by(R r) { return r.k; }
struct IL { int k; IL(int k) : k(k) {} IL(const IL &o) : k(o.k) { n += 100; } IL(IL &&o) : k(o.k) { n += 1000; } IL(std::initializer_list<IL> l) : k(50 + l.size()) { n += 7; } }; IL mi() { return IL(4); }
template <class T, class F> int t(F f) { T x{f()}; return x.k; }
#define P(...) { n = 0; int r = 0; { __VA_ARGS__ } printf("%d %d\n", r, n); }
int main() {
  P(R r{mk()};) P(R r{R(1)};) P(R r = {mk()};) P(R *p = new R{mk()}; delete p;) P(R a[2] = {mk(), {mk()}};) P(R{mk()};) P(R r{cmk()};) P(H h;) P(D d;) P(A a{mk()};) P(A a{{mk()}};) P(R r = ret();) P(r = by({mk()});) P(r = by(R{mk()});)
  P(N x{mn()}; r = x.k;) P(N x = N{N{mn()}}; r = x.k;) P(R a(1); R b{a};) P(R a(1); R b{static_cast<R &&>(a)};) P(r = t<R>(mk);) P(r = t<N>(mn);) P(const R &x{mk()};) P(R x{r ? mk() : R(5)};) P(auto f = [x = R{mk()}] { return x.k; }; r = f();)
  P(IL x{mi()}; r = x.k;) P(IL x = {mi()}; r = x.k;)
}
