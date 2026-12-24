// a32a's review of cpp-friends-1224 at 206aeb9495, its c/z1 (cpp-friends-review-1224.md); at C++23 clang 1 1 1 1 ; gxx 1 1 1 1 ; 
extern "C" int printf(const char *, ...);
template<class... X> void out(X... x) { ((void)printf("%d ", (int)x), ...); printf("\n"); }
template<class T> struct A { typedef T V; struct Q {}; private: int p = 1; template<class U> friend bool f(U, V); template<class U> friend bool g(A<U>, U); friend bool h(A, V); template<class U> friend bool k(A<T>, U); }; template<class U> bool f(U t, int) { return requires { t.p; }; } template<class U> bool g(A<U> t, U) { return requires { t.p; }; } bool h(A<int> t, int) { return t.p; } template<class U> bool k(A<int> t, U) { return requires { t.p; }; } int main() { A<int> a; out(f(a, 1), g(a, 1), h(a, 1), k(a, 'c')); }
