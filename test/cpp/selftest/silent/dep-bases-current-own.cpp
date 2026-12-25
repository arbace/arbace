// cpp-dep-bases-1225: the current instantiation's own names are found in it as a base, before a function's local ones; its dependent bases' are not
extern "C" int printf(const char *, ...); int v = 1; int k() { return 1; }
template <class T> struct B { int v = 2; int k() { return 2; } enum { e = 2 }; }; enum { e = 1 };
template <class T> struct O : B<T> { int w = 3; static int s() { return 3; } struct K {}; typedef O Self;
  int m() { enum { w = 9, u = 7 }; struct K { char c[5]; }; struct L : O { int a() { return w * 1000 + v * 100 + u * 10 + e; } int b() { return sizeof(K) * 10 + s() + k(); } }; struct L2 : O<T> { int a() { return w * 10 + v; } }; struct L3 : Self { int a() { return w * 10 + v; } }; printf("%d %d %d %d\n", L().a(), L().b(), L2().a(), L3().a()); return 0; }
  int n(); };
template <class T> int O<T>::n() { enum { w = 9 }; struct L : O { int a() { return w * 10 + v; } }; struct L2 : L { int a() { return w * 10 + v; } }; printf("%d %d\n", L().a(), L2().a()); return 0; }
int main() { O<int> o; o.m(); o.n(); O<char> c; c.m(); c.n(); }
