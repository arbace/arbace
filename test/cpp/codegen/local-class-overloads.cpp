// cpp-words-1224: local classes and their statics in overloads told apart by a ref-qualifier, an explicit object parameter or a constraint, in two blocks, in an abi_tag function
extern "C" int printf(const char *, ...);
struct X { int h() & { struct L { int g() { static int n = 10; return ++n; } }; return L().g(); } int h() && { struct L { int g() { static int n = 20; return ++n; } }; return L().g(); }
  int e(this X &) { struct L { int g() { return 1; } }; return L().g(); } int e(this X &&) { struct L { int g() { return 2; } }; return L().g(); } int e(this const X &) { struct L { int g() { return 3; } }; return L().g(); } };
template <class T> struct Y { int f() requires (sizeof(T) > 1) { struct L { int g() { return 4; } }; return L().g(); } int f() requires (sizeof(T) == 1) { struct L { int g() { return 5; } }; return L().g(); } };
int k(int a) { int r = 0; { struct S { int g() { struct M { int v() { static int n = 0; return ++n; } }; return M().v(); } }; r += S().g(); } { struct S { int g() { struct M { int v() { static int n = 100; return ++n; } }; return M().v(); } }; r += S().g() * 2; } return r + a; }
[[gnu::abi_tag("t")]] inline int tg() { struct L { int g() { static int n = 30; return ++n; } }; return L().g(); }
int main() { X x; const X c; printf("%d ", x.h()); printf("%d ", X().h()); printf("%d ", x.h()); printf("%d %d %d ", x.e(), X().e(), c.e()); printf("%d %d ", Y<int>().f(), Y<char>().f()); printf("%d ", k(0)); printf("%d\n", tg()); }
