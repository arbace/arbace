// cpp-list-elision-1224: list-initialization from a prvalue of the same class makes no copy and no move: thirty-one shapes (a58e), g++ and clang++ alike.
#include <cstdio>
int n; struct R { int k; R(int k) : k(k) { n += 1; } R(const R &o) : k(o.k) { n += 100; } R(R &&o) : k(o.k) { n += 1000; } ~R() { n += 10000; } };
R mk() { return R(1); } R br() { return {R(1)}; } R rl() { return R{mk()}; } int by(R r) { return r.k; } int rf(const R &r) { return r.k; }
struct Ag { R r; int i; }; struct Mi { R r{mk()}; }; struct Ml { R r; Ml() : r{mk()} {} }; struct No { No(int) {} No(const No &) = delete; }; 
template <class T, class... A> T *make(A &&...a) { return new T{static_cast<A &&>(a)...}; } template <class T> void tm() { T t{T(2)}; T u = T{T{3}}; }
#define E(...) { n = 0; { __VA_ARGS__; } printf("%d %s\n", n, #__VA_ARGS__); }
int main() {
  E(R r{mk()}) E(R r{R(1)}) E(R r = R{R(1)}) E(R r = {mk()}) E(R *p = new R{mk()}; delete p) E(R a[1] = {mk()}) E(R a[1]{{mk()}}) E(R{mk()}) E(R r{R{R{1}}})
  E(R r = br()) E(R r = rl()) E(by({mk()})) E(by(R{mk()})) E(rf({mk()})) E(rf(R{mk()})) E(const R &r{mk()}) E(R &&r{mk()}) E(const R r{mk()}) E(static R r{mk()})
  E(Ag a{mk(), 1}) E(Ag a{{mk()}, 1}) E(Ag a{Ag{mk(), 1}}) E(Mi m) E(Ml m) E(tm<R>()) E(auto l = [r = R{mk()}] {}) E(R r{true ? mk() : R(2)}) E(try { throw R{mk()}; } catch (R &) {})
  E(R x(1); R r{x}) E(R x(1); R r{static_cast<R &&>(x)}) E(R *p = make<R>(R(1)); delete p)
  No x{No(1)}; No y = No{No{2}}; printf("not copyable\n");
}
