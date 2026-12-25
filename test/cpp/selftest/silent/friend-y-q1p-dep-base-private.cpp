// cpp-friends-2-1224, a80665d's q1p: q1 with p private (D a class), a dependent base B<T> not searched at the definition nor at the instance ([temp.dep.general]/3), ::F the friend
// g++ 15.2 and clang++ 23 print "1 0".
extern "C" int printf(const char *, ...);
template<class... X> void out(X... x) { ((void)printf("%d ", (int)x), ...); printf("\n"); }
#define G template<class T> static int g(T t) { return requires { t.p; }; }
// q1 with p private (D a class): the dependent base B<T> is not searched at the definition, ::F the friend (expected 1 0)
struct F { G };
template<class T> struct B { struct F { template<class U> static int g(U u) { return requires { u.p; }; } }; };
template<class T> class D : public B<T> { int p = 1; friend class F; };
int main() { out(F::g(D<int>()), B<int>::F::g(D<int>())); }
