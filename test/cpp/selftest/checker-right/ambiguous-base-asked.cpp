// cpp-owed-3-1225: an aggregate's base or member from a class with one such base, and from one with two or a private one asked by a substitution
struct P { int i; }; struct Pu : P {}; struct X1 : P {}; struct X2 : P {}; struct Am : X1, X2 {}; struct Pq : private P { }; struct Hold { P p; };
void f(X1 &a) { Pu p(a); Pu q{a}; Hold h{a}, k(a); static_cast<Pu>(a); }
template <class...> using vt = void; template <class T, class U, class = void> struct is { static const bool v = false; }; template <class T, class U> struct is<T, U, vt<decltype(T(*(U *)0))>> { static const bool v = true; }; static_assert(!is<Pu, Am>::v); static_assert(!is<Pu, Pq>::v); static_assert(is<Pu, X1>::v); static_assert(!is<Hold, Am>::v); static_assert(is<Hold, X2>::v);
int main() { }
