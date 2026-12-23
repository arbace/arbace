// A comma, a conditional and a subscript of classes with conversion functions: what is converted, what is not (fault-classes-1223).
extern "C" int printf(const char *, ...);
struct N { long a, b; N(int k) : a(k), b(k * 2) {} operator bool() const { printf("conv "); return a != 0; } };
struct P { int v; operator int() const { printf("int "); return v + 100; } };
struct Q { int v; operator int *() const { static int q[4] = {5, 6, 7, 8}; printf("ptr "); return q; } };
int ov(const N &n) { return n.b; } int ov(bool) { return -1; } int op(P p) { return p.v; } int op(int) { return -1; }
template <class T> int sz(T) { return sizeof(T); }
int f(int v) { printf("f%d ", v); return v; }
P cp(int k) { P a{1}, b{2}; return k ? a : b; }
P cq(int k) { P a{1}, b{2}; return (f(3), k ? a : b); }
enum class E : char { a = 'x' };
int main() {
  N n(3); P p{7}; Q q{0};
  printf("%d ", (int)sizeof((0, n))); printf("%d ", ov((f(1), n))); auto c = (f(2), p); printf("%d %d ", (int)sizeof c, op((0, p))); (f(1), p).v = 9; printf("%d ", p.v);
  printf("%d %d %d\n", sz((0, n)), cp(1).v, cq(0).v);
  printf("%d %d ", op(1 ? p : P{3}), (0 ? P{1} : p).v); const N &r = true ? n : N(5); printf("%d ", (int)(&r == &n)); printf("%d ", (int)r.b); printf("%d %d\n", *(q + 1), *(q + 2));
  switch (p) { case 109: printf("sw "); break; default: printf("dflt "); } printf("%d %d %d ", p + 1, -p, p ? 1 : 0); printf("%d ", !n); printf("%d\n", n && p); 
  int arr[120]; arr[p] = 4; printf("%d %d ", arr[109], (int)(E::a) + 1); E e = E::a; printf("%d %d\n", e == E::a, (int)sizeof(0, e)); P &pr = (f(4), p); pr.v = 1; printf("%d %d\n", p.v, (int)sizeof(char(0), 'c'));
}
