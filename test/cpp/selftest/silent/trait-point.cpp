// A trait asked in a default template argument, an alignment, a bit-field, a constant of a body and a template template argument, its partial
// specializations and what they name declared later (cpp-tuple-point-1225).
extern "C" int printf(const char *, ...);
namespace std { template <class T> struct tuple_size; template <unsigned long I, class T> struct tuple_element; }
template <class T, class = void> struct sel { static constexpr int v = 0; };
template <class T, int N = sel<T>::v> int early(T &) { return N; }
template <class T> struct lay { alignas(sel<T>::v) char c; int b : sel<T>::v; };
template <class T> int body(T &t) { int a[sel<T>::v] = {}; static_assert(sel<T>::v == 8); if constexpr (sel<T>::v == 8) return sizeof a; else return -1; }
template <class T> struct base : sel<T> { static constexpr int w = base::v + 1; };
template <template <class, class> class TT, class T, int N = TT<T, void>::v> struct viat { static constexpr int v = N; };
template <int N> struct num { };
template <class T> auto ov(T &, num<sel<T>::v> *) -> char *; template <class T> auto ov(T &, ...) -> char;
template <class T> struct X { T t; }; constexpr int eight = 8; template <int N> struct tag { using t = void; };
template <class T> struct sel<X<T>, typename tag<eight>::t> { static constexpr int v = eight; };
template <class T, class U> struct sel<X<T> (*)(U, X<U>), void> { static constexpr int v = eight * 2; };
template <class T> struct sel<T X<T>::*, void> { static constexpr int v = eight / 2; };
int main() { X<int> x{1}; const X<int> cx{2}; using F = X<int> (*)(char, X<char>); using M = int X<int>::*; F f = nullptr; M m = nullptr;
  printf("%d %d %d %d\n", early(x), early(cx), early(f), early(m)); printf("%d %d %d\n", (int)alignof(lay<X<int>>), body(x), base<X<int>>::w);
  printf("%d %d %d\n", viat<sel, X<char>>::v, (int)sizeof(ov(x, (num<8> *)nullptr)), (int)sizeof(ov(x, (num<0> *)nullptr))); }
