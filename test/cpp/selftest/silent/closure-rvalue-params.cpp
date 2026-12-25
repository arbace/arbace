// cpp-join-1225: a captureless closure's static invoker hands an rvalue reference parameter on as an rvalue, [expr.prim.lambda.closure]/9: "cannot bind
// rvalue reference to an lvalue" once an rvalue reference bound no lvalue. By the pointer, generic, a class's, a const one, a reference to a function's.
extern "C" int printf(const char *, ...);
struct N { int v; N(int i) : v(i) {} N(N &&o) : v(o.v) { o.v = 0; } }; template <class T> struct G { T t; }; template <class T> T &&mv(T &t) { return static_cast<T &&>(t); }
int main() {
  auto a = [](int &&n) { return ++n; }; int (*p)(int &&) = a; int k = 3; int r = p(mv(k)); printf("%d %d %d\n", r, k, a(4));
  auto b = [](N &&n, int &i, const int &&q) -> int && { i += n.v + q; N m(mv(n)); return mv(i); }; int &&(*pb)(N &&, int &, const int &&) = b; N n(5); int &&t = pb(mv(n), k, 2); t++; printf("%d %d\n", k, n.v);
  auto g = [](auto &&x, auto y) { return x + y; }; int (*pg)(int &&, int) = g; printf("%d\n", pg(1, 2)); int (*pw)(G<N> &&) = [](G<N> &&w) { return w.t.v; }; printf("%d\n", pw(G<N>{N(8)}));
  int (*pf)(int (&&)(int)) = [](int (&&f)(int)) { return f(6); }; int (*pa)(int (&&)[2]) = [](int (&&x)[2]) { return x[1]; }; int ar[2] = {1, 9}; printf("%d %d\n", pf(*+[](int i) { return i * 2; }), pa(mv(ar))); int (*pv)(N) = [](N x) { return x.v; }; printf("%d\n", pv(N(7)));
}
