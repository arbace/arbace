// Two function parameter packs in one parameter list, the class's own and the template's, as <tuple>'s __tuple_concater has them
// ([temp.variadic]/4-5); and one function's name converted to a class by its constructor ([conv.func] with [over.best.ics]/4).
extern "C" int printf(const char *, ...);
template <class R, class... Tp> struct cat;
template <class R> struct cat<R> { template <class... U> static constexpr R go(U &&...u) { return R{u...}; } };
template <class R, class T, class... Tp> struct cat<R, T, Tp...> {
  template <class... U> static constexpr R go(T &&t, Tp &&...tp, U &&...u) {
    return cat<R, Tp...>::go(static_cast<Tp &&>(tp)..., static_cast<U &&>(u)..., t.a, t.b);
  }
};
struct P { int a, b; };
struct R { int v[6]; };
template <class... T> struct G {
  template <class... U> static int n(T... t, U... u) { return 10 * (int)sizeof...(t) + (int)sizeof...(u) + (t + ... + 0) * 100 + (u + ... + 0) * 1000; }
};
int h(int a) { return a + 2; }
struct H { int (*p)(int); H(int (*q)(int)) : p(q) {} };
int call(H x) { return x.p(4); }
int refd(const H &x) { return x.p(5); }
int main() {
  R r = cat<R, P, P, P>::go(P{1, 2}, P{3, 4}, P{5, 6});
  printf("%d%d%d%d%d%d\n", r.v[0], r.v[1], r.v[2], r.v[3], r.v[4], r.v[5]);
  printf("%d %d %d %d\n", G<int, int>::n(1, 2, 3, 4, 5), G<int>::n(1), G<>::n(1, 2), G<int, int, int>::n(1, 2, 3, 4));
  printf("%d %d %d\n", call(h), call(&h), refd(h));
}
