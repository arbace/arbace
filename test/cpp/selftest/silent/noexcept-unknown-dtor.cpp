extern "C" int printf(const char *, ...);
typedef int v4 __attribute__((vector_size(16))); template <class T> T &&dv() noexcept; template <bool B> struct bc { static constexpr bool value = B; }; template <class T> struct impl : bc<noexcept(__builtin_shufflevector(dv<v4>(), dv<v4>(), 0, 1, 2, 3)) && sizeof(T)> {};
struct D { ~D() noexcept(impl<int>::value); }; struct H { D d; }; int main() { printf("%d\n", noexcept(dv<H>().~H())); }
