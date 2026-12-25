// cx2-assert-1225: an ill-formed dynamic_cast makes a requirement false ([expr.dynamic.cast]/1-6, [expr.prim.req.simple]/1)
struct A { virtual ~A() {} }; struct B : A {}; struct V { int v; }; struct Q : V {}; struct U;
template <class T, class F> concept C = requires(F *f) { dynamic_cast<T>(f); };
static_assert(C<B *, A> && C<A *, B> && C<void *, A> && C<V *, Q>);
static_assert(!C<Q *, V> && !C<int *, A> && !C<U *, A> && !C<B *, const A> && !C<void *, V> && !C<B, A>);
int main() {}
