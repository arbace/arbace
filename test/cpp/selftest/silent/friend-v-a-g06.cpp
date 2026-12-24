// a32a's review of cpp-friends-1224 at 206aeb9495, its a/g06 (cpp-friends-review-1224.md); at C++23 clang 1 1 1 1 ; gxx 1 1 1 1 ; 
extern "C" int printf(const char *, ...);
template<class... X> void out(X... x) { ((void)printf("%d ", (int)x), ...); printf("\n"); }
struct A { private: int p = 1; template<class T> friend bool f(T); template<class T> friend auto g(T) -> bool; template<class T> friend auto h(T); template<class T> friend bool i(T) noexcept; }; template<class T> auto f(T t) -> bool { return requires { t.p; }; } template<class T> bool g(T t) { return requires { t.p; }; } template<class T> auto h(T t) { return requires { t.p; }; } template<class T> bool i(T t) noexcept { return requires { t.p; }; } int main() { out(f(A()), g(A()), h(A()), i(A())); }
