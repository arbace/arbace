// cpp-loud-1224: a reference compared by address with what it is bound to, which the evaluator does not know (P2280R4), and decltype(auto) variables
extern "C" int printf(const char *, ...);
int m = 5, n; int *pm = &m; int &f() { return m; } int &r = m, &rp = *pm, &rf = f(); extern int &z; struct A { int a, b; } o; int &oa = o.a; int &z = n; bool t(int *p) { return p == &r; }
int s1 = &rp == &m, s2 = &r != &m ? 3 : 4, s3 = &rf == &m; struct T { int v = &rf == &m; } tt; int a[3] = {1, 2, 3}; decltype(auto) da = (a[1]); decltype(auto) db = a[1];
int g; struct S { int v; int &m; decltype(auto) mm() { return m; } }; S s{3, g}; decltype(auto) gm() { return s.m; } decltype(auto) gv() { return (s.v); }
const S cs{1, g}; void ov(int &) { printf("int& "); } void ov(const int &) { printf("const int& "); } decltype(auto) ck() { return cs.v; }
int main() { decltype(auto) ca = cs.v; ov(ca); ca = 4; decltype(auto) cb = (cs.v); ov(cb); decltype(auto) cc = ck(); ov(cc); printf("%d %d %d\n", ca, cs.v, cc); static bool b1 = &r == &rp; static bool b2 = &z == &m; static int b3 = &oa == &o.a ? 1 : 2; static bool b4 = &oa != &o.b; printf("%d %d %d %d %d %d %d %d %d %d\n", s1, s2, s3, tt.v, b1, b2, b3, b4, t(&m), &r == &m);
  int x = 1; int &q = x; decltype(auto) c = (x); decltype(auto) d = x; decltype(auto) e = q; decltype(auto) h = s.v; decltype(auto) i = (s.v); decltype(auto) j = s.m; decltype(auto) k = x + 1; a[1] = 7; c = 8; e++; i = 9; j = 10;
  printf("%d %d %d %d %d %d %d %d\n", da, db, x, d, h, s.v, g, k); gm() += 5; s.mm()++; gv() = 4; printf("%d %d\n", g, s.v); }
