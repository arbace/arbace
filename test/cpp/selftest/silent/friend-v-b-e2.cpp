// a32a's review of cpp-friends-1224 at 206aeb9495, its b/e2 (cpp-friends-review-1224.md); at C++23 clang 1 1 0 1 0 1 ; gxx 1 1 0 1 0 1 ; 
extern "C" int printf(const char *, ...);
template<class... X> void out(X... x) { ((void)printf("%d ", (int)x), ...); printf("\n"); }
template<class T> struct M { template<class U> static bool h(U t) { return requires { t.p; }; } }; struct A { private: int p = 1; friend struct M<int>; friend struct M<A>; }; template<class T> struct B { private: int p = 1; friend struct M<T>; }; template<class T> struct C { private: int p = 1; template<class> friend struct M; friend T; }; int main() { out(M<int>::h(A()), M<A>::h(A()), M<char>::h(A()), M<int>::h(B<int>()), M<char>::h(B<int>()), M<char>::h(C<int>())); }
