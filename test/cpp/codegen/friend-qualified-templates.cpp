// cpp-owed-1224: a befriended class template named by a qualifier, by a macro, a decltype, a typedef or the global scope, is that template alone
extern "C" int printf(const char *, ...);
template <class...> using vt = void; template <class T> T &&dv();
#define H(N) template <class Q, class = void> struct N { static const int v = 0; }; template <class Q> struct N<Q, vt<decltype(dv<Q &>().p)>> { static const int v = 1; };
#define FR(X) template <class, class> friend struct X;
#define NS n
namespace n { H(h) namespace m { H(h) } struct K { H(h) }; struct D : K {}; template <class T> struct G { H(h) template <class U> struct I { H(h) }; }; inline namespace i { H(k) } } H(h) H(k)
template <class T> struct bag { T t; };
struct A1 { FR(n::h) private: int p; };
struct A2 { FR(NS::m::h) private: int p; };
struct A3 { FR(::h) private: int p; };
struct A4 { FR(::n::K::h) private: int p; };
struct A7 { FR(n::k) private: int p; };
struct Aa { FR(h) private: int p; };
struct Ac { H(h) struct In { FR(h) private: int p; }; };
namespace m1 { template <class T> struct w { template <class> friend struct w; template <class U> int g(U u) { return u.p; } private: int p = 6; }; H(z) } namespace m2 { template <class T> struct w { template <class U, class = void> struct t { static const int v = 0; }; template <class U> struct t<U, vt<decltype(dv<U &>().p)>> { static const int v = 1; }; }; }
typedef n::K TK; struct Ab { FR(TK::h) private: int p; };
#define S(A) printf(#A " %d%d%d%d%d%d%d %d%d\n", h<A>::v, n::h<A>::v, n::m::h<A>::v, n::K::h<A>::v, n::G<bag<int>>::h<A>::v, n::G<int>::h<A>::v, n::G<bag<int>>::I<char>::h<A>::v, k<A>::v, n::k<A>::v)
int main() { S(A1); S(A2); S(A3); S(A4); S(A7); S(Aa); S(Ab); S(Ac::In); printf("%d\n", Ac::h<Ac::In>::v); printf("%d %d\n", m1::w<int>().g(m1::w<char>()), m2::w<int>::t<m1::w<char>>::v); }
