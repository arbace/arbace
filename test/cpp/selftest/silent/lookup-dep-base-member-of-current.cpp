// cpp-friends-2-1224, main's third row: K's own base chain is not dependent (K : B<int>), but K is a member of the current
// instantiation, so a base naming it is a dependent base however it is reached -- an alias `using KK = K;`, `O<T>::K`, an alias of
// `typename O<T>::K` -- and v, F::g() in the derived class are the namespace's ([temp.dep.type], [temp.dep.general]/3); this->v is
// K's (B<int>'s).
// Expected "1 1 1 1 1 1 2", treated as K per main's ruling; not run by a compiler here.
extern "C" int printf(const char *, ...);
int v = 1; struct F { static int g() { return 1; } };
template <class T> struct B { int v = 2; struct F { static int g() { return 2; } }; };
template <class T> struct O {
  struct K : B<int> {};
  using KK = K;
  using TK = typename O<T>::K;
  struct C : KK { int a() { return v; } int b() { return F::g(); } };
  struct D : O<T>::K { int a() { return v; } int b() { return F::g(); } };
  struct E : TK { int a() { return v; } int b() { return F::g(); } int c() { return this->v; } };
};
int main() { O<int>::C c; O<int>::D d; O<int>::E e; printf("%d %d %d %d %d %d %d\n", c.a(), c.b(), d.a(), d.b(), e.a(), e.b(), e.c()); }
