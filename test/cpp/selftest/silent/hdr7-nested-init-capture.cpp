// cpp-headers-7-1224: an init-capture named in a nested lambda, an entity of the enclosing call operator's body
// ([expr.prim.lambda.capture]/6), captured by the nested lambda as a variable of that body: by its default, & and =, explicitly,
// [x] and [&x], two lambdas down, by a mutable nested lambda and in a mutable enclosing one, of a by-reference init-capture, beside
// `this`, by a generic nested lambda, and in sizeof alone, no capture. Before, a crash of the code generator.
extern "C" int printf(const char *, ...);
struct S { int m = 5; int f() { return [this, x = 1] { return [&] { return x + m; }(); }(); } };
int main() {
  auto r = [x = 4] { return [&] { return x + 1; }(); };
  auto c = [x = 4] { return [=] { return x + 2; }(); };
  auto m = [x = 4]() mutable { [&] { ++x; }(); return x; };
  auto e = [x = 4] { return [x] { return x * 2; }(); };
  auto er = [x = 4]() mutable { [&x] { x += 3; }(); return x; };
  auto d = [x = 4] { return [&] { return [&] { return x * 3; }(); }(); };
  auto mc = [x = 4] { int a = [=]() mutable { return ++x; }(); return a * 10 + x; };
  int v = 1;
  auto br = [&w = v] { return [&] { return w += 1; }(); };
  auto bc = [&w = v] { return [=] { return w + 10; }(); };
  auto g = [x = 4] { return [&](auto y) { return x + y; }(2); };
  auto z = [x = 4] { return [] { return (int)sizeof(x); }(); };
  S s;
  printf("%d ref\n%d copy\n%d mutable\n%d explicit\n%d explicit ref\n", r(), c(), m(), e(), er());
  printf("%d two down\n%d mutable copy\n", d(), mc());
  int b1 = br();
  printf("%d %d by-reference init-capture\n%d its copy\n", b1, v, bc());
  printf("%d this\n%d generic\n%d sizeof\n", s.f(), g(), z());
}
