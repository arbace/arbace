// The same for aggregates, and an aggregate's own deduction under its class's constraint (cpp-guides-1225).
extern "C" int printf(const char *, ...); template <class T> T &&dv(); struct No {}; struct Z { template <class T> Z(const T &) { } }; template <class T> struct Own { T *p = 0; Own() { } Own(T &t) : p(&t) { } }; template <class V> concept cls = __is_class(V); template <class V> concept big = sizeof(V) > 4; template <class V> concept bigi = big<V> && __is_same(V, long); template <class A, class B> concept same = __is_same(A, B);
template <class V> requires cls<V> struct A { V v; }; template <class R> A(R) -> A<Own<R>>; template <class V> requires big<V> struct Ag { V v; int i; }; 
template <class R> concept can = requires { Ag{dv<R>(), 1}; };
int main() { int k = 1; A a{k}; long l = 2; Ag g{l, 1}; printf("%d %d %d %d %d\n", (int)sizeof(a), same<decltype(a), A<Own<int>>>, same<decltype(g), Ag<long>>, can<char>, can<long>); }
