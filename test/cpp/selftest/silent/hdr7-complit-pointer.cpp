// cpp-headers-7-1224: GNU's compound literal of an array of a class with a constructor and a destructor converted to a
// pointer, the temporary array's first element, its elements destroyed last to first at the full-expression's end: both
// compilers' output (main's runs, 2026-12-24; g++ 15.2 takes it). Before, "expression CompoundLiteralExpr".
extern "C" int printf(const char *, ...);
int n; struct S { int k; S(int k) : k(k) {} S(const S &o) : k(o.k) {} ~S() { n = n * 10 + k; } };
int sum(const S *p, int c) { int r = 0; for (int i = 0; i < c; i++) r = r * 10 + p[i].k; return r; }
int main() { printf("%d literal\n", sum((S[]){S(1), S(2)}, 2)); printf("%d after\n", n); }
