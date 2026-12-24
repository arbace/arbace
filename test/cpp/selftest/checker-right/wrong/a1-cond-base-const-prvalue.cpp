// cpp-checker-cond-1224 (review, a32a's q3-const-derived-prvalue): a const derived prvalue beside a base lvalue
extern "C" int printf(const char *, ...); int b = 1; struct B { int v; }; struct D : B { }; const D f() { return D{{3}}; } int main() { B a{4}; return (b ? f() : a).v; }
// error: cannot convert 'D' to 'B' implicitly (the conditional operator's operands of a class and it
