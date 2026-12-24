// cpp-diff-3-1223, [over.ics.rank]/3.1: `{m}` of an object of the class itself for f(std::initializer_list<M>) beside f(M) or
// f(const M &): the initializer_list, had been refused as ambiguous.
#include <initializer_list>
extern "C" int printf(const char *, ...);
struct A { int x; A(int a = 4) : x(a) {} }; struct B : A { int y = 6; operator int() const { return 60; } };
struct D : B {}; struct M { int m; };
int k(std::initializer_list<M>) { return 1; } int k(M) { return 2; }
int l(std::initializer_list<B>) { return 1; } int l(const B &) { return 2; }
int o(std::initializer_list<B>) { return 1; } int o(B) { return 2; }
int r(std::initializer_list<A>) { return 1; } int r(M) { return 2; }
template <class T> int s(std::initializer_list<T>) { return 1; } template <class T> int s(T) { return 2; }
struct W { W(std::initializer_list<M>) : n(1) {} W(M) : n(2) {} int n; };
int main() {
  B b; D d; M m{1}; const M cm{2}; printf("%d %d %d %d %d", k({m}), k({cm}), k({m, m}), l({b}), l({d}));
  printf(" %d %d", o({b}), o({b, b})); printf(" %d %d %d\n", r({m}), s({m}), W{m}.n); }
