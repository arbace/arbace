// a32a's review of cpp-friends-1224 at 206aeb9495, its c/y3 (cpp-friends-review-1224.md); at C++23 clang 1 ; gxx 1 ; 
extern "C" int printf(const char *, ...);
template<class... X> void out(X... x) { ((void)printf("%d ", (int)x), ...); printf("\n"); }
template<class T> struct M; template<> struct M<int> { template<class U> static bool ok(U t); }; struct A { private: int p = 1; template<class U> friend bool M<int>::ok(U); }; template<class U> bool M<int>::ok(U t) { return requires { t.p; }; } int main() { out(M<int>::ok(A())); }
