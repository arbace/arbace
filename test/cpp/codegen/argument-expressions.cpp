// cpp-owed-3-1225: template arguments that are expressions matched where the pack, the operand or the parameter they name is known: sizeof...(T) + 1,
// a fold, noexcept of a dependent operand (T()'s had been true), a function's own parameter; a pack before a parameter list's end, given explicitly.
extern "C" int printf(const char *, ...);
namespace N1 {
template <int> struct I {}; template <int... N> struct P {}; template <class... T> struct L {};
template <class... T> void d1(I<sizeof...(T) + 1> *, T...); template <class... U> void d1(I<sizeof...(U) + 1> *, U...) { printf("d1 %d\n", (int)sizeof...(U)); }
template <class... T> void d2(I<sizeof...(T)> *, L<T...> *) { printf("d2 %d\n", (int)sizeof...(T)); } template void d2(I<2> *, L<int, char> *);
template <class... T> void d3(L<T...> *, I<sizeof...(T)> *) { printf("d3 %d\n", (int)sizeof...(T)); } template void d3(L<int, char> *, I<2> *);
template <class... T> int d4(L<T...> *, I<sizeof...(T) * 2> *) { return 1; } template <class T> int d4(T *, I<3> *) { return 2; }
template <int... N> void d5(P<N...> *, I<sizeof...(N) - 1> *) { printf("d5 %d\n", (int)sizeof...(N)); } template void d5(P<4, 5> *, I<1> *);
template <class T, class U> struct S { static constexpr int v = 0; }; template <class... T> struct S<L<T...>, I<sizeof...(T)>> { static constexpr int v = 1 + sizeof...(T); };
template <class> struct S2; template <template <class> class... C> void d6(I<sizeof...(C)> *) { printf("d6 %d\n", (int)sizeof...(C)); }
template <class A, class... T> struct O { template <class... U> static void f(I<sizeof...(T) + sizeof...(U)> *, U...) { printf("O %d %d\n", (int)sizeof...(T), (int)sizeof...(U)); } }; template void O<int, char>::f(I<2> *, long);
void run() { I<3> i; I<2> j; I<1> k; L<int, char> l; P<1, 2> p; d1(&i, 1, 'c'); d2(&j, &l); d3(&l, &j); L<int> l1; printf("%d %d\n", d4(&l1, &j), d4(&l1, &i)); d5(&p, &k); printf("%d %d\n", S<L<int, char>, I<2>>::v, S<L<int, char>, I<3>>::v); d6<S2>(&k); O<int, char>::f(&j, 1); }
}
namespace N2 {
template <int> struct I {}; template <int... N> struct P {}; template <class... T> struct L {};
template <class... T> void e1(T..., I<2 * sizeof...(T)> *) { printf("e1 %d\n", (int)sizeof...(T)); } template void e1<int, char>(int, char, I<4> *); template void e1<>(I<0> *);
template <class... T> int e2(T..., int, T...) { return sizeof...(T); }
template <class... T, class U> int e3(T *..., U u) { return 10 * sizeof...(T) + sizeof(u); } template int e3<int, char>(int *, char *, long);
template <class U, class... T> int e4(T..., U u, T *...) { return 100 + 10 * sizeof...(T) + sizeof(u); }
template <class... T> int e5(T..., const char *) { return sizeof...(T); } int e5(int, const char *) { return 9; }
template <int... N> void e6(I<N> *..., I<(N + ... + 0)> *) { printf("e6 %d\n", (N + ... + 0)); } template void e6<1, 2>(I<1> *, I<2> *, I<3> *);
template <class R, class... T> int e7(R (*)(T..., int)) { return sizeof...(T); }
int fa(int, char, int) { return 0; } int fb(int) { return 0; } int fc(int, int) { return 0; }
void run() { I<4> j; I<0> o; e1<int, char>(1, 'c', &j); e1<>(&o); e1(&o); printf("%d %d\n", e2(1), e2(0)); int i = 0; char c = 0; printf("%d %d %d\n", e3<int, char>(&i, &c, 5l), e3('c'), e4<char>('c'));
 printf("%d %d %d\n", e4<char, int>(1, 'c', &i), e5<int, int>(1, 2, "x"), e5<int>(1, "x")); I<1> a; I<2> b; I<3> d; e6<1, 2>(&a, &b, &d); printf("%d %d\n", e7<int>(fb), e7<int>(fb)); }
}
namespace N3 {
template <int> struct I {}; template <int... N> struct P {};
template <int... N> void e6(P<N...> *, I<(N + ... + 0)> *) { printf("e6 %d\n", (N + ... + 0)); } template void e6<1, 2>(P<1, 2> *, I<3> *);
void run() { I<3> a; P<1, 2> b; e6(&b, &a); }
template <int... N> void e7(P<N...> *, I<((N * N) + ...)> *) { printf("e7 %d\n", ((N * N) + ...)); } template void e7<1, 2>(P<1, 2> *, I<5> *);
template <int... N> void e8(P<N...> *, I<((N * (int)sizeof...(N)) - ... - 1)> *) { printf("e8 %d\n", ((N * (int)sizeof...(N)) - ... - 1)); } template void e8(P<1, 2> *, I<-1> *);
template <int... N> void e9(P<N...> *, I<(20 - ... - N)> *) { printf("e9 %d\n", (20 - ... - N)); } template void e9(P<1, 2> *, I<17> *);
template <class T, class... U> void ea(T *, I<(sizeof(U) + ... + sizeof(T))> *, U...) { printf("ea %d\n", (int)(sizeof(U) + ... + sizeof(T))); } template void ea(int *, I<13> *, char, long);
template <int... N> void eb(P<N...> *, I<(N && ...)> *) { printf("eb %d\n", (N && ...)); } template void eb(P<> *, I<1> *); template void eb(P<1, 0> *, I<0> *);
}
namespace N4 {
template <bool> struct Bo {}; struct Th { Th() noexcept(false) {} Th(const Th &) {} }; struct Ok {};
template <class T> int b9(T, Bo<noexcept(T())> *) { return noexcept(T()); } template <class T> int c1(T, ...) { return 7; } template <class T> int c1(T, Bo<noexcept(T())> *) { return noexcept(T()); }
template <class T> Bo<noexcept(T())> r(T) { return {}; } int w(Bo<true>) { return 1; } int w(Bo<false>) { return 2; }
template <class T> void g(T) noexcept(noexcept(T())) {} template <class T> int h(T t, Bo<noexcept(g(t))> *) { return noexcept(g(t)); }
void run() { Bo<true> t; Bo<false> f; printf("%d %d\n", b9(Ok(), &t), b9(Th(), &f)); printf("%d %d %d %d\n", c1(Ok(), &t), c1(Ok(), &f), c1(Th(), &t), c1(Th(), &f)); printf("%d %d\n", w(r(Ok())), w(r(Th()))); printf("%d %d\n", h(Ok(), &t), h(Th(), &f)); }
}
namespace N5 {
template <bool> struct Bo {}; template <int> struct I {}; struct Ok { int m; };
template <class T> constexpr int g(T) { return sizeof(T); }
template <class T> int h1(T t, I<sizeof(t)> *) { return 1; } template <class T> int h2(T t, I<sizeof(g(t))> *) { return 2; }
template <class T> int h3(T t, Bo<noexcept(t)> *) { return 3; }
void run() { Bo<true> t; Bo<false> f; I<4> i; printf("%d\n", h1(Ok(), &i)); printf("%d\n", h2(Ok(), &i)); printf("%d\n", h3(Ok(), &t)); }
}
int main() { N1::run(); N2::run(); N3::run(); N4::run(); N5::run(); }
