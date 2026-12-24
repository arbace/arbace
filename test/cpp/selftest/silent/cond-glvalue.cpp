// cpp-checker-cond-1224: the conditional operator's glvalues ([expr.cond]/4.1, /5) as a reference binds them, no copy: a const
// and a plain lvalue of a class whose copy constructor is deleted, two xvalues, a base's and a derived lvalue, a packed field, a
// volatile scalar assigned through it, two functions; each value the operand's own object's after it changed (by hand)
extern "C" int printf(const char *, ...);
struct M { int i = 1; M() = default; M(M &&) = default; M(const M &) = delete; };
struct A { int x; }; struct B : A { int k = 4; };
struct P { char c; M m __attribute__((packed, aligned(4))); };
template <class T> T &&mv(T &x) { return static_cast<T &&>(x); }
int main() {
  bool y = true, n = false; M m, m2; const M &cm = m2; A a{5}; B b; b.x = 6; P p;
  const M &r1 = y ? cm : m; m2.i = 7; printf("%d\n", r1.i);
  const M &r2 = n ? cm : m; m.i = 8; printf("%d\n", r2.i);
  const M &&r4 = n ? static_cast<const M &&>(cm) : mv(m); m.i = 9; printf("%d\n", r4.i);
  A &r12 = n ? a : b; r12.x = 10; printf("%d %d\n", a.x, b.x);
  const A &r13 = y ? b : static_cast<const A &>(a); b.x = 11; printf("%d\n", r13.x);
  A &&r14 = y ? mv(b) : mv(a); r14.x = 12; printf("%d\n", b.x);
  const M &r7 = y ? static_cast<const M &>(p.m) : p.m; p.m.i = 13; printf("%d\n", r7.i);
  int k = 0; volatile int vk = 0; (y ? k : vk) = 14; printf("%d\n", k);
  int (&f)(const char *, ...) = n ? printf : printf; f("%d\n", 15);
}
