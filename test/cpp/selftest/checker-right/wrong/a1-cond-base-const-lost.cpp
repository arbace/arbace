// cpp-checker-cond-1224 (review, a32a's q1-const-derived-base): a const derived lvalue beside a base lvalue, the qualifier lost ([expr.cond]/4.3.2)
extern "C" int printf(const char *, ...); int b = 1; struct B { int v; }; struct D : B { }; int main() { const D cd{{3}}; B a{4}; int n = 1; const B &r = n ? cd : a; return r.v; }
// error: cannot convert 'D' to 'B' implicitly (the conditional operator's operands of a class and it
