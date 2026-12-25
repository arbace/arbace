extern "C" int printf(const char *, ...);
// The mangled names of a dependent expression's parts: a variable, qualified or not, in the substitutions around it; a call by its function.
namespace a { constexpr int k[] = {1, 2}; extern const int e = 3; namespace b { constexpr long l = 4; } struct S { static constexpr int m = 5; };
template <class T> auto f(T t) -> decltype(t + e) { return t + e; } template <class T> auto g(T t) -> decltype(t + b::l) { return t; } template <class T> auto h(T t, S) -> decltype(t + S::m) { return t; }
template <int... N> struct il {}; template <int I> int r() requires requires { typename il<k[I]>; } { return 1; } }
constexpr int n = 6; template <class T> auto i(T t) -> decltype(t + n) { return t; }

namespace a { template <class T> auto j(T t) -> decltype(t + ::n) { return t; } template <class T> auto k2(T t) -> decltype(t + ::a::b::l) { return t; } template <class T> auto l2(T t) -> decltype(t + T::q) { return t; } struct Z { static constexpr int q = 1; operator int() const { return 1; } Z(int) {} Z() {} }; int z() { l2(Z{}); return j(1) + k2(1); } }
namespace ns { template <class T> T q(T t) { return t; } } template <class T> auto sk(T t) -> decltype(t + ns::q<int>(2)) { return t + ns::q<int>(2); }
int main() { printf("%d %d %d %d %d %d %d\n", a::f(1), (int)a::g(1), a::h(1, a::S{}), a::r<1>(), i(1), a::z(), sk(1)); }
