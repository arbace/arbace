// cpp-checker-cond-1224: the conditional operator's type and value category ([expr.cond]/4-7), class operands of each value category
// and cv mix, a deleted copy or move constructor, a packed and a plain field, a base and a derived class (main's m4.cpp and m5.cpp)
struct M { int i = 1; M() = default; M(M &&) = default; M(const M &) = delete; }; struct N { int i = 1; N() = default; N(const N &) = default; N(N &&) = delete; };
struct A { int x; }; struct B : A { }; struct P { char c; M m __attribute__((packed, aligned(4))); }; struct F { char c; M m; };
template <class T> T &&mv(T &x) { return static_cast<T &&>(x); }
void f(bool y, M &m, const M &cm, M &m2, N &n, const N &cn, A &a, const A &ca, B &b, const B &cb, F &pf, P &pp) {
  const M &r1 = y ? cm : m; const M &r2 = y ? m : cm; M &r3 = y ? m : m2;
  const M &&r4 = y ? static_cast<const M &&>(cm) : mv(m); M &&r5 = y ? mv(m) : mv(m2);
  const M &r6 = y ? static_cast<const M &>(pf.m) : pf.m; const M &r7 = y ? static_cast<const M &>(pp.m) : pp.m;
  const N &r8 = y ? cn : n; N &&r9 = y ? mv(n) : mv(n);
  const A &r10 = y ? ca : b; const A &r11 = y ? cb : a; A &r12 = y ? a : b; const A &r13 = y ? b : ca; A &&r14 = y ? mv(a) : mv(b);
  (void)r1; (void)r2; (void)r3; (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)r13; (void)r14;
}
int main() { }
