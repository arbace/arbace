// cpp-checker-cond-1224 (review, a32a's i2-braces-right): a braced-init-list as the third operand
extern "C" int printf(const char *, ...); int b = 1; int main() { int x = b ? 1 : {2}; return x; }
// error: a braced-init-list
