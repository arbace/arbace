// cpp-checker-cond-1224 (review, a32a's u4-const): a const object, its operator int not const ([over.match.funcs]/4)
extern "C" int printf(const char *, ...); int b = 1; struct C { operator int() { return 1; } }; int main() { const C c; return -c; }
// error: wrong type argument to unary minus
