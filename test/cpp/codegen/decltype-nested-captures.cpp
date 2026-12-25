// cpp-words-1224: decltype((x)) of a capture named in nested lambdas: the innermost copy decides, const where its lambda is not mutable or copies through a reference to a const one
extern "C" int printf(const char *, ...);
template <class T> struct K { static constexpr int v = 0; }; template <class T> struct K<T &> { static constexpr int v = 1; }; template <class T> struct K<const T &> { static constexpr int v = 2; };
#define Q(e) K<decltype((e))>::v
int k(int &) { return 1; } int k(const int &) { return 2; }
struct S { int m; };
template <class... T> void pk(T... t) { [... x = t] { [x...]() mutable { ((printf("%d", Q(x))), ...); }(); [&] { ((printf("%d", Q(x))), ...); }(); }(); [t...] { ((printf("%d", Q(t))), ...); }(); [t...]() mutable { ((printf("%d", Q(t))), ...); }(); [=] { ((printf("%d", Q(t))), ...); }(); printf(" p\n"); }
int main() { int a = 1; const int ca = 2; int &ra = a; [&r = a] { [r] { printf("%d", Q(r)); }(); [r]() mutable { printf("%d", Q(r)); }(); [&r] { printf("%d", Q(r)); }(); printf("%d", Q(r)); }(); printf(" a\n");
 [&r = ca]() mutable { [r]() mutable { printf("%d", Q(r)); }(); [r] { printf("%d", Q(r)); }(); printf("%d", Q(r)); }(); [ra] { printf("%d", Q(ra)); }(); [ra]() mutable { printf("%d", Q(ra)); }(); [&ra] { printf("%d", Q(ra)); }(); printf(" b\n");
 [x = S{1}] { [x]() mutable { printf("%d", Q(x)); }(); printf("%d", Q(x)); }(); [ca]() mutable { printf("%d%d", Q(ca), k(ca)); }(); printf(" e\n"); pk(1, 2);
 [a] { [&] { [a]() mutable { printf("%d%d", Q(a), k(a)); }(); }(); [a]() mutable { printf("%d%d", Q(a), k(a)); }(); }(); [x = a]() mutable { [x] { decltype((x)) r = x; printf("%d%d", Q(x), k(r)); }(); [&x] { printf("%d", Q(x)); }(); }(); printf(" n\n"); }
