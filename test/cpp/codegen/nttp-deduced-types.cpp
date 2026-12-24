// cpp-diff-3-1223: a template parameter of a class deduced from its argument, `template <fx S>` given a string literal
// ([dcl.type.class.deduct]/1), and a pointer to member or a function argument that deduces its own type's parts ([temp.deduct.type]/13).
extern "C" int printf(const char *, ...);
namespace one {
template <int N> struct fx { char s[N]; constexpr fx(const char (&t)[N]) { for (int i = 0; i < N; ++i) s[i] = t[i]; } };
namespace n { template <class T> struct bx { T v; }; }
template <fx S> struct C { static int f() { return sizeof(S); } static constexpr const char *p = S.s; };
template <fx S> int f() { return S.s[0]; } template <fx S, fx U> int g() { return S.s[0] + U.s[0]; }
template <n::bx B> int h() { return B.v; } template <fx S> int k(C<S>) { return sizeof(S); }
void run() { printf("%d %d %d %d %d %d\n", C<"ab">::f(), f<"cd">(), g<"e", "fgh">(), h<n::bx{5}>(), h<n::bx<char>{'a'}>(),
    k(C<"xyz">())); }
}
namespace two {
struct S { int a; long b; int f(char) { return 1; } short g() const { return 2; } };
template <auto M> struct mo { static constexpr int k = 0; };
template <class C, class T, T C::*M> struct mo<M> { static constexpr int k = 1; static constexpr int z = sizeof(T); };
template <auto M> struct mf { static constexpr int k = 0; };
template <class C, class R, class... A, R (C::*M)(A...)> struct mf<M> { static constexpr int k = 2 + sizeof...(A);
static constexpr int z = sizeof(R); };
template <class C, class R, R (C::*M)() const> struct mf<M> { static constexpr int k = 7; static constexpr int z = sizeof(R); };
template <class T, T *P> struct mo<P> { static constexpr int k = 8; static constexpr int z = sizeof(T); };
template <class R, class... A, R (*F)(A...)> struct mo<F> { static constexpr int k = 20 + sizeof...(A);
static constexpr int z = sizeof(R); };
int gi; long h(int, char) { return 1; } template <class T, T X> struct tg {};
template <class C, class T, T C::*M> int dm(tg<T C::*, M>) { return sizeof(T); }
void run() { printf("%d %d\n", mo<&S::a>::k, mo<&S::b>::z); printf("%d %d\n", mf<&S::f>::k, mf<&S::f>::z);
printf("%d %d\n", mf<&S::g>::k, mf<&S::g>::z); printf("%d %d %d\n", mo<&gi>::k, mo<&gi>::z, mo<3>::k);
printf("%d %d %d\n", 22, 8, dm(tg<long S::*, &S::b>())); }
}
int main() { one::run(); two::run(); }
