// cpp-concepts-back-1225 (review): the address of a function needs its noexcept-specifier
template <class A> auto h(A a) { return a.nope; } struct E { }; template <class A> void m(A) noexcept(noexcept(h(A())));
int main() { return &m<E> == nullptr; }
// error: no member named
