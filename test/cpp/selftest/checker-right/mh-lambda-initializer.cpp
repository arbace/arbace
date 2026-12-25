// Lambdas in default member initializers: k is the global (3), a lambda's own parameter k its own; [=] and [this] there. Expected: 3 10 4 6
extern "C" int printf(const char *, ...);
int k = 3;
struct S { int a = [] { return k; }(); int b = [](int k) { return k * 2; }(5); int c = [=] { return k + 1; }(); int d = [this] { return a + k; }(); S(int k) {} };
int main() { S s(10); printf("%d %d %d %d\n", s.a, s.b, s.c, s.d); }
