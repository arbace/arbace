// cpp-friends-2-1224, a80665d's d5: the base the template parameter itself, not searched
// g++ 15.2 and clang++ 23 print "1 0" (main's ANSWERS.md; the macro's parameter renamed U, T in T being refused by both).
extern "C" int printf(const char *, ...);
template<class... X> void out(X... x) { ((void)printf("%d ", (int)x), ...); printf("\n"); }
#define G template<class U> static int g(U t) { return requires { t.p; }; }
// the base is the template parameter itself, D<T> : T: not searched, ::F the friend (expected 1 0)
struct F { G };
struct HasF { struct F { G }; };
template<class T> class D : public T { int p = 1; friend class F; };
int main() { out(F::g(D<HasF>()), HasF::F::g(D<HasF>())); }
