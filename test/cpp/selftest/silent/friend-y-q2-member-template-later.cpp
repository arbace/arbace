// cpp-friends-2-1224, a806's q2: g++ 15.2 and clang++ 23 print the .out (main's run).
extern "C" int printf(const char *, ...);
template<class... X> void out(X... x) { ((void)printf("%d ", (int)x), ...); printf("\n"); }
#define G template<class T> static int g(T t) { return requires { t.p; }; }
// a member template of O: O::F declared after the template, ::F the friend (expected 0 1)
struct O { template<class T> class C { int p = 1; friend class F; }; class F { public: G }; };
struct F { G };
int main() { out(O::F::g(O::C<int>()), F::g(O::C<int>())); }
