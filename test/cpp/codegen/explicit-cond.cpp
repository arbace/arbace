// conditionally explicit constructor templates (C++20's explicit(bool), [dcl.fct.spec]/3; cpp-explicit-1216): the condition
// substituted with the deduced arguments and evaluated ([temp.deduct.general]/7), a specialization explicit only when it is true;
// copy-initialization from the class's own type takes the converting constructors alone ([over.match.ctor]/1,
// [class.copy.init]), direct-initialization every constructor. Each constructor says which it is, so the run judges the choice:
// a false condition's template beats S(const S&) for a non-const lvalue, a true one's is dropped from copy-initialization and
// taken by direct-initialization; libstdc++'s C++23 pair(pair<U1, U2>&), explicit(!_S_convertible<U1&, U2&>()), the same.
// S's condition the text's evaluator reads (sizeof); P's and pair's a call that only the constant evaluator reads, which
// 15bd7412c's copy-initialization had counted explicit (P(const P&) and pair's trivial copy chosen). Judged 2026-12-16 against
// the pinned g++ 15.2.0's run (stdout sha256 prefix in the commit) and clang 23.1.6's IR (main's calls the same)
#include <cstdio>
#include <type_traits>
#include <utility>
template <class T> struct S {
  int k;
  S(int k) : k(k) {}
  S(const S& o) : k(o.k) { std::printf("S(const S&) %d\n", k); }
  template <class U> explicit(sizeof(U) > 4) S(S<U>& o) : k(o.k + 100) { std::printf("S(S<U>&) sizeof(U) %d, %d\n", (int)sizeof(U), k); }
};
// (the condition a call of a static constexpr member function template, as libstdc++'s pair's _S_convertible: the evaluator's, not
// the text's)
template <class T> struct P {
  T v;
  P(T v) : v(v) {}
  P(const P& o) : v(o.v) { std::puts("P(const P&)"); }
  template <class U> static constexpr bool fits() {
    if constexpr (std::is_convertible_v<U&, T>) return sizeof(U) <= 4;
    return false;
  }
  template <class U> explicit(!fits<U>()) P(P<U>& o) : v(o.v + 10) { std::puts("P(P<U>&)"); }
};
static int take(S<int> s) { return s.k; }
static int take_long(S<long> s) { return s.k; }
int main() {
  S<int> a(1);
  S<int> b = a;            // explicit(false): the template, S(S<U>&) for a non-const lvalue
  S<long> c(2);
  S<long> d = c;           // explicit(true): dropped, S(const S&)
  S<long> e(c);            // direct-initialization: the template
  const S<int> ca(3);
  S<int> f = ca;           // a const lvalue: S(const S&) either way
  int t = take(a);         // a parameter copy-initialized: the template
  int u = take_long(c);    // the copy constructor
  std::printf("%d %d %d %d %d %d %d\n", b.k, d.k, e.k, f.k, t, u, a.k + c.k);
  P<int> p1(4);
  P<int> p2 = p1;          // fits<int>() true, explicit(false): the template
  P<long> p3(5);
  P<long> p4 = p3;         // fits<long>() false, explicit(true): P(const P&)
  P<long> p5(p3);          // the template
  std::printf("%d %ld %ld\n", p2.v, p4.v, p5.v);
  std::pair<int, long> p(7, 8);
  std::pair<int, long> q = p;  // pair(pair<U1, U2>&), explicit(false)
  std::printf("%d %ld\n", q.first, q.second);
  return 0;
}
