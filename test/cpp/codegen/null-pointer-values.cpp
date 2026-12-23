// cpp-diff-2-1223: an expression of type nullptr_t is evaluated before it becomes a null pointer, [conv.ptr]/1, [conv.mem]/1: `int *p = f()`
// had not called f.
extern "C" int printf(const char *, ...);
using N = decltype(nullptr); int n; N f() { n++; return nullptr; } struct A { int x; }; struct H { int *p; int A::*m; };
int *g() { return f(); } int A::*gm() { return f(); }
int h(int *) { return 1; } struct O { operator N() const { n += 10; return nullptr; } };
int main() {
  int *p = f(); printf("%d\n", n); p = f(); printf("%d\n", n); int A::*m = f(); printf("%d\n", n); m = f(); printf("%d\n", n);
  bool b(f()); printf("%d %d\n", b, n);
  printf("%d", p == f()); printf(" %d\n", n); printf("%d", f() == nullptr); printf(" %d\n", n); printf("%d", m == f());
  printf(" %d\n", n); h(f()); printf("%d\n", n); g(); gm(); printf("%d\n", n);
  H q{f(), f()}; printf("%d\n", n); long l;
  int (*fp)() = f(); printf("%d\n", n); auto x = true ? f() : p; printf("%d\n", n); p = (n++, nullptr); printf("%d\n", n); O o;
  p = o; printf("%d\n", n); m = o; printf("%d\n", n); l = !bool(f()); printf("%ld %d\n", l, n); if (f()) n = 0; printf("%d\n", n);
  N z = f(); p = z; printf("%d\n", n); int *r = {f()}; printf("%d\n", n); const N &cr = f(); p = cr;
  printf("%d %d\n", n, p == nullptr); }
