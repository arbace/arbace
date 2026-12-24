// cpp-checker-cond-1224 (review, a32a's s2-ambiguous): operator int * and operator long *, subscript
extern "C" int printf(const char *, ...); int b = 1; int g[2]; long h[2]; struct C { operator int *() { return g; } operator long *() { return h; } }; int main() { C c; return c[1]; }
// error: ambiguous call (a class operand of a built-in operator
