// cpp-diff-2-1223: the conditional operator's type and category, its operand that throws, [expr.cond]: `t ? k : ck` a const int lvalue,
// `t ? e : 300` an int, a base's and a derived object the base's lvalue; a class temporary on the comma's left.
extern "C" int printf(const char *, ...);
struct A { int x; A(int v) : x(v) {} A(const A &o) : x(o.x + 100) { copies++; } static int copies; }; int A::copies = 0;
struct P { int p = 7; }; struct D : P, A { int y; D(int v) : A(v), y(v + 1) {} };
enum E : unsigned char { e0, e1 = 9 }; enum F { f0, f1 = 70000 };
int T(int &) { return 1; } int T(const int &) { return 2; } int T(int &&) { return 3; } int T(const int &&) { return 4; }
int T(E) { return 5; } int T(unsigned) { return 6; } int T(double) { return 7; } int T(long) { return 8; }
int T(volatile int &) { return 9; }
int K(A &) { return 1; } int K(const A &) { return 2; } int K(A &&) { return 3; } int K(const A &&) { return 4; }
struct Q { int id; Q(int i) : id(i) { printf("+%d ", i); } ~Q() { printf("-%d ", id); } };
int g(int c) { int k = 5; int &r = c > 0 ? k : throw c; r++; return k; }
int h(int c) { try { return (c > 0 ? c : throw 3L) + (c > 1 ? 10 : throw 4); } catch (int i) { return -i; }
catch (long l) { return -100 - (int)l; } }
A mk(int c) { return c ? A(1) : throw 2.5; }
int q(int c) { try { Q a(1); int v = c ? (Q(2).id, 3) : throw (Q(3), 9); return v; } catch (int i) { return i; } }
struct R { int v; R(int x) : v(x) {} R(const R &o) : v(o.v + 100) {} int l() & { return 1; } int l() const & { return 2; } int l() && { return 3; }
  int l() const && { return 4; } };
struct RD : R { RD(int x) : R(x) {} }; struct Bits { int a : 4; int b; };
template <class X> X &&mv(X &x) { return static_cast<X &&>(x); }
template <class X, class Y> constexpr bool same = false; template <class X> constexpr bool same<X, X> = true;
int fa1(int x) { return x + 1; } int fa2(int x) { return x + 2; }
void functions(bool b) {
  int (&r)(int) = b ? fa1 : fa2; int (*p)(int) = &(b ? fa2 : fa1); printf("%d %d %d %d\n", r(1), p(2), (b ? fa1 : fa2)(3), (b ? fa1 : &fa2)(4));
  printf("%d%d\n", same<decltype(b ? fa1 : fa2), int (&)(int)>, same<decltype(b ? fa1 : &fa2), int (*)(int)>);
}
void categories(bool b) { // two xvalues, an lvalue and an xvalue, a const object and a temporary; bit-fields
  R s(1), t(2); const R cs(3); RD u(4); const RD cu(5); int i = 1, j = 2; Bits bf{2, 6}; const RD &cr = u;
  printf("%d %d %d %d\n", (b ? s : t).l(), (b ? mv(s) : mv(t)).l(), (b ? s : mv(t)).l(), (b ? cs : t).l());
  printf("%d %d %d %d %d\n", (b ? cs : R(1)).l(), (b ? cs : mv(cs)).l(), (b ? cu : RD(9)).l(), (b ? cs : u).l(), static_cast<const R &>(u).l());
  printf("%d%d%d%d\n", same<decltype(b ? mv(i) : mv(j)), int &&>, same<decltype(b ? mv(i) : j), int>, same<decltype(b ? bf.a : j), int &>,
      same<decltype(b ? cs : R(1)), const R>);
  R &&x = b ? mv(s) : mv(t); printf("%d %d\n", &x == &s, (b ? mv(s) : t).v); printf("%d %d\n", b ? bf.a : i, (b ? bf.a : bf.b) + 1);
  const R &r = b ? static_cast<const R &>(u) : cr; printf("%d %d\n", &r == &u, r.v);
}
int main(int argc, char **) {
  bool t = argc > 0, n = !t; int k = 1; const int ck = 2; volatile int vk = 3; E e = e1; F f = f1; double d = 1.5;
  printf("%d %d %d %d %d\n", T(t ? k : ck), T(t ? k : k), T(t ? k : 1), T(t ? vk : k), T(static_cast<int &&>(k)));
  printf("%d %d %d %d %d %d\n", T(t ? e : e0), T(t ? e : 1), T(t ? e : 1u), T(t ? e : d), T(t ? e : f), T(n ? e : 1L));
  printf("%d %d %d %d\n", n ? e : 300, n ? e : -1, t ? e : 300, n ? e : f);
  printf("%d %d %d\n", (int)sizeof(t ? e : 1), (int)sizeof(t ? e : e), (int)sizeof(t ? e : 1.0));
  const int &cr = t ? k : ck; k = 50; printf("%d %d\n", cr, &cr == &k); (t ? k : vk) = 51; printf("%d\n", k);
  A a(10); D b(20); const D cb(30); const A ca(40);
  const A &r1 = n ? a : b; printf("%d %d %d\n", r1.x, &r1 == &b, A::copies); A &r2 = t ? a : b; r2.x++;
  printf("%d %d\n", a.x, A::copies); (n ? a : b).x = 21; printf("%d %d\n", b.x, A::copies);
  const A &r3 = t ? cb : ca; printf("%d %d\n", r3.x, A::copies);
  printf("%d %d %d %d\n", K(t ? a : b), K(t ? a : ca), K(t ? a : (const A &)cb), K(n ? A(1) : b)); printf("%d\n", A::copies);
  A s = n ? a : D(60); printf("%d %d\n", s.x > 60, A::copies > 0);
  printf("%d %d %d %d\n", g(1), h(5), h(1), h(0)); try { g(-4); } catch (int i) { printf("c %d\n", i); } printf("%d\n", mk(1).x);
  try { mk(0); } catch (double x) { printf("%g\n", x); }
  printf("= %d\n", q(1)); printf("= %d\n", q(0)); int z = t ? k : throw; printf("%d\n", z); const char *str = n ? throw 1 : "yes";
  printf("%s\n", str);
  categories(t); functions(t);
}
