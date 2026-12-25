// cpp-headers-7-1224: GNU's compound literal of an array of a class with a constructor and a destructor, `(S[]){S(1), S(2)}`,
// bound to a reference parameter: a temporary array (GCC's manual: in C++ a compound literal is a temporary), its elements
// destroyed last to first at the full-expression's end, a block's literal too: both compilers' output (main's runs,
// 2026-12-24). Before, "expression CompoundLiteralExpr", cpp-headers-6-1224's loud refusal.
extern "C" int printf(const char *, ...);
int n; struct S { int k; S(int k) : k(k) {} S(const S &o) : k(o.k) {} ~S() { n = n * 10 + k; } };
int own(const S (&a)[2]) { return a[0].k * 10 + a[1].k + n * 100; }
int main() { printf("%d bound\n", own((S[]){S(1), S(2)})); printf("%d after\n", n); n = 0; { printf("%d block\n", own((S[2]){S(3), S(4)})); printf("%d in\n", n); } printf("%d out\n", n); }
