template <class T> constexpr bool z(T t);
struct A { private: int p = 1; friend constexpr bool z<>(A); };
struct W { A a; };
template <class T> constexpr bool z(T t) { if constexpr (requires { t.a; }) return requires { t.a.p; }; else return requires { t.p; }; }
static_assert(z(W{}), ""); // error: static assertion failed
