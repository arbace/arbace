// a32a's review of cpp-friends-1224 at 206aeb9495, its a/g12 (cpp-friends-review-1224.md); at C++23 clang 1 1 ; gxx 1 1 ; 
extern "C" int printf(const char *, ...);
template<class... X> void out(X... x) { ((void)printf("%d ", (int)x), ...); printf("\n"); }
struct T1 {}; struct A { private: int p = 1; template<class T1> friend constexpr bool f(T1, int); }; template<class U> constexpr bool f(U t, int) { return requires { t.p; }; } namespace m { struct T {}; struct B { private: int p = 1; template<class U> friend constexpr bool f(U, m::T); }; template<class T> constexpr bool f(T t, m::T) { return requires { t.p; }; } } int main() { out(f(A(), 1), f(m::B(), m::T())); }
