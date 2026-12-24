// a32a's review of cpp-friends-1224 at 206aeb9495, its c/z5 (cpp-friends-review-1224.md); at C++23 clang 1 1 ; gxx 1 1 ; 
extern "C" int printf(const char *, ...);
template<class... X> void out(X... x) { ((void)printf("%d ", (int)x), ...); printf("\n"); }
struct A { struct iterator { int p = 1; }; private: int p = 1; template<class F> friend void each(const A &, F); template<class F> friend bool any(const A &, F &&, iterator); }; template<class F> void each(A const &t, F f) { f(requires { t.p; }); } template<class F> bool any(const A &t, F &&, A::iterator) { return requires { t.p; }; } int main() { int r = -1; each(A(), [&](bool b) { r = b; }); out(r, any(A(), 1, A::iterator())); }
