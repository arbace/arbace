// cpp-owed-4-1225: a mutable member of a constexpr object, or a part of one, is read when the program runs, [expr.const]/5.9: what an earlier
// initializer wrote; one of an object made within the evaluation is read there
extern "C" int printf(const char *, ...); int g;
struct M { mutable int m; int *p; }; constexpr M cm{1, &g}; int mod = (cm.m = 7, 0);
struct T { int a; int *p; }; T t = {cm.m, cm.p};
struct N { mutable int m; int k; }; constexpr N n{1, 2}; int mod2 = (n.m = 8, 0); int r1 = n.m; T t2 = {n.m, &g}; T t3 = {n.k, &g}; const int r2 = n.m; static int sr() { static int s = n.m; return s; }
struct In { int a[2]; int b; }; struct O { mutable In in; int z; }; constexpr O o{{{1, 2}, 3}, 4}; int mod3 = (o.in.a[1] = 9, o.in.b = 10, 0); int r3 = o.in.a[1], r4 = o.in.b; T t4 = {o.in.a[1] + o.in.b, &g}; T t5 = {o.z, &g};
constexpr const N &rn = n; T t6 = {rn.m, &g}; constexpr const N *pn = &n; T t7 = {pn->m, &g}; int r5 = pn->m;
constexpr N an[2] = {{1, 2}, {3, 4}}; int mod4 = (an[1].m = 11, 0); int r6 = an[1].m; T t8 = {an[1].m, &g}; T t9 = {an[1].k, &g};
struct D : N { int q; }; constexpr D d{{1, 2}, 3}; int mod5 = (d.m = 12, 0); int r7 = d.m; T t10 = {d.m, &g};
struct C { mutable int m; int k; constexpr int get() const { return m; } constexpr int gk() const { return k; } }; constexpr C c{1, 2}; int mod6 = (c.m = 13, 0); int r8 = c.get(); T t11 = {c.get(), &g}; T t12 = {c.gk(), &g}; T t13[1] = {{n.m, &g}};
constexpr int local() { N x{5, 6}; x.m = 20; const N y = x; const N &z = y; z.m++; return z.m * 100 + y.m + N{3, 4}.m; } constexpr int lk = local(); static_assert(lk == 2124);
constexpr int ka = N{7, 8}.m; constexpr int kk = n.k; static_assert(ka == 7 && kk == 2);
int main() { printf("%d %d | %d %d %d %d %d | %d %d %d %d\n", t.a, t.p == &g, r1, t2.a, t3.a, r2, sr(), r3, r4, t4.a, t5.a); printf("%d %d %d | %d %d %d | %d %d | %d %d %d | %d\n", t6.a, t7.a, r5, r6, t8.a, t9.a, r7, t10.a, r8, t11.a, t12.a, t13[0].a); int v = n.m; n.m = 30; printf("%d %d %d %d\n", v, n.m, rn.m, pn->m); }
