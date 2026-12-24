// cpp-words-1224: decltype and decltype(auto) of members (their declared types, whatever the object), of captured variables in parentheses (the closure's member, [expr.prim.id.unqual]/3), static members of reference type through an object
extern "C" int printf(const char *, ...); template <class T> struct N { static constexpr const char *s = "?"; };
#define NAME(...) template <> struct N<__VA_ARGS__> { static constexpr const char *s = #__VA_ARGS__; };
NAME(int) NAME(const int) NAME(int &) NAME(const int &) NAME(int &&) NAME(const int &&)
template <class T> void w() { printf("%s\n", N<T>::s); }
struct S { int k; int &r; };
template <class T> decltype(auto) get(const T &t) { return t.k; }
decltype(auto) got(const S &t) { return t.k; }
template <class T> decltype(auto) gv(const T &t) { decltype(auto) x = t.k; return 0; }
int main() { int i = 0; const S s{1, i}; w<decltype(get(s))>(); w<decltype(got(s))>(); get(s); w<decltype(get(s))>();
int x = 1; auto m = [=] { w<decltype((x))>(); w<decltype(x)>(); int y = x; w<decltype((x))>(); }; m(); auto q = [=]() mutable { w<decltype((x))>(); return x; }; q(); }
struct Z { static int &sr; static const int sk; int a[2]; mutable int m; int f() const { w<decltype(this->m)>(); w<decltype((m))>(); w<decltype(a[0])>(); return 0; } }; int zz; int &Z::sr = zz; const int Z::sk = 4;
template <class T> decltype(auto) h1(const T &t) { return t.sr; } template <class T> decltype(auto) h2(const T &t) { return t.sk; } template <class T> decltype(auto) h3(const T &t) { return (t.m); } template <class T> decltype(auto) h4(T &t) { return t.a; }
struct D1 { D1() { const Z z{}; w<decltype(z.sr)>(); w<decltype(z.sk)>(); w<decltype((z.m))>(); w<decltype(h1(z))>(); w<decltype(h2(z))>(); w<decltype(h3(z))>(); z.f(); int x = 1; int &rx = x; const int c = 1;
auto g = [=](auto q) { w<decltype((x))>(); w<decltype((rx))>(); w<decltype(rx)>(); int y = x + rx; w<decltype((x))>(); return [&] { w<decltype((x))>(); }(); }; g(1);
auto g2 = [x, &rx, z2 = x](auto q) mutable { w<decltype((x))>(); w<decltype((rx))>(); w<decltype((z2))>(); w<decltype(z2)>(); }; g2(1); [&] { w<decltype((x))>(); [=] { w<decltype((x))>(); w<decltype((c))>(); }(); }(); [=, &x] { w<decltype((x))>(); w<decltype((q0))>(); }(); } int q0 = 0; } d1;
