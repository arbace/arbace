// cpp-reversed-1227: a relational operator by a reversed operator<=> is 0 @ (y <=> x), one call of the category's operator
// ([over.match.oper]/8), as g++ and clang++; it had been (0 <=> (y <=> x)) @ 0. The names called are what the forms' record holds.
#include <compare>
#include <cstdio>
struct W { int v; friend std::strong_ordering operator<=>(const W &a, int o) { return a.v <=> o; } };
struct P { double v; std::partial_ordering operator<=>(double o) const { return v <=> o; } };
template <class A, class B> bool less(A &&a, B &&b) { return static_cast<A &&>(a) < static_cast<B &&>(b); }
int main() {
  W w{3}; P p{0.5}, n{__builtin_nan("")};
  std::printf("%d%d%d%d\n", 1 < w, 5 < w, 3 <= w, 3 > w);
  std::printf("%d%d%d%d\n", 1.0 > p, 0.5 >= p, 0.0 > p, 1.0 < n || 1.0 >= n);
  std::printf("%d%d%d\n", less(1, w), less(w, 1), less(3, w));
}
