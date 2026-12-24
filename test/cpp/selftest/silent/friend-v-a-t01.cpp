// a32a's review of cpp-friends-1224 at 206aeb9495, its a/t01 (cpp-friends-review-1224.md); at C++23 clang 1 0 0 1 1 0 ; gxx 1 0 0 1 1 0 ; 
extern "C" int printf(const char *, ...);
template<class... X> void out(X... x) { ((void)printf("%d ", (int)x), ...); printf("\n"); }
struct G { template<class T> static constexpr bool f(T t) { return requires { t.p; }; } }; template<class F> struct A { friend F; private: int p = 1; }; typedef G GG; struct B { friend GG; private: int p = 1; }; struct J { template<class T> static constexpr bool f(T t) { return requires { t.p; }; } }; int main() { out(G::f(A<G>()), G::f(A<int>()), J::f(A<G>()), J::f(A<J>()), G::f(B()), J::f(B())); }
