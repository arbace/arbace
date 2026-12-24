// cpp-friends-2-1224, a80665d's q13: O::F declared before the member template, defined after it: O::F the friend
// g++ 15.2 and clang++ 23 print "1 0".
extern "C" int printf(const char *, ...);
template<class... X> void out(X... x) { ((void)printf("%d ", (int)x), ...); printf("\n"); }
#define G template<class T> static int g(T t) { return requires { t.p; }; }
// O::F declared before the member template, defined after it: O::F the friend (expected 1 0)
struct O { class F; template<class T> class C { int p = 1; friend class F; }; class F { public: G }; };
struct F { G };
int main() { out(O::F::g(O::C<int>()), F::g(O::C<int>())); }
