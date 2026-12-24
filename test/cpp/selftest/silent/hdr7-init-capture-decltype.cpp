// cpp-headers-7-1224: an init-capture named in a decltype inside its own lambda, `static_cast<decltype(y)>(y)`, its declared
// type ([dcl.type.decltype]/1.3, [expr.prim.lambda.capture]/6), by copy and by reference, and an init-capture pack's,
// `fw<decltype(u)>(u)...`: g++ 15.2's and clang++ 23's output and names (NAME.names), alike (main's runs,
// 2026-12-24). Before, refused, "conversion from int to" the decltype left dependent ("* of a non-pointer" in its operand).
extern "C" int printf(const char *, ...);
template <class T> T &&fw(T &x) { return static_cast<T &&>(x); }
int s() { return 0; } template <class T, class... U> int s(T t, U... u) { return t * 10 + s(u...); }
template <class... T> int f(T... t) { return [...u = t]() mutable { return s(fw<decltype(u)>(u)...); }(); }
int main() {
  int y0 = 4;
  int a = [y = y0] { return static_cast<decltype(y)>(y) + (int)sizeof(decltype(y)); }();
  int b = [&r = y0] { decltype(r) q = r; q = 7; return r; }();
  printf("%d %d %d %d\n", a, b, y0, f(1, 2, 3));
}
