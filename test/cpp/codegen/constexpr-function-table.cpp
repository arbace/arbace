// cpp-headers-5-1224: a constant object made by a constexpr function that assigns: class objects by their implicit operator=, the addresses of
// functions among them; at namespace scope and as a class template's static member, where it had been refused, and a miniature of
// std::visit's table (visit).
extern "C" int printf(const char *, ...);
inline int g(int a) { return a + 1; } inline int h(int a) { return a * 2; } struct L { int (*d)(int); }; struct M { L arr[2]; }; struct I { int d; }; struct N { I arr[2]; };
namespace x1 { constexpr M f() { M m{}; m.arr[0].d = g; m.arr[1].d = &h; return m; } constexpr M t = f(); inline void run() { printf("%d %d\n", t.arr[0].d(1), t.arr[1].d(5)); } }
namespace x2 { constexpr N f() { N m{}; I x{3}; m.arr[0] = x; auto y = I{4}; m.arr[1] = y; return m; } constexpr N t = f(); inline void run() { printf("%d %d\n", t.arr[0].d, t.arr[1].d); } }
namespace x3 { constexpr void s(I &e, int v) { auto y = I{v}; e = y; } constexpr N f() { N m{}; s(m.arr[0], 1); s(m.arr[1], 2); return m; } constexpr N t = f(); inline void run() { printf("%d %d\n", t.arr[0].d, t.arr[1].d); } }
namespace x4 { constexpr void s(L &e, int (*v)(int)) { auto y = L{v}; e = y; } constexpr M f() { M m{}; s(m.arr[0], g); s(m.arr[1], &h); return m; } constexpr M t = f(); inline void run() { printf("%d %d\n", t.arr[0].d(1), t.arr[1].d(5)); } }
namespace x5 { template <class T> struct G { static constexpr M f() { M m{}; m.arr[0] = L{&g}; m.arr[1] = L{&h}; return m; } static constexpr M t = f(); }; inline void run() { constexpr auto &t = G<int>::t; printf("%d %d\n", t.arr[0].d(1), t.arr[1].d(5)); } }
namespace x6 { template <class T> struct G { static constexpr decltype(auto) inv(int v) { return v + (int)sizeof(T); } static constexpr auto f() { return L{&inv}; } static constexpr L t = f(); }; inline void run() { constexpr auto &t = G<int>::t; printf("%d\n", t.d(1)); } }
namespace visit {
template <unsigned long... I> struct seq {}; template <class T, unsigned long... D> struct MA;
template <class T> struct MA<T> { template <class> struct U { }; T data; constexpr const T &acc() const { return data; } };
template <class R, class V, class... Vs, unsigned long F, unsigned long... Rest> struct MA<R (*)(V, Vs...), F, Rest...> {
  using T = R (*)(V, Vs...); template <class... A> constexpr decltype(auto) acc(unsigned long i, A... r) const { return arr[i].acc(r...); } MA<T, Rest...> arr[F]; };
struct Var { int i; }; template <unsigned long N> int get(Var v) { return v.i * 10 + (int)N; }
template <class A, class S> struct Impl;
template <class R, class V, unsigned long... D, class... Vs, unsigned long... Is> struct Impl<MA<R (*)(V, Vs...), D...>, seq<Is...>> {
  using A = MA<R (*)(V, Vs...), D...>;
  static constexpr A apply() { A t{}; all(t, seq<0, 1, 2>()); return t; }
  template <unsigned long... J> static constexpr void all(A &t, seq<J...>) { (single<J>(t.arr[J]), ...); }
  template <unsigned long J, class E> static constexpr void single(E &e) { auto x = Impl<E, seq<Is..., J>>::apply(); e = x; } };
template <class R, class V, class... Vs, unsigned long... Is> struct Impl<MA<R (*)(V, Vs...)>, seq<Is...>> {
  using A = MA<R (*)(V, Vs...)>; static constexpr decltype(auto) inv(V v, Vs... vs) { return v(get<Is>(vs)...); } static constexpr auto apply() { return A{&inv}; } };
template <class R, class V, class... Vs> struct Gen { using A = MA<R (*)(V, Vs...), 3>; static constexpr A tab = Impl<A, seq<>>::apply(); };
template <class R, class V> struct Gen2 { using A = MA<R (*)(V, Var, Var), 3, 3>; static constexpr A tab = Impl<A, seq<>>::apply(); };
struct F { int operator()(int a) { return a; } int operator()(int a, int b) { return a * 1000 + b; } };
inline void run() { constexpr auto &t = Gen<int, F, Var>::tab; for (int i = 0; i < 3; i++) printf("%d ", (*t.acc(i))(F(), Var{i + 1}));
  constexpr auto &u = Gen2<int, F>::tab; printf("%d %d\n", (*u.acc(1, 2))(F(), Var{4}, Var{5}), (*u.acc(2, 0))(F(), Var{4}, Var{5})); }
}
int main() { x1::run(); x2::run(); x3::run(); x4::run(); x5::run(); x6::run(); visit::run(); }
