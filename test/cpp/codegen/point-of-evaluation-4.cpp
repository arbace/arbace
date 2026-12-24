// cpp-late-init-1224: a class local to a closure's body at namespace scope is complete there though the initializer began before it (its scopes, not its
// path, tell); a class defined later in the file, a header's too (sizeof asked without a check), has no layout yet: it had recursed.
extern "C" int printf(const char *, ...);
struct B; template <class T, int = sizeof(T)> constexpr int f(T *) { return 1; } constexpr int f(void *) { return 2; }
auto l2 = [] { struct Z { int q; struct Y { char c[3]; }; }; return f((Z *)0) * 100 + f((Z::Y *)0) * 10 + f((B *)0); }; int y = l2();
auto l3 = [](auto x) { struct Z { decltype(x) q; }; Z z{x}; return f(&z) * 10 + f((B *)0); }; int w = l3(1);
int v = [] { struct Z { int q; int g() { return f(this) + f((B *)0); } }; return Z().g(); }(); struct B { int i; };
struct M { int k = [] { struct Z { int q; }; return f((Z *)0) * 10 + f((M *)0); }(); static int s() { return [] { struct W { int i; }; return f((W *)0); }(); } }; int u = M().k + M::s();
# 1 "/usr/include/later.h" 1 3
struct Hx; inline int eh() { return f((Hx *)0); } struct Hx { int i; }; inline int lh() { return f((Hx *)0); }
# 20 "later.cpp" 2
struct Lm { int m; int a() { struct L { static int k() { return f((Lm *)0) * 10 + f((L *)0); } }; return L::k(); } int b = [] { struct Q { int g() { return f((Lm *)0) * 10 + f(this); } }; return Q().g(); }(); template <class T> int c() { struct L { static int k() { return f((T *)0) * 10 + f((L *)0); } }; return L::k(); } int d(int x = [] { struct R { int g() { return f((Lm *)0); } }; return R().g(); }()) { return x; } };
int main() { printf("%d %d %d %d\n", Lm().a(), Lm().b, Lm().c<Lm>(), Lm().d()); printf("%d %d\n", eh(), lh()); printf("%d %d %d %d\n", y, w, v, u); }
