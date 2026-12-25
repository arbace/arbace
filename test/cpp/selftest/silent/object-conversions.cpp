// cpp-checker-cond-1224 (a32a's z05, z08, z10, z13, z35, z38): a class operand of built-in operators by the conversion function the
// object binds best and the operator takes, the values g++ 15.2's
extern "C" int printf(const char *, ...);
int g; enum class E { a = 1 }; enum U { u = 1 };
struct B { operator bool() { return true; } operator int *() { return &g; } };
struct C { operator E() { return E::a; } operator int() { return 4; } };
struct K { operator U() { return u; } operator int() { return 4; } };
struct D { operator int() { return 1; } operator double() { return 2.5; } };
struct Q { operator int() { return 1; } operator int() const { return 2; } };
struct R { operator int() & { return 3; } operator int() && { return 4; } };
int main() {
  B b; C c; K k; D d; Q q; const Q cq; R r; int x = 8; x >>= d; x |= d;
  printf("%d %d %d %d %d\n", b && true, b || false, c | 2, k | 2, x);
  printf("%d %d %d %d\n", -q, -cq, -r, -R());
}
