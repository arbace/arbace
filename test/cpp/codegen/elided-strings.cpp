// cpp-words-1224: elided braces with string literals: arrays of arrays, of classes and of classes with constructors, bounds in templates, literals in parentheses
extern "C" int printf(const char *, ...);
struct A2 { char s[2][3]; int n; }; struct Str { const char *p; Str(const char *q) : p(q) {} }; struct H { Str s; int n; }; struct I { Str s[2]; int n; };
struct A { char s[4]; int n; }; struct Em {}; struct V { int a[2]; };
template <class T> void f() { T a[] = {"ab"}; T b[] = {"ab", 1, "cd", 2, "ef"}; static T c[] = {{"ab", 1}, "cd"}; const T d[]{"xy", 3}; printf("%d %d %d %d %s %d\n", (int)(sizeof a / sizeof *a), (int)(sizeof b / sizeof *b), (int)(sizeof c / sizeof *c), (int)(sizeof d / sizeof *d), b[2].s, b[1].n); }
template <class T> void g() { T a[] = {1, 2, 3}; T b[][2] = {{1, 2, 3, 4}, 5, 6, 7}; printf("%d %d %d\n", (int)(sizeof a / sizeof *a), (int)(sizeof b / sizeof *b), a[1].a[1]); }
template <class C> void h() { C a[] = {("par")}; C b[] = {"abc"}; C c[][3] = {"ab", "cd"}; C d[] = {'a', 'b'}; printf("%d %d %d %d %s\n", (int)sizeof a, (int)sizeof b, (int)(sizeof c / sizeof *c), (int)sizeof d, a); }
template <class... T> int p(T... t) { V a[] = {t...}; return sizeof a / sizeof *a; }
const char gp[] = {(("pq"))}; char gq[][4] = {("ab"), "cd"}; const char *cs[] = {"a", ("b")}; wchar_t gw[] = {(L"xyz")};
struct C { A a[2]; int t; };
A2 a[] = {"ab", "cd", 5, "ef"}; void q1() { printf("%d %s %s %d %s %d\n", (int)(sizeof a / sizeof *a), a[0].s[0], a[0].s[1], a[0].n, a[1].s[0], a[1].n); }
C c[] = {"ab", 1, "cd", 2, 3, "ef", 4}; void q2() { printf("%d %s %s %d %s %d\n", (int)(sizeof c / sizeof *c), c[0].a[0].s, c[0].a[1].s, c[0].t, c[1].a[0].s, c[1].a[0].n); }
A ar[2][1] = {"ab", 1, "cd", 2}; void q3() { printf("%s %d %s %d\n", ar[0][0].s, ar[0][0].n, ar[1][0].s, ar[1][0].n); }
I ii[] = {"s", "t", 1, "u", "v"}; H hh[] = {"s", 1, "t", 2}; void q4() { printf("%d %s %s %d %s %s %d %d\n", (int)(sizeof ii / sizeof *ii), ii[0].s[0].p, ii[0].s[1].p, ii[0].n, ii[1].s[0].p, ii[1].s[1].p, ii[1].n, (int)(sizeof hh / sizeof *hh)); printf("%s %d %s %d\n", hh[0].s.p, hh[0].n, hh[1].s.p, hh[1].n); }
int main() { q1(); q2(); q3(); q4(); f<A>(); g<V>(); h<char>(); printf("%d %d %d %s %d %s %d\n", p(1, 2, 3), p(1), (int)sizeof gp, gq[1], (int)(sizeof cs / sizeof *cs), cs[1], (int)(sizeof gw / sizeof *gw)); }
