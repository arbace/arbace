// The same for alias and variable templates, a member template and a template template argument (cpp-guides-1225).
extern "C" int printf(const char *, ...); template <class V> concept cls = __is_class(V); struct No {};
template <cls V> using A = V *; template <class V> requires cls<V> using A2 = V *; template <cls V> inline constexpr int var = 3; template <class V> requires cls<V> constexpr int var2 = 4;
template <class T> concept n1 = requires { typename A<T>; }; template <class T> concept n2 = requires { typename A2<T>; }; template <class T> concept n3 = requires { var<T>; }; template <class T> concept n4 = requires { var2<T>; };
template <class R> char h(R, A<R> = 0); long h(...); template <class T> struct O { template <cls V> struct M { }; }; template <class T, class V> concept n5 = requires { typename O<T>::template M<V>; };
template <template <class> class TT, class V> concept n6 = requires { typename TT<V>; }; template <cls V> struct C { }; template <class V> struct Dd : C<V> { }; 
template <class V> requires (sizeof(V) > 2) struct G { using t = V; }; template <class T, class = void> struct D { static constexpr int v = 0; }; template <class T> struct D<T, decltype((void)(typename G<T>::t *)0)> { static constexpr int v = 1; };
int main() { printf("%d%d %d%d %d%d %d%d %d%d\n", n1<int>, n1<No>, n2<int>, n2<No>, n3<int>, n3<No>, n4<int>, n4<No>, (int)sizeof(h(1)), (int)sizeof(h(No{}))); printf("%d%d %d%d %d%d\n", n5<int, int>, n5<int, No>, n6<C, int>, n6<C, No>, D<char>::v, D<int>::v); }
