// cpp-vector-order-1225: a noexcept-specifier whose operand is a limit of ours is no guessed false for who asks: the program is refused (it printed 0 0 for 1 1)
extern "C" int printf(const char *, ...);
typedef int v4 __attribute__((vector_size(16)));
template <class T> T &&dv() noexcept; template <bool B> struct bc { static constexpr bool value = B; };
template <class T> struct impl : bc<noexcept(__builtin_shufflevector(dv<v4>(), dv<v4>(), 0, 1, 2, 3)) && sizeof(T)> {};
template <class T> constexpr bool inew = impl<T>::value;
template <class T> void via_tmpl(T) noexcept(inew<T>) {}
template <class T> void direct(T) noexcept(impl<T>::value) {}
template <class T> void nested(T a) noexcept(noexcept(direct(a))) {}
template <class T> struct mem { void m() noexcept(impl<T>::value) {} };
int main() { printf("%d %d\n", noexcept(direct(1)), noexcept(via_tmpl(1))); }
