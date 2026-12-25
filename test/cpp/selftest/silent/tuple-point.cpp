// [dcl.struct.bind]/4 asks std::tuple_size<const G<int>>, whose partial specialization's alias asks tuple_size<T>::value in a default
// argument written before G: the point of instantiation decides, [temp.point], and get is called (cpp-tuple-point-1225; 1 2 before).
extern "C" int printf(const char *, ...);
namespace std { typedef decltype(sizeof 0) size_t; template <class T> struct tuple_size; template <size_t I, class T> struct tuple_element;
  template <class T, class U> struct same { static constexpr bool value = false; }; template <class T> struct same<T, T> { static constexpr bool value = true; };
  template <class T> struct rcv { using type = T; }; template <class T> struct rcv<const T> { using type = T; }; template <bool B, class T = void> struct eif { }; template <class T> struct eif<true, T> { using type = T; };
  template <class T, class U = typename rcv<T>::type, class = typename eif<same<T, U>::value>::type, size_t = tuple_size<T>::value> using has_size = T;
  template <class T> struct tuple_size<const has_size<T>> : tuple_size<T> { }; template <size_t I, class T> struct tuple_element<I, const T> { using type = const typename tuple_element<I, T>::type; }; }
template <class T> struct G { T x, y; template <int I> T get() const { return (I ? y : x) + 100; } };
template <class T> struct std::tuple_size<G<T>> { static constexpr std::size_t value = 2; }; template <std::size_t I, class T> struct std::tuple_element<I, G<T>> { using type = T; };
int main() { G<int> g{1, 2}; const auto &[a, b] = g; printf("%d %d\n", a, b); }
