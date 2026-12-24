// cpp-list-elision-1224: a closure's default arguments ([expr.prim.lambda.closure]/3), which the checker alone had kept: `lam()` was refused.
extern "C" int printf(const char *, ...);
int n = 5; int f() { return ++n; }
template <class T> int t(T x) { auto g = [](T a, T b = T(3)) { return a * b; }; return g(x) + g(x, 1); }
int main() { auto lam = [](int x = 7) { return x + 1; }; auto l2 = [](int a, int b = f(), int c = 4) { return a * 100 + b * 10 + c; }; auto l3 = [](auto a, int b = 2) { return a * b; }; auto l4 = [k = 3](int x = sizeof(int)) mutable { return k++ + x; };
  printf("%d %d %d %d %d\n", lam(), lam(1), l2(1, 2), l3(4), t(5)); printf("%d\n", l2(1)); printf("%d\n", l4()); printf("%d\n", l4(1)); int (*p)(int) = lam; printf("%d %d\n", p(2), [](int y = 9) { return y; }()); }
