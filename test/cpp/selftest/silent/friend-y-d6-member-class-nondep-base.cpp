// cpp-friends-2-1224, the other side of a80665d's d4: a member class of a class template whose bases are not dependent, B<int> and
// another member class K of O, stays searched: B<int>::F and K::F the friends ([temp.dep.general]/3, as d2).
// Expected "0 1" and "0 1"; built as recommended, not ruled by the user/main, and not run by a compiler here.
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
