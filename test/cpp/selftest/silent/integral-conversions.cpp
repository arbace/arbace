// cpp-checker-cond-1224 (review, main's table): a class operand of built-in operators among several conversion functions -- the
// integral operators' by the integral one (g++ 15.2's; clang++ 23 refuses ~c, c % 3 and c << 1 beside operator double), a conversion
// to a class no candidate's -- g++ 15.2's values
extern "C" int printf(const char *, ...);
int g; struct S { int v; };
struct C { operator int() { return 5; } operator double() { return 2.5; } };
struct P { operator int() { return 7; } operator int *() { return &g; } };
struct K { operator int() { return 3; } operator S() { return S{1}; } };
int main() {
  C c; P p; K k; int sw = 0; switch (c) { case 5: sw = 1; break; default: break; }
  printf("%d %d %d %d\n", ~c, c % 3, c << 1, sw);
  printf("%d %d\n", ~p, p % 4);
  printf("%d %d %d %d\n", ~k, k + 1, !k, -k);
}
