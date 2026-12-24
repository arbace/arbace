// cpp-checker-cond-1224 (review, a32a's q7-xvalue-const-lost): a const derived xvalue beside a base xvalue
extern "C" int printf(const char *, ...); int b = 1; struct B { int v; }; struct D : B { }; int main() { const D d{{3}}; B a{4}; B r = b ? static_cast<const D &&>(d) : static_cast<B &&>(a); return r.v; }
// error: cannot convert 'D' to 'B' implicitly (the conditional operator's operands of a class and it
