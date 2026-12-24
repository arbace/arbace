// cpp-small-1224: braced lists within a parenthesized one, and arrays whose bound a parenthesized list gives ([dcl.init.general]/16)
extern "C" int printf(const char *, ...);
struct S { int x; S(int i = 9) : x(i) {} }; struct P { int a, b; }; int g[](7, 8);
struct A { int a; int b = 7; int c; }; struct N { int x; A a; int y; }; struct Dg { int a[2]; int b; }; struct B1 { int i; }; struct B2 { int j; int k; }; struct BB : B1, B2 { int m; };
int main() {
  N n(1, {5}, 6); Dg d({1, 2}, 3); BB bc({1}, {2}); int b[2]({1}, 2); Dg e[2]({{1, 2}, 3}, {{4}, 5}); char cs[]("abc"); wchar_t ws[](L"de"); const char k[]("x");
  printf("%d %d %d %d %d %d\n", n.x, n.a.a, n.a.b, n.a.c, n.y, d.a[1] * 10 + d.b);
  printf("%d %d %d %d %d %d\n", bc.i, bc.j, bc.k, bc.m, b[0], b[1]);
  printf("%d %d %d %d %d %s %d\n", e[0].a[1], e[0].b, e[1].a[0], e[1].a[1], e[1].b, cs, (int)sizeof cs);
  printf("%d %d %d %d\n", (int)(sizeof ws / sizeof *ws), 4, (int)sizeof k, 4);
  S s[](1, 2, 3); P p[]({1, 2}, {3}); int a2[][2]({1, 2}, {3}); long l[](5);
  printf("%d %d %d %d %d %d %d\n", (int)sizeof s, s[2].x, (int)sizeof p, p[1].a, (int)sizeof a2, (int)sizeof g, (int)sizeof l);
}
