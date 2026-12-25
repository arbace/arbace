extern "C" int printf(const char *, ...);
// cpp-owed-3-1225: the mangled names of dependent template arguments as written: a constant, a function, a static member and an enumerator by their
// names, not their values; sizeof of a type known there its value; a pack's count and a fold; a member of a specialization.
namespace N1 {
typedef decltype(sizeof 0) size_t; template <int> struct I {}; template <class T> T &&dv();
namespace n { template <class T> constexpr int q(size_t) { return 3; } template <class T> constexpr int qt(T t) { return t; } template <class T> constexpr int q0() { return 3; } constexpr int k = 4; struct S { static constexpr int s = 2; template <class T> static constexpr int st(int) { return 5; } static constexpr int sf(int i) { return i; } }; static constexpr int lk = 6; template <class T> constexpr int vt = sizeof(T); inline namespace i { constexpr int ki = 2; } constexpr int zz(int) { return 2; } constexpr int zo(int) { return 2; } constexpr int zo(size_t) { return 3; } enum E { e1 = 7 }; enum class F { f1 = 8 }; constexpr bool b = true; constexpr long l = 5; struct Lit { int v; constexpr operator int() const { return v; } }; constexpr Lit lit{3}; }
constexpr int gk = 9;
template <class T> void a1(T, I<n::q<int>(sizeof(T))> *) {} template void a1(int, I<3> *);
template <class T> void a2(T, I<n::qt<int>(sizeof(T))> *) {} template void a2(int, I<4> *);
template <class T> void a3(T, I<sizeof(T) + n::k> *) {} template void a3(int, I<8> *);
template <class T> void a4(T, I<sizeof(T) + gk> *) {} template void a4(int, I<13> *);
template <class T> void a5(T, I<n::zz(sizeof(T))> *) {} template void a5(int, I<2> *);
template <class T> void a6(T, I<n::zo(sizeof(T))> *) {} template void a6(int, I<3> *);
template <class T> void a7(T, I<n::vt<int> + sizeof(T)> *) {} template void a7(int, I<8> *);
template <class T> void a8(T, I<n::S::s + sizeof(T)> *) {} template void a8(int, I<6> *);
template <class T> void a9(T, I<n::S::st<int>(sizeof(T))> *) {} template void a9(int, I<5> *);
template <class T> void b1(T, I<n::S::sf(sizeof(T))> *) {} template void b1(int, I<4> *);
template <class T> void b2(T, I<sizeof(T) + n::e1> *) {} template void b2(int, I<11> *);
template <class T> void b3(T, I<sizeof(T) + (int)n::F::f1> *) {} template void b3(int, I<12> *);
template <class T> void b4(T, I<n::b ? sizeof(T) : 1> *) {} template void b4(int, I<4> *);
template <class T> void b5(T, I<sizeof(T) * n::l> *) {} template void b5(int, I<20> *);
template <class T> void b6(T, I<n::lk + sizeof(T)> *) {} template void b6(int, I<10> *);
template <class T> void b7(T, I<n::ki + sizeof(T)> *) {} template void b7(int, I<6> *);
template <class T> void b8(T, I<sizeof(T) + n::q0<int>()> *) {} template void b8(int, I<7> *);
template <class T> void c1(T, char (*)[sizeof(T) + n::k]) {} template void c1(int, char (*)[8]);
template <int N> void c2(I<N> *, I<N + n::k> *) {} template void c2(I<1> *, I<5> *);
template <int N> void c3(I<N> *, I<-gk + N> *) {} template void c3(I<1> *, I<-8> *);
template <class T> struct M { static constexpr int m = 2; void d1(I<sizeof(T) + gk> *) {} template <class U> void d2(U, I<sizeof(U) + m> *) {} template <class U> void d3(U, I<sizeof(U) + sizeof(T) + n::k> *) {} template <class U> void d4(U, I<sizeof(U) + sizeof(T)> *) {} };
template struct M<int>; template void M<int>::d2(int, I<6> *); template void M<int>::d3(int, I<12> *); template void M<int>::d4(int, I<8> *);
namespace n { template <class T> auto f6(T t) -> decltype(n::zz(1) + t + n::zz(t)) { return 8; } template auto f6(int) -> int; template <class T> auto f7(T t) -> decltype(zz(t) + n::zo(t)) { return 8; } template auto f7(int) -> int; template <class T> auto f8(T t) -> decltype(S::sf(t) + S::sf(1)) { return 8; } template auto f8(int) -> int; template <class T> auto f9(T t) -> decltype(vt<int> + n::vt<T> + n::vt<long> + t) { return 8; } template auto f9(int) -> int; }
int run() { return 0; }
}
namespace N2 {
typedef decltype(sizeof 0) size_t; template <int> struct I {}; template <class T> constexpr bool hf(int) { return true; } template <int N> constexpr int nf() { return N; } constexpr int id(int i) { return i; } constexpr int id(char) { return 0; } constexpr int id(size_t i) { return i; } namespace n { constexpr int up(int i) { return i; } constexpr int up(char) { return 0; } constexpr int up(size_t i) { return i; } constexpr int up(bool b) { return b; } } template <bool, class T = void> struct ei {}; template <class T> struct ei<true, T> { using type = T; }; template <bool B, class T = void> using ei_t = typename ei<B, T>::type;
template <int N> void a1(I<N> *, I<id(N)> *) {} template void a1(I<1> *, I<1> *);
template <int N> void a2(I<N> *, I<n::up(N)> *) {} template void a2(I<1> *, I<1> *);
template <class... T> void a3(I<n::up(sizeof...(T))> *, T...) {} template void a3(I<2> *, int, char);
template <class T> void a4(T, I<n::up(noexcept(T()))> *) {} template void a4(int, I<1> *);
template <class T> void a5(T, I<id(sizeof(T) + 1)> *) {} template void a5(int, I<5> *);
template <class T> void a6(T, I<n::up(sizeof(int) + sizeof(T))> *) {} template void a6(int, I<8> *);
template <class T> void a7(T, I<alignof(T) + alignof(int)> *) {} template void a7(int, I<8> *);
template <int N> void a8(I<N> *, I<nf<3>() + N> *) {} template void a8(I<1> *, I<4> *);
template <int N> void a9(I<N> *, I<nf<N>() + 1> *) {} template void a9(I<1> *, I<2> *);
template <class T> void b1(T, I<sizeof(T) + 'a' - 97> *) {} template void b1(int, I<4> *);
template <class T> void b2(T, I<(sizeof(T) > 2) ? 1 : 2> *) {} template void b2(int, I<1> *);
template <class T> void b3(T, I<sizeof(T) + 0x10u> *) {} template void b3(int, I<20> *);
template <class T> void b4(T, I<!hf<T>(0)> *) {} template void b4(int, I<0> *);
template <class T, int N> struct M { template <class U> ei_t<hf<U>(0) && hf<T>(0), int> m(U); template <class U> ei_t<hf<U>(0) && hf<T>(0), int> c(U) const; template <class U> ei_t<hf<U>(0) && hf<T>(0), int> r(U) &&; template <class U> I<N + sizeof(U)> v(U) { return {}; } template <class U> I<(N > 1) + sizeof(U)> w(U) const & { return {}; } template <class U> void z(U, I<n::up(N) + sizeof(U)> *) {} };
template <class T, int N> template <class U> ei_t<hf<U>(0) && hf<T>(0), int> M<T, N>::m(U) { return 9; } template <class T, int N> template <class U> ei_t<hf<U>(0) && hf<T>(0), int> M<T, N>::c(U) const { return 9; } template <class T, int N> template <class U> ei_t<hf<U>(0) && hf<T>(0), int> M<T, N>::r(U) && { return 9; }
template int M<int, 2>::m(int); template int M<int, 2>::c(int) const; template int M<int, 2>::r(int) &&; template I<6> M<int, 2>::v(int); template I<5> M<int, 2>::w(int) const &; template void M<int, 2>::z(int, I<6> *);
int run() { return 0; }
}
namespace N3 {
typedef decltype(sizeof 0) size_t; template <int> struct I {}; template <class T> T &&dv(); enum Col { red = 1, blue = 2 }; enum class Hue : unsigned char { a = 3 }; namespace n { constexpr int up(Col c) { return c; } constexpr int up(Hue) { return 4; } template <class T> struct S { static constexpr int v = 3; enum { e = 4 }; using type = T; }; struct Z { static constexpr Hue h = Hue::a; int m; }; template <class T> constexpr int sz(const T &) { return sizeof(T); } inline constexpr struct Fo { constexpr int operator()(int i) const { return i; } } fo; }
template <Col C> struct Cs {}; template <Hue H> struct Hs {}; template <char C> struct Ch {}; template <auto V> struct Au {}; template <bool B> struct Bo {}; template <long L> struct Lo {}; template <class T, T V> struct Ic {};
template <Col C> void a1(Cs<C> *, I<n::up(C)> *) {} template void a1(Cs<blue> *, I<2> *);
template <Hue H> void a2(Hs<H> *, I<n::up(H)> *) {} template void a2(Hs<Hue::a> *, I<4> *);
template <class T> void a3(T, I<n::S<int>::v + sizeof(T)> *) {} template void a3(int, I<7> *);
template <class T> void a4(T, I<n::S<T>::v + sizeof(T)> *) {} template void a4(int, I<7> *);
template <class T> void a5(T, I<n::S<int>::e + sizeof(T)> *) {} template void a5(int, I<8> *);
template <class T> void a6(T, I<(int)n::Z::h + sizeof(T)> *) {} template void a6(int, I<7> *);
template <class T> void a7(T, I<sizeof(typename n::S<T>::type) + 1> *) {} template void a7(int, I<5> *);
template <class T> void a8(T, I<sizeof(dv<T>())> *) {} template void a8(int, I<4> *);
template <class T> void a9(T, I<sizeof(int[2]) + sizeof(T[2])> *) {} template void a9(int, I<16> *);
template <char C> void b1(Ch<C> *, Ch<C + 1> *) {} template void b1(Ch<'a'> *, Ch<'b'> *);
template <char C> void b2(Ch<C> *, Bo<C == 'a'> *) {} template void b2(Ch<'a'> *, Bo<true> *);
template <long L> void b3(Lo<L> *, Lo<L * 2l> *) {} template void b3(Lo<2> *, Lo<4> *);
template <class T> void b4(T, Au<sizeof(T) + 1> *) {} template void b4(int, Au<5ul> *);
template <class T> void b5(T, Ic<int, static_cast<int>(sizeof(T))> *) {} template void b5(int, Ic<int, 4> *);
template <class T> void b6(T, Ic<T, T(1)> *) {} template void b6(int, Ic<int, 1> *);
template <class T, T V> void b7(Ic<T, V> *, Ic<T, V + 1> *) {} template void b7(Ic<int, 1> *, Ic<int, 2> *);
template <class T> void b9(T, Bo<noexcept(T())> *) {} template void b9(int, Bo<true> *);
template <class... T> void c1(I<sizeof...(T) + 1> *, T...) {} template void c1(I<3> *, int, char);
template <int... N> void c2(I<N> *..., I<(N + ... + 0)> *) {} template void c2<1, 2>(I<1> *, I<2> *, I<3> *);
template <class T> void c3(T (&)[sizeof(T) * red]) {} template void c3(int (&)[4]);
template <class T> void c4(T, I<-(int)sizeof(T)> *, I<~sizeof(T) % 7> *) {} template void c4(int, I<-4> *, I<~4ul % 7> *);
template <int N> int c5(I<N> *, I<(N > 0 ? N : -N)> *) { return 0; } template int c5(I<1> *, I<1> *);
template <class T> I<sizeof(T) + blue> c6(T) { return {}; } template I<6> c6(int);
template <class T> struct Out { template <int N> static I<N + n::S<T>::v> f(I<N> *) { return {}; } template <int N> static I<N + n::S<int>::v> g(I<N> *) { return {}; } static constexpr int k = 5; template <int N> static I<N + k> h(I<N> *) { return {}; } template <int N> static I<N + Out::k> i(I<N> *) { return {}; } template <int N> static I<N + Out<T>::k> j(I<N> *) { return {}; } };
template I<4> Out<char>::f(I<1> *); template I<4> Out<char>::g(I<1> *); template I<6> Out<char>::h(I<1> *); template I<6> Out<char>::i(I<1> *); template I<6> Out<char>::j(I<1> *);
int run() { return 0; }
}
namespace N4 {
template <int> struct I {}; namespace n { template <class T> struct S { static constexpr int v = sizeof(T); static constexpr int f(int i) { return i + sizeof(T); } template <int N> struct In { static constexpr int w = N; }; }; template <class T> struct Q { using S1 = S<T>; }; } using Si = n::S<char>;
template <class T> int a1(T t, I<n::S<int>::f(sizeof(T))> *) { return 1; } template int a1(int, I<8> *);
template <class T> int a2(T t, I<n::S<int>::In<3>::w + sizeof(T)> *) { return 2; } template int a2(int, I<7> *);
template <class T> int a3(T t, I<n::S<T>::f(1)> *) { return 3; } template int a3(int, I<5> *);
template <class T> int a4(T t, I<::N4::n::S<int>::v + sizeof(T)> *) { return 4; } template int a4(int, I<8> *);
template <class T> int a5(T t, I<Si::v + sizeof(T)> *) { return 5; } template int a5(int, I<5> *);
template <class T> int a6(T t, I<n::Q<int>::S1::v + sizeof(T)> *) { return 6; } template int a6(int, I<8> *);
template <class T> auto a8(T t) -> decltype(t + n::S<int>::v + n::S<int>::f(t)) { return 8; } template int a8(int);
template <class T> auto a9(T t) -> decltype(t + n::S<T>::v) { return 9; } template int a9(int);
int run() { I<8> i; printf("%d\n", a1(1, &i));  return 0; }
}
int main() { return N1::run() + N2::run() + N3::run() + N4::run(); }
