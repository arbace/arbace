// a32a's review of cpp-friends-1224 at 206aeb9495, its b/h1 (cpp-friends-review-1224.md); at C++23 clang 0 ; gxx 0 ; 
extern "C" int printf(const char *, ...);
template<class... X> void out(X... x) { ((void)printf("%d ", (int)x), ...); printf("\n"); }
namespace n { struct A { private: int p = 1; friend struct S; }; inline namespace v { struct S { template<class T> static bool f(T t) { return requires { t.p; }; } }; } } int main() { out(n::S::f(n::A())); }
