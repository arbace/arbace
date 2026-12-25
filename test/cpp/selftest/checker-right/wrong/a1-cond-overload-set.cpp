// cpp-checker-cond-1224 (review, a32a's f5-overload-one-known): an overloaded function's name
extern "C" int printf(const char *, ...); int b = 1; int f() { return 3; } int f(int) { return 4; } int g() { return 5; } int main() { int (*p)() = b ? f : g; return p(); }
// error: names an overloaded function
