// cpp-packed-ref-1224: an implicit or defaulted move of a class holding a packed field of a class with a move constructor and
// move assignment of its own, which g++ 15.2 takes: its implicit member moves `move(src.n)`, a cast's xvalue and no packed field
// (cp/method.cc), bound directly (a99929's w03, w09c, w11b, w33, c08 and c09 at 172ecd39e1, refused there "cannot bind packed
// field to 'NT&&'"); values by hand, each move adding 10 and each move assignment 1000
extern "C" int printf(const char *, ...); void p(int x) { printf("%d\n", x); } template <class T> T &&mv(T &x) { return static_cast<T &&>(x); }
#define PK __attribute__((packed, aligned(4)))
struct NT { int x; NT(int i) : x(i) {} NT(const NT &o) : x(o.x + 1) {} NT(NT &&o) : x(o.x + 10) {} NT &operator=(const NT &o) { x = o.x + 100; return *this; } NT &operator=(NT &&o) { x = o.x + 1000; return *this; } ~NT() {} };
struct A { char c; PK NT n; A(int i) : c(1), n(i) {} };
struct B { char c; PK NT n; B(int i) : c(1), n(i) {} B(B &&) = default; B(const B &) = default; };
struct E : A { using A::A; };
A f(A a) { return a; }
template <class T> void sw(T &a, T &b) { T t = mv(a); a = mv(b); b = mv(t); }
int main() {
  A a(7); A b = mv(a); p(b.n.x);
  p(f(7).n.x);
  A c(7), d(8); d = mv(c); p(d.n.x);
  A g(1), h(2); sw(g, h); p(g.n.x); p(h.n.x);
  B k(5); B l(mv(k)); p(l.n.x);
  E e(7); E e2 = mv(e); p(e2.n.x); auto lm = [m = mv(e2)] { return m.n.x; }; p(lm());
}
