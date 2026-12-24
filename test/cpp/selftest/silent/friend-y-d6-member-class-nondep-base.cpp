// cpp-friends-2-1224, the other side of a80665d's d4: a member class of a class template whose base B<int> is not dependent stays
// searched, B<int>::F the friend; one whose base is another member class K of O (O::K), a member of the current instantiation and
// so a dependent base ([temp.dep.type], [temp.dep.general]/3), is not: ::F the friend.
// g++ 15.2 and clang++ 23.1.5 print "0 1" and "1 0" (main's measure, -O0).
extern "C" int printf(const char *, ...);
template<class... X> void out(X... x) { ((void)printf("%d ", (int)x), ...); printf("\n"); }
#define G template<class U> static int g(U t) { return requires { t.p; }; }
struct F { G };
template<class T> struct B { struct F { G }; };
template<class T> struct O {
  struct K { struct F { G }; };
  class C : public B<int> { int p = 1; friend class F; };
  class D : public O::K { int p = 1; friend class F; };
};
int main() { out(F::g(O<int>::C()), B<int>::F::g(O<int>::C())); out(F::g(O<int>::D()), O<int>::K::F::g(O<int>::D())); }
