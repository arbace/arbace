// cpp-static-assert-1224: an operator whose declared type calls a function template with its own parameter, as <string_view>'s <=>: the
// static_assert in that template is judged for the arguments of a call, not for the parameter (g++ 15.2's and clang++ 23's output)
template <class T> struct isv { static constexpr bool value = false; }; template <class T> inline constexpr bool isv_v = isv<T>::value;
struct Tr { using cc = long; };
template <class C> constexpr auto f(int c) noexcept { using _Cat = typename C::cc; static_assert(!isv_v<_Cat>); return static_cast<_Cat>(c); }
template <class T, class Tx> struct SV { int n; }; template <class T, class Tx> constexpr auto operator-(SV<T, Tx> a, SV<T, Tx> b) noexcept -> decltype(f<Tx>(0)) { return f<Tx>(a.n - b.n); }

#include <string_view>
extern "C" int printf(const char *, ...);
int main() { SV<int, Tr> a{0}, b{1}; std::string_view c = "ab", d = "ac"; printf("%d %d\n", (int)(a - b), (c <=> d) < 0); }
