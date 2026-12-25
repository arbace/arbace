// cpp-friends-2-1224, a80665d's d3: the enclosing class template's dependent base not searched from its member class
// g++ 15.2 and clang++ 23 print "1 0" (main's ANSWERS.md; the macro's parameter renamed U, T in T being refused by both).
extern "C" int printf(const char *, ...);
template<class... X> void out(X... x) { ((void)printf("%d ", (int)x), ...); printf("\n"); }
#define G template<class U> static int g(U t) { return requires { t.p; }; }
// the dependent base of the enclosing class template: O<T>'s B<T> not searched from its member class C, ::F the friend (expected 1 0)
struct F { G };
template<class T> struct B { struct F { G }; };
template<class T> struct O : B<T> { class C { int p = 1; friend class F; }; };
int main() { out(F::g(O<int>::C()), B<int>::F::g(O<int>::C())); }
