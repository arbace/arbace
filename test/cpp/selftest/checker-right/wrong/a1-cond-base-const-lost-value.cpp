// cpp-checker-cond-1224 (review, a32a's q2-const-derived-base-value): the same, the result's member read
extern "C" int printf(const char *, ...); int b = 1; struct B { int v; }; struct D : B { }; int main() { const D cd{{3}}; B a{4}; return (b ? cd : a).v; }
// error: cannot convert 'D' to 'B' implicitly (the conditional operator's operands of a class and it
