// Which members a class template's partial specialization and a function template's signature may name in a class with friends: a friend class
// template had granted its partial specialization's arguments nothing in the code generator.
extern "C" int printf(const char *, ...); template <class T> T &&dv() noexcept;
template <class T, class = void> struct tx { static constexpr int v = 0; };
template <class T> struct tx<T, decltype(void(typename T::X()))> { static constexpr int v = 1; };
template <class T, class = void> struct ts { static constexpr int v = 0; };
template <class T> struct ts<T, decltype(void(T::s()))> { static constexpr int v = 1; };
template <class T, class = void> struct td { static constexpr int v = 0; };
template <class T> struct td<T, decltype(void(dv<T &>().d))> { static constexpr int v = 1; };
template <class T, class = void> struct tf { static constexpr int v = 0; };
template <class T> struct tf<T, decltype(void(dv<T &>().f()))> { static constexpr int v = 1; };
template <class T, class = void> struct tv { static constexpr int v = 0; };
template <class T> struct tv<T, decltype(void(T::k))> { static constexpr int v = 1; };
template <class T> auto gx(T) -> decltype(typename T::X(), 1) { return 1; } int gx(...) { return 0; }
template <class T> auto gs(T) -> decltype(T::s(), 1) { return 1; } int gs(...) { return 0; }
template <class T> auto gd(T t) -> decltype(t.d, 1) { return 1; } int gd(...) { return 0; }
template <class T> auto gf(T t) -> decltype(t.f(), 1) { return 1; } int gf(...) { return 0; }
template <class T> auto gv(T) -> decltype(T::k, 1) { return 1; } int gv(...) { return 0; }
template <class T> constexpr int all = tx<T>::v * 10000 + ts<T>::v * 1000 + td<T>::v * 100 + tf<T>::v * 10 + tv<T>::v;
#define FN(T) gx(T()) * 10000 + gs(T()) * 1000 + gd(T()) * 100 + gf(T()) * 10 + gv(T())
#define M int d = 0; int f() { return 1; } static int s() { return 1; } typedef int X; static constexpr int k = 1;
#define P(T) printf(#T " %05d %05d\n", all<T>, FN(T));
struct Fr; class A { friend struct Fr; M }; class A1 { friend Fr; M }; class A2 { template <class> friend struct tx2; M };
class A3 { friend class tx4; M public: A3() {} }; class A4 { struct Me { friend class A4; }; M }; class A6 { friend void Fq(); M };
class A7 { M }; class A8 { protected: friend struct Fr; M }; struct A9 : A8 { friend struct Fr; }; struct Aa : A7 { friend struct Fr; };
struct Ab : private A8 {}; struct Ac { friend struct Fr; M };
class B { template <class, class> friend struct tx; template <class, class> friend struct ts; template <class, class> friend struct td; template <class, class> friend struct tf; template <class, class> friend struct tv; M };
class B3 { template <class T> friend auto gx(T) -> decltype(typename T::X(), 1); template <class T> friend auto gs(T) -> decltype(T::s(), 1); template <class T> friend auto gd(T t) -> decltype(t.d, 1); template <class T> friend auto gf(T t) -> decltype(t.f(), 1); template <class T> friend auto gv(T) -> decltype(T::k, 1); M };
class B4 { protected: template <class, class> friend struct tx; template <class, class> friend struct ts; M }; struct B5 : B4 { };
struct B6 : B4 { template <class, class> friend struct td; };

int main() { P(A) P(A1) P(A2) P(A3) P(A4) P(A6) P(A7) P(A8) P(A9) P(Aa) P(Ab) P(Ac) P(B) P(B3) P(B4) P(B5) P(B6) }
