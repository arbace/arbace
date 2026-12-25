// Deduction guides written for a class template with a constraint: the constraint is the constructors' guides' alone, [over.match.class.deduct]/1;
// a guide that returns a specialization the constraint does not take fails in substitution. Until cpp-guides-1225 the guide written was
// dropped and the constructor's type taken without a word.
extern "C" int printf(const char *, ...); template <class T> T &&dv(); struct No {}; struct Z { template <class T> Z(const T &) { } }; template <class T> struct Own { T *p = 0; Own() { } Own(T &t) : p(&t) { } }; template <class V> concept cls = __is_class(V); template <class V> concept big = sizeof(V) > 4; template <class V> concept bigi = big<V> && __is_same(V, long); template <class A, class B> concept same = __is_same(A, B);
template <class V> requires cls<V> struct A { A(Z) { } A(Z, Z) { } A(V, V, V) { } }; template <class R> A(R &&) -> A<Own<int>>; A(const char *) -> A<No>; template <class R> requires big<R> A(R *, int) -> A<Own<R>>; template <class R> A(R, int) -> A<Own<char>>;
template <class V> requires cls<V> struct B { B(int, V); B(V) { } template <class U> requires big<U> B(U, V, int) { } }; template <class R> B(R) -> B<R>;
template <class R> concept can = requires { B(dv<R>()); }; template <class R> concept cana = requires { A(dv<R>()); };
int main() { int k = 1; A a(k); printf("%d %d %d %d\n", same<decltype(a), A<Own<int>>>, can<int>, can<No>, cana<int>);  printf("%d %d %d\n", same<decltype(A((long *)0, 1)), A<Own<long>>>, same<decltype(A((short *)0, 1)), A<Own<char>>>, same<decltype(A("x")), A<No>>); }
