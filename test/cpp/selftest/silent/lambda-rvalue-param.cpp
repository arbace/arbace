// cpp-native-ordinary-1225 (a58e): a lambda without a capture and with an rvalue reference parameter; its static invoker hands on the xvalue. 5355d325c0 refused it
extern "C" int printf(const char *, ...); template <class T> T &&fw(T &t) { return static_cast<T &&>(t); }
struct M { int v; M(int a) : v(a) {} M(M &&o) : v(o.v) { o.v = -1; } M(const M &) = delete; };
struct B { int s; B(int &&a, M &&m) : s(a) { M k(static_cast<M &&>(m)); s += k.v; } B(M m) : s(m.v) {} }; struct D : B { using B::B; };
template <class F> int ap(F f) { M m(4); return f(static_cast<M &&>(m), 2) + m.v; }
int run(int (*p)(M &&, int)) { M m(7); int r = p(static_cast<M &&>(m), 1); return r * 10 + m.v; } int gg(int) { return 3; }
int main() { auto l = [](M &&m, int k) { M n(static_cast<M &&>(m)); return n.v + k; }; auto g = [](auto &&x) { return ++x; }; int i = 5; int (*pg)(int &) = g; int (*pr)(int &&) = g; int a = 1; M mm(6);
  D d(static_cast<int &&>(a), static_cast<M &&>(mm)); D e(M(9)); auto fr = [](int (&&f)(int)) { return f(1); }; auto cr = [](const int &&x) { return x; }; int (*pc)(const int &&) = cr; auto ar = [](int (&&x)[2]) { return x[1]; }; int arr[2] = {1, 8};
  printf("%d %d %d %d %d %d %d %d %d %d %d %d\n", run(l), ap(l), g(i), pg(i), pr(9), i, d.s, mm.v, e.s, fr(gg), pc(4), ar(fw(arr))); }
