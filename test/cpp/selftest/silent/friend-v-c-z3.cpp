// a32a's review of cpp-friends-1224 at 206aeb9495, its c/z3 (cpp-friends-review-1224.md); at C++23 clang 1 1 1 ; gxx 1 1 1 ;  (the review's c/z3 with <cstddef>; here size_t declared, no header)
extern "C" int printf(const char *, ...);
template<class... X> void out(X... x) { ((void)printf("%d ", (int)x), ...); printf("\n"); }
typedef decltype(sizeof 0) size_t; namespace std { typedef ::size_t size_t; }
struct A { private: int p = 1; template<class T> friend bool f(T, size_t); template<class T> friend bool g(T, std::size_t); template<class T> friend bool h(T, char const *); }; template<class T> bool f(T t, std::size_t) { return requires { t.p; }; } template<class T> bool g(T t, unsigned long) { return requires { t.p; }; } template<class T> bool h(T t, const char *) { return requires { t.p; }; } int main() { out(f(A(), 1), g(A(), 1), h(A(), "")); }
