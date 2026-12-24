// cpp-packed-ref-1224: a const array of a packed class (range-for, an init-capture, a structured binding, a const member function):
// a99929's g7.cpp and g4.cpp (the review cpp-packed-ref-review-1224: g++ 15.2 at its pin takes them; the values it prints are not in the review,
// so the .out is what [dcl.init.ref]/5's temporaries give, read by hand), each reference to a packed field of `packed, aligned(4)` a temporary;
// clang++ 23 binds the field itself, and main's code generator did so in silence
extern "C" int printf(const char *, ...);
struct A { char c; int i __attribute__((packed, aligned(4))); int v[2] __attribute__((packed, aligned(4))); int sum() const { int s = 0; for (int x : v) s += x; return s; } };
struct A4 { char c; int a[2] __attribute__((packed, aligned(4))); };
int main() {
  A a{1, 2, {3, 4}}; const A &ca = a; auto l = [&r = ca.i] { return r; }; a.i = 5; printf("%d\n", l());
  for (const int &x : ca.v) { a.v[1] = 9; printf("%d ", x); } printf("%d\n", ca.sum());
  const auto &[x, y] = a.v; a.v[0] = 7; printf("%d\n", x);
  A4 s{1, {3, 4}}; const int (&ra)[2] = s.a; s.a[1] = 43; printf("%d\n", ra[1]);
  return 0; }
