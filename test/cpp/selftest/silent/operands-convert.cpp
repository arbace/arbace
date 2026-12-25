// cpp-checker-cond-1224: class operands of the comma, the unary operators and the subscript (a32a's table, A2 to A4): the comma's
// right operand an lvalue of its class, built-in operators by a conversion function, an overloaded `operator,` and unary
// `operator&`; values by hand
extern "C" int printf(const char *, ...);
struct P { int v; operator int() const { return v * 2; } }; struct Q { int *p; operator int *() const { return p; } };
struct W { int k; }; int operator,(W a, W b) { return a.k * 10 + b.k; }
enum F { fa = 3 }; int operator&(F f) { return f * 2; } struct B { int v; }; int operator&(B &b) { return b.v + 1; }
int main() {
  int k = 1; P p{7}; (k, p).v = 9; printf("%d\n", p.v);
  printf("%d %d %d\n", -p, ~p, +p);
  int a[3] = {4, 5, 6}; Q q{a}; printf("%d %d %d\n", q[1], *q, 2[q]);
  W w1{4}, w2{5}; int x = (w1, w2); printf("%d\n", x);
  F e = fa; int y = &e; printf("%d\n", y);
  B b{1}; int z = &b; printf("%d\n", z);
}
