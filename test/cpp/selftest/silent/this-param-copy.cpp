// cpp-explicit-inst-1224: a class that cannot be copied, with a conversion function whose object is by value; copying it asked for itself
extern "C" int printf(const char *, ...);
struct M { int v; M(int v) : v(v) {} M(const M &) = delete; operator int(this M m) { return m.v * 2; } }; struct W { M m; W(int k) : m(k) {} int t(this W w) { return w.m.v; } }; int main() { printf("%d\n", W(4).t()); return 0; }
