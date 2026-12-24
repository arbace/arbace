// cpp-friends-2-1224, main's dependent-base-lookup: the members of a class whose base depends on an enclosing template's parameter (a member
// class of a class template, a member template of a class, a local class of a function template): unqualified lookup finds the
// namespace's names, [temp.dep.general]/3; this->v the base's.
// g++ 15.2 and clang++ 23 print "1 1 1 1 2" and "1 1 11" (main's ANSWERS.md).
extern "C" int printf(const char *, ...);
// members of a member class with a dependent base: unqualified lookup finds the namespace's
int v = 1; struct F { static int g() { return 1; } }; int h() { return 1; }
template <class T> struct B { int v = 2; struct F { static int g() { return 2; } }; int h() { return 2; } static int s() { return 2; } };
int s() { return 1; }
template <class T> struct O { struct C : public B<T> { int a() { return v; } int b() { return F::g(); } int c() { return h(); } int d() { return s(); } int e() { return this->v; } }; };
struct N { template <class T> struct I : B<T> { int a() { return v; } int b() { return F::g(); } }; };
template <class T> int loc() { struct L : B<T> { int a() { return v; } int b() { return h(); } }; L l; return l.a() * 10 + l.b(); }
int main() { O<int>::C c; printf("%d %d %d %d %d\n", c.a(), c.b(), c.c(), c.d(), c.e()); N::I<int> i; printf("%d %d %d\n", i.a(), i.b(), loc<int>()); }
