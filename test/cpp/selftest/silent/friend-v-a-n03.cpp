// a32a's review of cpp-friends-1224 at 206aeb9495, its a/n03 (cpp-friends-review-1224.md); at C++23 clang 1 1 1 0 ; gxx 1 1 1 0 ; 
extern "C" int printf(const char *, ...);
template<class... X> void out(X... x) { ((void)printf("%d ", (int)x), ...); printf("\n"); }
template<class T> bool is(T); namespace n { template<class T> bool is(T); struct A { private: int p = 1; template<class T> friend bool :: is(T); template<class T> friend bool ::n::is(T); }; struct B { private: int p = 1; template<class T> friend bool ::/*c*/is(T); }; template<class T> bool is(T t) { return requires { t.p; }; } } template<class T> bool is(T t) { return requires { t.p; }; } int main() { out(::is(n::A()), n::is(n::A()), ::is(n::B()), n::is(n::B())); }
