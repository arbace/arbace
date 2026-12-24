// { dg-do compile { target c++20 } }
// a template that differs in its template-head, its return type or its constraints is another function, [over.link]/6
template <class T> void g(T) { }
template <int N, class T> [[noreturn]] void g(T) { for (;;); }
template <class T> concept S = sizeof(T) == 1;
template <class T> void f(T) requires (!S<T>) { }
template <class T> [[noreturn]] void f(T) requires S<T> { for (;;); }
template <class T> requires (!S<T>) void h(T) { }
template <class T> requires S<T> [[noreturn]] void h(T) { for (;;); }
template <class T> auto d(T t) -> decltype(t.a) { return t.a; }
template <class T> [[noreturn]] auto d(T t) -> decltype(t.b, void()) { for (;;); }
template <class T> struct A { template <class U> void t(U); template <class U> int t(U); };
template <class T> template <class U> [[noreturn]] void A<T>::t(U) { for (;;); } // { dg-error "first declaration was not" }
template <class T> struct B { void m() requires (sizeof(T) > 1) { } [[noreturn]] void m() { for (;;); } };
template void B<int>::m();
