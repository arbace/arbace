// a32a's review of cpp-friends-1224 at 206aeb9495, its a/g01 (cpp-friends-review-1224.md); at C++23 clang 1 ; gxx 1 ; 
extern "C" int printf(const char *, ...);
template<class... X> void out(X... x) { ((void)printf("%d ", (int)x), ...); printf("\n"); }
typedef int my; struct A { private: int p = 1; template<class T> friend constexpr bool f(T, my); }; template<class T> constexpr bool f(T t, int) { return requires { t.p; }; } int main() { out(f(A(), 1)); }
