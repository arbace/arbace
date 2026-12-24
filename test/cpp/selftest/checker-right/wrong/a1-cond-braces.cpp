// cpp-checker-cond-1224 (review, a32a's i1-braces): a braced-init-list as the second operand
extern "C" int printf(const char *, ...); int b = 1; int main() { int x = b ? {1} : 2; return x; }
// error: a braced-init-list
