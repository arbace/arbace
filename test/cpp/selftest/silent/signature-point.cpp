// A function template found by argument-dependent lookup from a template before it: its parameters' types, constraints and their ordering as
// written, [temp.func.order]/6 (cpp-tuple-point-1225; refused before).
extern "C" int printf(const char *, ...);
template <class T, T v> struct ic { static constexpr T value = v; };
template <class T> struct ms { static constexpr int v = decltype(af(T()))::value; static constexpr int w = decltype(ag(T()))::value; static constexpr int k = ah(T()); static constexpr int c = ac(T()); static constexpr int o = T::template mt<int>::v; static constexpr int p = T::template mf<int>(); static constexpr int q = T::mv; };
template <class T> constexpr int vv = decltype(af(T()))::value * 10000 + decltype(ag(T()))::value * 1000 + ah(T()) * 100 + ac(T()) * 10 + T::template mt<int>::v;
struct later { static constexpr int k = 7; using t = int; };
template <class T> struct tx { static constexpr int n = 4; using type = T; };
template <class T> concept lc = sizeof(T) == tx<T>::n;
namespace z { template <class T> struct G { T x; template <class U, class V = later> struct mt { static constexpr int v = V::k + tx<U>::n; };
    template <class U, int N = tx<U>::n> static constexpr typename tx<U>::type mf() { return N + later::k; } static constexpr int mv = later::k * 2; };
  template <class T, int N = later::k, class U = tx<T>> constexpr ic<int, N + U::n> af(G<T>) { return {}; }
  template <class T, typename tx<int>::type M = later::k> constexpr auto ag(G<T>) -> ic<int, M + tx<T>::n> { return {}; }
  template <class T> constexpr int ah(G<T>, typename tx<int>::type d = later::k) { return d; }
  template <class T> constexpr int ac(G<T>) { return 1; } template <lc T> constexpr int ac(G<T>) { return 2; } }
template <class T> struct ctd { static constexpr int v = decltype(z::G{T{}})::mv; };
template <class T> struct bx { T a; int b; }; 
template <class T, class U> struct dg { static constexpr int v = sizeof(U); dg(T) { } };
template <class T> dg(T) -> dg<T, typename tx<T>::type>;
template <class T> dg(bx<T>) -> dg<bx<T>, char>;
int main() { using g = ms<z::G<int>>; printf("%d %d %d %d %d %d %d\n", g::v, g::w, g::k, g::c, g::o, g::p, g::q); using h = ms<z::G<char>>; printf("%d %d %d %d %d %d %d\n", h::v, h::w, h::k, h::c, h::o, h::p, h::q); printf("%d %d %d\n", vv<z::G<int>>, ctd<int>::v, decltype(dg(bx<int>{1, 2}))::v); }
