// a32a's review of cpp-friends-1224 at 206aeb9495, its a/g04 (cpp-friends-review-1224.md); at C++23 clang 1 1 ; gxx 1 1 ; 
extern "C" int printf(const char *, ...);
template<class... X> void out(X... x) { ((void)printf("%d ", (int)x), ...); printf("\n"); }
namespace n { struct X {}; struct A { private: int p = 1; template<class T> friend constexpr bool f(T, X); template<class T> friend constexpr bool g(T, X); }; template<class T> constexpr bool f(T t, n::X) { return requires { t.p; }; } } template<class T> constexpr bool n::g(T t, X) { return requires { t.p; }; } int main() { out(f(n::A(), n::X()), g(n::A(), n::X())); }
