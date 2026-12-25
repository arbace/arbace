struct V { int v; }; struct Q : V {};
template <class T, class F> concept C = requires(F *f) { dynamic_cast<T>(f); };
static_assert(C<Q *, V>); int main() {}
// error: static assertion failed
