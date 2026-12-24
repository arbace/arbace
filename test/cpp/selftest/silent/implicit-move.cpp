// cpp-implicit-copies-1224: the implicit move constructor of a class with a base or a member whose class declares a move constructor and
// no copy: that constructor had not been called, the member's bytes copied (an owning pointer freed twice), alone, in an aggregate, a
// base, an array, a closure; and the type traits that say whether the bytes may be copied, by which std::vector moves its elements
#include <stdio.h>
#include <type_traits>
template <class T> constexpr T &&mv(T &x) { return static_cast<T &&>(x); }
struct U {
  long q;
  U(int v) : q(v) {}
  U(U &&o) : q(o.q + 1) { o.q = 0; }
  U &operator=(U &&o) { q = o.q + 5; return *this; }
};
struct Own {
  int *q;
  Own(int v) : q(new int(v)) {}
  Own(Own &&o) : q(o.q) { o.q = nullptr; }
  ~Own() { if (q) printf("free %d\n", *q); delete q; }
};
struct B { char c; U u; B(int v) : c(1), u(v) {} };
struct E { B b; };
struct D : U { D() : U(3) {} };
struct A { U u[2]; };
struct O { char c; Own u; O(int v) : c(1), u(v) {} };
static B mk(int v) { B b(v); return b; }
static O mko(int v) { O b(v); return mv(b); }
struct V { int v; V(V &&); V(const V &) = delete; };
struct X { int v; X &operator=(X &&); X(const X &) = default; };
struct C { int v; C &operator=(const C &); };
struct W { const C c; };
struct N { N(const N &) = delete; N &operator=(const N &) = delete; };
struct T { ~T(); };
template <class K> static void t(const char *n) {
  printf("%s %d%d%d%d%d %d%d\n", n, std::is_trivially_copyable_v<K>, std::is_trivially_copy_constructible_v<K>,
              std::is_trivially_move_constructible_v<K>, std::is_trivially_copy_assignable_v<K>, std::is_trivially_move_assignable_v<K>,
              std::is_copy_assignable_v<K>, std::is_move_constructible_v<K>);
}
int main() {
  B a(5);
  B b = mv(a);
  printf("%ld %ld\n", a.u.q, b.u.q);
  E e{5}, f{mv(e.b)};
  E g = mv(f);
  printf("%ld", g.b.u.q);
  e = mv(g);
  printf(" %ld %ld\n", e.b.u.q, mk(3).u.q);
  D d;
  D h = mv(d);
  A r{{1, 2}};
  A s = mv(r);
  auto l = [w = U(4)] { return w.q; };
  auto m = mv(l);
  printf("%ld %ld %ld %ld\n", h.q, s.u[1].q, r.u[1].q, m());
  O o = mko(7);
  O n = mv(o);
  printf("%d %d\n", *n.u.q, o.u.q == nullptr);
  t<U>("U"), t<B>("B"), t<A>("A"), t<V>("V"), t<X>("X"), t<C>("C"), t<W>("W"), t<N>("N"), t<T>("T"), t<int[2]>("int[2]");
}
