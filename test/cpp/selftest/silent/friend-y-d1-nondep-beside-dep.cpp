// cpp-friends-2-1224, a80665d's d1: a non-dependent base beside a dependent one, NB searched and B<T> not
// g++ 15.2 and clang++ 23 print "0 0 1" (main's ANSWERS.md; the macro's parameter renamed U, T in T being refused by both).
extern "C" int printf(const char *, ...);
template<class... X> void out(X... x) { ((void)printf("%d ", (int)x), ...); printf("\n"); }
#define G template<class U> static int g(U t) { return requires { t.p; }; }
// a non-dependent base beside a dependent one: NB is searched, B<T> is not ([temp.dep.general]/3), NB::F the friend (expected 0 0 1)
struct F { G };
struct NB { struct F { G }; };
template<class T> struct B { struct F { G }; };
template<class T> class D : public B<T>, public NB { int p = 1; friend class F; };
int main() { out(F::g(D<int>()), B<int>::F::g(D<int>()), NB::F::g(D<int>())); }
