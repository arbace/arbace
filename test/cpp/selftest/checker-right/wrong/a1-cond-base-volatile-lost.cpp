// cpp-checker-cond-1224 (review, a32a's q5-volatile-derived): a volatile derived lvalue beside a const base
extern "C" int printf(const char *, ...); int b = 1; struct B { int v; }; struct D : B { }; int main() { volatile D d{{3}}; const B a{4}; return (b ? d : a).v; }
// error: cannot convert 'D' to 'B' implicitly (the conditional operator's operands of a class and it
