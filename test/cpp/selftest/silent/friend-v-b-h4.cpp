// a32a's review of cpp-friends-1224 at 206aeb9495, its b/h4 (cpp-friends-review-1224.md); at C++23 clang 1 1 1 ; gxx 1 1 1 ; 
extern "C" int printf(const char *, ...);
template<class... X> void out(X... x) { ((void)printf("%d ", (int)x), ...); printf("\n"); }
struct G { template<class T> static constexpr bool f(T t) { return requires { t.p; }; } }; typedef G GG; struct B { friend GG; private: int p = 1; }; struct C { friend G; private: int p = 1; }; struct D { friend class G; private: int p = 1; }; int main() { out(G::f(B()), G::f(C()), G::f(D())); }
