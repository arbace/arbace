// a32a's review of cpp-friends-1224 at 206aeb9495, its a/g10 (cpp-friends-review-1224.md); at C++23 clang 1 1 ; gxx 1 1 ; 
extern "C" int printf(const char *, ...);
template<class... X> void out(X... x) { ((void)printf("%d ", (int)x), ...); printf("\n"); }
namespace n { inline namespace v1 { struct X {}; } struct A { private: int p = 1; template<class T> friend constexpr bool f(T, v1::X); template<class T> friend constexpr bool g(T, X); }; template<class T> constexpr bool f(T t, X) { return requires { t.p; }; } template<class T> constexpr bool g(T t, n::v1::X) { return requires { t.p; }; } } int main() { out(f(n::A(), n::X()), g(n::A(), n::X())); }
