// cpp-friends-2-1224, the other side of main's dependent-base-lookup: bases a member class of a class template names that are not
// dependent stay searched -- B<int>, another member class of O (K, O::K), a local class's B<int> -- so v, F::g() and h() are B's.
// Expected "2 2 2 2 2" and "2 2 22" by [temp.dep.general]/3 (no dependent base); built as recommended, not ruled by the user/main,
// and not run by a compiler here.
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
