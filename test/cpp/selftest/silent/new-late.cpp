// cpp-vector-order-1225: a dependent new-expression's operator new is looked up in the whole unit, in a template's function and class; its noexcept was false
extern "C" int printf(const char *, ...);
template <class T> T &&dv() noexcept; template <bool B> struct bc { static constexpr bool value = B; };
template <class T, class... A> struct impl : bc<noexcept(::new (dv<void *>()) T(dv<A>()...))> {};
template <class T> struct mem { static constexpr bool value = noexcept(::new (dv<void *>()) T()); };
template <class T> T *fn(void *p) { return ::new (p) T(5); }
inline void *operator new(decltype(sizeof 0), void *p) noexcept { return p; }
struct E { E(int) {} };
template <class T, class... A> void con(T *p, A &&...a) noexcept(impl<T, A...>::value) {}
int main() { int i; printf("%d %d %d %d %d\n", impl<int, int>::value, mem<int>::value, *fn<int>(&i), noexcept(con((int *)0, 1)), noexcept(con((E *)0, 1))); }
