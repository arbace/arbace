// `decltype(P(t, t))` of a class template's name without arguments in a signature, mangled by the template's name as g++ 15.2 and clang++ write
// it (g++ gives `Da` too, an alias for an older ABI); refused by name until cpp-guides-1225 (a58e's b5).
extern "C" int printf(const char *, ...);
template <class T> concept C1 = requires(T t) { t.f(); };
template <C1 T> struct U1 { T t; U1(T x) : t(x) { } }; struct F1 { void f() { } int k = 5; }; struct N1 { };
template <class T> int mk(T t, decltype(U1(t)) *) { return 1; } template <class T> int mk(T, ...) { return 7; }
template <class T> struct P { T a; P(T x) : a(x) { } P(T x, T) : a(x) { } }; template <class T> P(T, T) -> P<long>;
template <class T> auto pr(T t) -> decltype(P(t, t)) { return P(t, t); } template <class T> int sz(decltype(P{T()}) *) { return sizeof(T); }
namespace n { template <class T> struct V { T a; V(T x) : a(x) { } }; } template <class T> int nq(decltype(n::V(T())) *p) { return p ? 1 : 2; }
int main() { printf("%d%d %d%d\n", mk(F1{}, 0), mk(N1{}, 0), (int)(sizeof pr('a') + pr('a').a % 2), sz<short>(0) + nq<int>(0)); }
