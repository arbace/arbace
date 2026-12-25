/* ci-run verdict: exit 0. The turn an argument in memory is read in (c-volatile-struct-1224's reading): a structure or a union at the call, after
   every argument's effects; a complex or a vector value, a structure's conditional and a statement expression's in their own turn, right to
   left. Each call alone and assigned to a[P(1)]. gcc 15.2's lines, -O0 and -O2 alike. */
#include <stdio.h>
#include <string.h>
typedef int v4 __attribute__((vector_size(16))); typedef int v2 __attribute__((vector_size(8))); typedef float vf __attribute__((vector_size(16)));
struct s { int a, b, c; }; struct o { int a; }; struct v { v4 x; }; union un { int i; float f; };
static _Complex double gz; static _Complex float gf; static _Complex int gi; static v4 gv; static v2 gw; static vf gg; static struct s u, w; static struct o o1; static struct v sv; static union un un; static int t, a[3]; static struct s ar[2];
static volatile v4 vv; static volatile _Complex double vz; static _Atomic int at; static long double ld; static __int128 i128; static double d; static unsigned _BitInt(100) bi;
static void set(int n) { gz = n; gf = n; gi = n; gv = (v4){n}; gw = (v2){n}; gg = (vf){n}; u = (struct s){n, n, n}; w = (struct s){n + 1, n, n}; o1.a = n; sv.x = (v4){n}; un.i = n; vv = (v4){n}; vz = n; at = n; ld = n; i128 = n; d = n; bi = n; ar[0] = ar[1] = u; }
static char tr[9];
static int P(int n) { strcat(tr, "P"); set(7); return n; }
static int f1(int r, _Complex double x) { return r * 100 + (int)__real__ x; } static int f2(int r, _Complex float x) { return r * 100 + (int)__real__ x; } static int f3(int r, _Complex int x) { return r * 100 + __real__ x; }
static int f4(int r, v4 x) { return r * 100 + x[0]; } static int f5(int r, v2 x) { return r * 100 + x[0]; } static int f6(int r, vf x) { return r * 100 + (int)x[0]; } static int f7(int r, struct s x) { return r * 100 + x.a; }
static int f8(int r, struct o x) { return r * 100 + x.a; } static int f9(int r, struct v x) { return r * 100 + x.x[0]; } static int f10(int r, union un x) { return r * 100 + x.i; }
static int f11(int r, int x) { return r * 100 + x; } static int f12(int r, long double x) { return r * 100 + (int)x; } static int f13(int r, __int128 x) { return r * 100 + (int)x; } static int f14(int r, double x) { return r * 100 + (int)x; } static int f15(int r, unsigned _BitInt(100) x) { return r * 100 + (int)x; }
#define R(e) do { set(1); t = 1; tr[0] = 0; int q = e; set(1); tr[0] = 0; a[1] = 0; a[P(1)] = e; printf("%s | %d %d\n", #e, q, a[1]); } while (0)
static void p0(void) { R(f1(P(1), gz)); R(f2(P(1), gf)); R(f3(P(1), gi)); R(f4(P(1), gv)); R(f5(P(1), gw)); R(f6(P(1), gg)); R(f7(P(1), u)); R(f8(P(1), o1)); R(f9(P(1), sv)); R(f10(P(1), un)); }
static void p1(void) { R(f11(P(1), at)); R(f12(P(1), ld)); R(f13(P(1), i128)); R(f14(P(1), d)); R(f15(P(1), bi)); R(f4(P(1), vv)); R(f1(P(1), vz)); }
static void p2(void) { R(f7(P(1), t ? u : w)); R(f7(P(1), 1 ? u : w)); R(f7(P(1), ({ u; }))); R(f7(P(1), ({ int k = 1; u; }))); R(f7(P(1), (t, u))); R(f7(P(1), (P(2), u))); R(f7(P(1), u = w)); R(f7(P(1), ar[t])); R(f4(P(1), t ? gv : gv + 1)); R(f7(P(1), (t ? u : w))); R(f7((u.a = 5, 1), u)); R(f7(({ int z = P(1); z + 1; }), u)); R(f7(P(1), (struct s){ u.a, 2, 3 })); R(f4(P(1), sv.x)); R(f1(P(1), (0, gz))); }
/* the effect is the place's alone */
static void p3(void) { R(f1(1, gz)); R(f2(1, gf)); R(f3(1, gi)); R(f4(1, gv)); R(f5(1, gw)); R(f6(1, gg)); R(f7(1, u)); R(f8(1, o1)); R(f9(1, sv)); R(f10(1, un)); R(f12(1, ld)); R(f13(1, i128)); R(f15(1, bi)); R(f4(1, vv)); R(f1(1, vz)); R(f7(1, t ? u : w)); R(f4(1, t ? gv : gv + 1)); R(f4(1, sv.x)); }
/* a call with a volatile structure right of an effect, by what it gives */
static volatile struct s vs; static int Q(int n) { P(n); vs.a = vs.b = vs.c = 7; return n; }
static long double g1(int r, struct s x) { return r * 100 + x.a; } static __int128 g2(int r, struct s x) { return r * 100 + x.a; } static _Complex double g3(int r, struct s x) { return r * 100 + x.a; }
static v4 g4(int r, struct s x) { return (v4){r * 100 + x.a}; } static _Complex float g5(int r, struct s x) { return r * 100 + x.a; } static unsigned _BitInt(100) g6(int r, struct s x) { return r * 100 + x.a; }
static struct s g7(int r, struct s x) { return x; } static _Bool g8(int r, struct s x) { return x.a == 7; } static void g9(int r, struct s x) { t = r * 100 + x.a; } static vf g10(int r, struct s x) { return (vf){r * 100 + x.a}; }
#define Z(e) R((vs.a = 1, (int)(e)))
static void p4(void) { Z(g1(Q(1), vs)); Z(g2(Q(1), vs)); Z(__real__ g3(Q(1), vs)); Z(g4(Q(1), vs)[0]); Z(__real__ g5(Q(1), vs)); Z(g6(Q(1), vs)); Z(g7(Q(1), vs).a); Z(g8(Q(1), vs)); Z((g9(Q(1), vs), t)); Z(g10(Q(1), vs)[0]); }
int main(void) { p0(); p1(); p2(); p3(); p4(); return 0; }
