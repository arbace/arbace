// cpp-concepts-back-1225: a needed noexcept-specifier is outside a requirement's immediate context ([except.spec]/13)
template <class T> T declval(); struct Q { int a; }; bool f(Q, int); template <class C> int g(C) noexcept(f(declval<C>, 1)); template <class T> concept G = requires(T t) { g(t); };
int main() { return G<Q>; }
// error: no matching function
