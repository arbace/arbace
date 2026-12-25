// cpp-friends-2-1224, the other side of main's dependent-base-lookup: a member class's base B<int>, and a local class's, are not
// dependent and stay searched (v, F::g(), h() are B's: 2); a base that is another member class of O (K, O::K) is a member of the
// current instantiation, a dependent base ([temp.dep.type], [temp.dep.general]/3): v and F::g() there are the namespace's (1).
// g++ 15.2 and clang++ 23.1.5 print "2 2 2 1 1" and "2 1 22" (main's measure, -O0).
extern "C" int printf(const char *, ...);
int v = 1; struct F { static int g() { return 1; } }; int h() { return 1; }
template <class T> struct B { int v = 2; struct F { static int g() { return 2; } }; int h() { return 2; } };
template <class T> struct O {
  struct C : public B<int> { int a() { return v; } int b() { return F::g(); } int c() { return h(); } };
  struct K : B<int> {};
  struct D : K { int a() { return v; } };
  struct E : O::K { int b() { return F::g(); } };
};
template <class T> int loc() { struct L : B<int> { int a() { return v; } int b() { return h(); } }; L l; return l.a() * 10 + l.b(); }
int main() { O<int>::C c; O<int>::D d; O<int>::E e; printf("%d %d %d %d %d\n", c.a(), c.b(), c.c(), d.a(), e.b());
             printf("%d %d %d\n", O<char>::C().a(), O<char>::D().a(), loc<int>()); }
