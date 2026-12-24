// cpp-friends-2-1224, a80665d's q12: a member template of a class template, O3<X>::F declared after it: ::F the friend
// g++ 15.2 and clang++ 23 print "0 1".
extern "C" int printf(const char *, ...);
template<class... X> void out(X... x) { ((void)printf("%d ", (int)x), ...); printf("\n"); }
#define G template<class T> static int g(T t) { return requires { t.p; }; }
// a member template of a class template: O3<X>::F declared after the template, ::F the friend (expected 0 1)
template<class X> struct O3 { template<class T> class C { int p = 1; friend class F; }; class F { public: G }; };
struct F { G };
int main() { out(O3<int>::F::g(O3<int>::C<int>()), F::g(O3<int>::C<int>())); }
