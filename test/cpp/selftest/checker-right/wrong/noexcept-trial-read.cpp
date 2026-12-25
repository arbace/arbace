// cpp-concepts-back-1225: a noexcept-specifier's error is reported although a trial reading of the caller's type met it first
template <class T> T declval(); struct Q; bool f(Q, int); template <class C> auto g() noexcept(f(declval<C>, 1)) -> decltype(f(C(), 1));
struct Q { template <class A> void m(A) noexcept(noexcept(g<Q>())); } q; int main() { q.m(1); }
// error: no matching function
