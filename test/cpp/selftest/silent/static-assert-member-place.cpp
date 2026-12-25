// cpp-static-assert-1224: a member static_assert is judged at its own place, where its class, the enclosing ones and those defined later are incomplete
extern "C" int printf(const char *, ...);
template <class T> concept Complete = requires { sizeof(T); };
template <class T, class = void> struct comp { static constexpr bool v = false; };
template <class T> struct comp<T, decltype(void(sizeof(T)))> { static constexpr bool v = true; };
struct A1; struct A2; struct A3; struct A4; struct B { char c[3]; };
struct M {
  static_assert(!Complete<A1> && Complete<B> && sizeof(B) == 3);
  static_assert(!Complete<M>);
  int x; static constexpr int k = 4; enum { e = 5 };
  static_assert(k + e == 9);
  struct In { static_assert(!Complete<A2> && !Complete<In>); int y; int g() { static_assert(comp<In>::v && comp<M>::v && sizeof(In) == 4); return 6; } };
  struct I2 { int y[2]; };
  static_assert(Complete<I2> && sizeof(I2) == 8 && sizeof(In) == 4);
  int f() { static_assert(!Complete<A3> && sizeof(M) == 4); struct L { static_assert(sizeof(M) == 4 && !Complete<L> && !Complete<A4>); int z[2]; }; return sizeof(L); }
};
template <class T> struct S { static_assert(!Complete<S>); T t; static_assert(sizeof(T) == 4); struct N { static_assert(!Complete<N>); T u; }; };
struct D2; struct U { static_assert(!comp<D2>::v); static_assert(comp<B>::v); int i; };
struct A1 { int i; }; struct A2 { int i; }; struct A3 { int i; }; struct A4 { int i; }; struct D2 { int i; };
struct A5 { int i; }; struct V { static_assert(Complete<A5> && __is_trivially_copyable(A1) && sizeof(A2) == 4); A1 a; };
static_assert(sizeof(A1) == 4 && sizeof(M::In) == 4 && sizeof(S<int>) == 4);
int main() { M m{1}; M::In n{2}; S<int> s{3}; S<int>::N q{4}; V v{{5}}; printf("%d %d %d %d %d %d\n", m.f(), n.g(), s.t, q.u, v.a.i, U{7}.i); }
