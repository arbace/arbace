// cpp-packed-ref-1224: references bound to packed fields, a temporary of the value read after the field changes:
// a99929's g2.cpp (the review cpp-packed-ref-review-1224, g++ 15.2 at its pin, -O0 and -O2 alike), run: what g++ prints, each
// reference to a packed field of `packed, aligned(4)` a temporary of its value, which the code generator lays out; clang++ 23
// binds the field itself, and main's code generator did so in silence
extern "C" int printf(const char *, ...);
struct P2 { int x, y; };
struct A { char c; int i __attribute__((packed, aligned(4))); int a[2] __attribute__((packed, aligned(4))); P2 p __attribute__((packed, aligned(4))); int k; };
struct __attribute__((packed)) B { alignas(4) int i; alignas(8) int j; };
struct R { const int &r; }; struct R1 { const int &r; R1(A &a) : r(a.i) {} };
int byc(const int &r, A &s) { s.i = 7; return r; }
int byr(int &&r, A &s) { s.i = 8; return r; }
template <class T> int tc(const T &r, A &s) { s.i = 6; return r; }
int main() {
  A s{1, 2, {3, 4}, {5, 6}, 7};
  const int &r = s.i; s.i = 10; printf("%d %d\n", r, &r == &s.i);
  const int &q = s.a[1]; s.a[1] = 10; printf("%d\n", q);
  const P2 &p = s.p; s.p.y = 10; printf("%d\n", p.y);
  const int &u = s.p.x; s.p.x = 11; printf("%d\n", u);
  const int &k = s.k; s.k = 12; printf("%d\n", k);
  printf("%d\n", byc(s.i, s)); printf("%d\n", byr(static_cast<int &&>(s.i), s)); printf("%d\n", tc(s.i, s));
  int &&z = static_cast<int &&>(s.i); s.i = 20; int pad[4] = {1, 2, 3, 4}; printf("%d %d\n", z, pad[1]);
  const int &w = static_cast<const int &>(s.i); s.i = 21; printf("%d\n", w);
  const int &v = true ? s.i : s.k; s.i = 22; printf("%d\n", v);
  R rr{s.i}; s.i = 23; printf("%d\n", rr.r);
  auto l = [&s](const int &r) { s.i = 24; return r; }; printf("%d\n", l(s.i));
  int &c = (int &)s.i; s.i = 25; printf("%d\n", c);
  const int &e = *&s.i; s.i = 26; printf("%d\n", e);
  const auto &[x, y] = s.p; s.p.x = 27; printf("%d\n", x);
  B b{1, 2}; const int &bi = b.i; b.i = 28; const int &bj = b.j; b.j = 29; printf("%d %d\n", bi, bj);
  auto m = [&s] { const int &r = s.i; s.i = 30; return r; }; printf("%d\n", m());
  const int &g = ++s.i; s.i = 40; printf("%d\n", g);
  const int &h = (s.i = 41); s.i = 42; printf("%d\n", h);
  const int &n = (s.k, s.i); s.i = 43; printf("%d\n", n);
  return 0; }
