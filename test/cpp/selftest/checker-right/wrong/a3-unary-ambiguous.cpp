// cpp-checker-cond-1224 (review, a32a's u1-ambiguous-unary): operator int and operator long, unary minus ([over.match.oper]/7)
extern "C" int printf(const char *, ...); int b = 1; struct C { operator int() { return 1; } operator long() { return 2; } }; int main() { C c; return -c; }
// error: ambiguous call (a class operand of a built-in operator
