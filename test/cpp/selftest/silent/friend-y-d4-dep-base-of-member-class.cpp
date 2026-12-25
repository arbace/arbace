// cpp-friends-2-1224, a80665d's d4: a member class of a class template, its own base B<T> dependent on the enclosing template's parameter though the class is no template instance: not searched, ::F the friend
// g++ 15.2 and clang++ 23 print "1 0" (main's ANSWERS.md; the macro's parameter renamed U, T in T being refused by both).
extern "C" int printf(const char *, ...);
template<class... X> void out(X... x) { ((void)printf("%d ", (int)x), ...); printf("\n"); }
#define G template<class U> static int g(U t) { return requires { t.p; }; }
// a member class of a class template whose own base is dependent, C : B<T>: not searched, ::F the friend (expected 1 0)
struct F { G };
template<class T> struct B { struct F { G }; };
template<class T> struct O { class C : public B<T> { int p = 1; friend class F; }; };
int main() { out(F::g(O<int>::C()), B<int>::F::g(O<int>::C())); }
