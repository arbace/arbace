// cpp-packed-ref-1224: a packed member of a class with a copy constructor of its own, an array of a class, reference members:
// a99929's g5.cpp (the review cpp-packed-ref-review-1224, g++ 15.2 at its pin, -O0 and -O2 alike), run: what g++ prints, each
// reference to a packed field of `packed, aligned(4)` a temporary of its value, which the code generator lays out; clang++ 23
// binds the field itself, and main's code generator did so in silence
extern "C" int printf(const char *, ...);
struct NT { int v; NT(int x) : v(x) {} NT(const NT &o) : v(o.v + 100) {} };
struct A { char c; NT n __attribute__((packed, aligned(4))); int i __attribute__((packed, aligned(4))); };
struct T { int i[3]; }; struct C { char c; T t __attribute__((packed, aligned(4))); };
struct R { const int &r; int k; };
int f(const T &t, C &c) { c.t.i[1] = 9; return t.i[1]; }
int main() { C c{1, {{1, 2, 3}}}; printf("%d\n", f(c.t, c)); A a{1, NT(4), 5}; const int &q = a.n.v; a.n.v = 6; printf("%d\n", q);
  R r{a.i, 3}; a.i = 8; printf("%d\n", r.r); R rs[2] = {{a.i, 1}, {a.i, 2}}; a.i = 9; printf("%d %d\n", rs[0].r, rs[1].r);
  const int &w = static_cast<const int &>(a.i); const int &w2 = static_cast<const int &>(a.n.v); a.i = 77; a.n.v = 78; int big[64]; for (int i = 0; i < 64; i++) big[i] = i; printf("%d %d %d\n", w, w2, big[5]);
  for (int i = 0; i < 3; i++) { const int &z = a.i; a.i += 1; printf("%d ", z); } printf("%d\n", a.i);
  int s = 0; for (int i = 0; i < 3; i++) { a.i = i; s += static_cast<const int &>(a.i); } printf("%d\n", s);
  return 0; }
