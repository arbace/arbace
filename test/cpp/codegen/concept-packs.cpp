// A type-constraint whose concept ends in a pack ([temp.constr.decl]), and a lambda's requires-clause after its return type.
// Its output is g++ 15.2's.
extern "C" int printf(const char *, ...);
template <class A, class... B> concept OneOf = (__is_same(A, B) || ...);
template <class A, class... B> concept Alone = sizeof...(B) == 0;
template <class F, class... A> concept Inv = requires(F f, A... a) { f(a...); };
template <OneOf<int, char> T> int f(T) { return 1; }
template <class T> int f(T) { return 2; }
template <Alone T> int g(T) { return 3; }
template <Alone<int> T> int g(T) { return 4; }
template <class... X> struct P { template <OneOf<X...> T> int h(T) { return 5; } template <class T> int h(T) { return 6; } };
int main() {
  P<int, long> p; P<> e;
  printf("%d%d%d %d %d%d%d\n", f(1), f('c'), f(1L), g(1), p.h(1), p.h('c'), e.h(1));
  auto r = [](auto self, int k) -> int requires true { return k ? k + self(self, k - 1) : 0; };
  auto s = [](auto x) -> decltype(x + 1) requires(sizeof(x) < 8) { return x + 1; };
  printf("%d %d %d%d\n", r(r, 4), s(2), Inv<decltype(s), int>, Inv<decltype(s), long>);
}
