// A constrained class template named with arguments its constraint does not take is ill-formed, [temp.names]/7: a substitution's failure in a
// signature, a partial specialization and a requirement. The code generator had formed it (cpp-guides-1225).
extern "C" int printf(const char *, ...); template <class V> concept cls = __is_class(V); struct No {}; template <class T> T &&dv();
template <class V> requires cls<V> struct B { B(V) { } }; template <cls V> struct C { };
template <class R> char h(R, B<R> * = 0); long h(...); template <class R> auto i(R) -> C<R> *; long i(...); template <class R> char j(B<R> *); template <class R> long j(...);
template <class T> concept n1 = requires { typename B<T>; }; template <class T> concept n2 = requires { typename C<T>; }; template <class T> concept n3 = requires(T t) { static_cast<C<T> *>(nullptr); };
template <class T, class = void> struct D { static constexpr int v = 0; }; template <class T> struct D<T, decltype((void)(C<T> *)0)> { static constexpr int v = 1; };
template <class T> using Ca = C<T>; template <class T> concept n4 = requires { typename Ca<T>; };
template <class T> struct Bx { template <class U> static char f(B<U> *, C<T> * = 0); template <class U> static long f(...); };
int main() { printf("%d %d %d %d %d\n", (int)sizeof(h(1)), (int)sizeof(h(No{})), (int)sizeof(*i(No{})), __is_same(decltype(i(1)), long), (int)sizeof(j<int>(0)));
  printf("%d%d %d%d %d%d %d%d %d%d %d\n", n1<int>, n1<No>, n2<int>, n2<No>, n3<int>, n3<No>, n4<int>, n4<No>, D<int>::v, D<No>::v, (int)sizeof(Bx<No>::f<int>(0))); }
