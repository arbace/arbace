// cpp-friends-2-1224, a806's q1 (its inner parameter renamed U): g++ 15.2 and clang++ 23 print "1 1", ::F and B<int>::F both friends,
// not a806's reading that a dependent base is not searched at the definition; ours as the compilers (a control).
extern "C" int printf(const char *, ...);
template<class... X> void out(X... x) { ((void)printf("%d ", (int)x), ...); printf("\n"); }
#define G template<class T> static int g(T t) { return requires { t.p; }; }
// the dependent base B<T> is not searched at the definition: ::F is the friend (expected 1 0)
struct F { G };
template<class T> struct B { struct F { template<class U> static int g(U u) { return requires { u.p; }; } }; };
template<class T> struct D : B<T> { int p = 1; friend class F; };
int main() { out(F::g(D<int>()), B<int>::F::g(D<int>())); }
