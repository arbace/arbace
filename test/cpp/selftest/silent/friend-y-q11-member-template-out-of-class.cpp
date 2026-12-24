// cpp-friends-2-1224, a80665d's q11: a member template defined out of its class, after O::F: O::F the friend
// g++ 15.2 and clang++ 23 print "1 0".
extern "C" int printf(const char *, ...);
template<class... X> void out(X... x) { ((void)printf("%d ", (int)x), ...); printf("\n"); }
#define G template<class T> static int g(T t) { return requires { t.p; }; }
// the member template defined out of its class, after O::F: O::F the friend (expected 1 0)
struct O { template<class T> class C; class F { public: G }; };
template<class T> class O::C { int p = 1; friend class F; };
struct F { G };
int main() { out(O::F::g(O::C<int>()), F::g(O::C<int>())); }
