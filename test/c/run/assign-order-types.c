/* ci-run verdict: exit 0. assign-order.c's forms where a conversion or a type decides: a value converted to the place's type is
   evaluated before the place, one whose conversion changes nothing (gcc's useless_type_conversion_p: `l[P()] = Vll()`, an enum's,
   a pointer's, a bit-field of its type's whole width) as if it had none. gcc 15.2's lines, -O0 and -O2 alike. */
#include <stdio.h>
#include <string.h>
static char tr[64];
static int a[3], b[3], bb[3], g, h, *gp, *ip[3], (*fnp)(void);
static long l[3], gl;
static volatile int vg;
struct s { int x, y; };
static struct s S[3], T0, T1, *gs, *ps[3];
static struct nest { struct s s; int k[2]; } N[3];
static int arr2[2][2];
#include <stdlib.h>
static char c[3]; static signed char sc[3]; static unsigned char uc[3]; static unsigned u[3], gu; static long long ll[3];
static float f[3]; static double d[3]; static long double ld[3]; static _Float64 f64[3]; static _Float64x f64x[3];
static _Complex double z[3], gz; static _Bool bo[3]; static __int128 w[3]; static unsigned _BitInt(40) bi[3];
static void *vp[3]; static int (*fp[3])(void); static _Atomic int A[3], ag;
enum en { N1 = -1, N5 = 5 }; static enum en nen[3]; enum eu8 : unsigned char { X5 = 5 }; static enum eu8 e8[3];
static struct bf { int a : 5; int b : 32; long c : 32; int d : 8; int f : 5; } B[3];
typedef int v4 __attribute__((vector_size(16))); static v4 vv[3], gv; static union un { int i; float f; } U[3], GU;
struct big { int a[3]; struct s t; }; static struct big bg;
static int two(void) { strcat(tr, "2"); return 2; }
static int thr(void) { strcat(tr, "3"); return 3; }
static int V(void) { strcat(tr, "V"); return 5; }
static int V2(void) { strcat(tr, "W"); return 6; }
static long Vl(void) { V(); return 5; }
static struct s Vs(void) { V(); return T0; }
static int *Vip(void) { V(); return b; }
static struct s *Vsp(void) { V(); return &T0; }
static struct s *Vps(void) { V(); return &T0; }
static int (*Vf(void))(void) { V(); return two; }
static int id(int x) { strcat(tr, "i"); return x; }
static int rd(void) { strcat(tr, "r"); return g; }
static int rda(int x) { strcat(tr, "r"); return g * 10 + x; }
static int ab(int x, int y) { strcat(tr, "f"); return x * 10 + y; }
static int (*Vi(void))(int) { V(); return id; }
static struct s mk(int x) { strcat(tr, "m"); return (struct s){x, g}; }
static struct s mm(struct s p, struct s q) { return (struct s){p.x * 10 + q.x, 0}; }
static int by(struct s x) { return x.x; }
static long long Vll(void) { V(); return 5; } static char Vc(void) { V(); return 5; } static signed char Vsc(void) { V(); return 5; }
static unsigned char Vuc(void) { V(); return 5; } static unsigned Vu(void) { V(); return 5; } static double Vd(void) { V(); return 5; }
static long double Vld(void) { V(); return 5; } static _Float64 Vf64(void) { V(); return 5; } static __int128 Vw(void) { V(); return 5; }
static enum en Vn(void) { V(); return N5; } static enum eu8 Vx(void) { V(); return X5; } static _Complex double Vz3(void) { V(); return 1; }
static unsigned _BitInt(40) Vbi(void) { V(); return 5; } static v4 Vvec(void) { V(); return (v4){5}; } static void *Vv(void) { V(); return (void *)two; }
static struct big mb(void) { V(); return bg; } static _Complex double cx(_Complex double x) { return x; }
static struct s Sr(int x, struct s y, double e, __int128 i) { strcat(tr, "m"); return (struct s){x + y.x + (int)e + (int)i, g}; }
static double fd(double x, long double y, float q) { strcat(tr, "f"); return x * 100 + (double)y * 10 + q; }
/* every object as before the assignment, 1; what P leaves in it, 7 (T1's 8), the pointers and fnp elsewhere */
static void z0(void) {
  tr[0] = 0; g = h = 1; gl = 1; vg = 1; b[0] = b[1] = b[2] = 1; bb[0] = bb[1] = bb[2] = 9; gp = b;
  T0 = (struct s){1, 1}; T1 = (struct s){2, 2}; gs = &T0; fnp = two; ag = 1; gz = 1; gu = 1; gv = (v4){1}; GU.i = 1;
  B[2].a = B[2].b = 2; bg.t = (struct s){1, 1};
}
static int P(void) {
  strcat(tr, "P"); g = h = 7; gl = 7; vg = 7; b[0] = b[1] = b[2] = 7; gp = bb;
  T0 = (struct s){7, 7}; T1 = (struct s){8, 8}; gs = &T1; fnp = thr; ag = 7; gz = 7; gu = 7; gv = (v4){7}; GU.i = 7;
  B[2].a = B[2].b = 7; bg.t = (struct s){7, 7}; return 1;
}
#define R(r, ...) do { z0(); __VA_ARGS__; printf("%s | %s | %d\n", #__VA_ARGS__, tr, (int)(r)); } while (0)
static void t0(void) {
  R(d[1], d[P()] = Vd() * 1.0);
  R(d[1], d[P()] = Vd() - 0.0);
  R(d[1], d[P()] = Vd() + 0.0);
  R(d[1], d[P()] = Vd() / 1.0);
  R(d[1], d[P()] = +Vd());
  R(c[1], c[P()] = +Vc());
  R(c[1], c[P()] = Vc() + 0);
  R(ll[1], ll[P()] = Vl());
  R(l[1], l[P()] = Vll());
  R(sc[1], sc[P()] = Vc());
  R(c[1], c[P()] = Vsc());
  R(uc[1], uc[P()] = Vc());
}
static void t1(void) {
  R(nen[1], nen[P()] = V());
  R(a[1], a[P()] = Vn());
  R(u[1], u[P()] = V());
  R(e8[1], e8[P()] = Vuc());
  R(e8[1], e8[P()] = Vx());
  R(uc[1], uc[P()] = Vx());
  R(f64[1], f64[P()] = Vd());
  R(d[1], d[P()] = Vf64());
  R(f64x[1], f64x[P()] = Vld());
  R(ld[1], ld[P()] = Vld());
  R(w[1], w[P()] = Vw());
  R(a[1], a[P()] = (long)Vu());
}
static void t2(void) {
  R(u[1], u[P()] = (int)Vu());
  R(bo[1], bo[P()] = (_Bool)V());
  R(d[1], d[P()] += g);
  R(d[1], d[P()] += gl);
  R(B[1].a, B[P()].a += g);
  R(z[1], z[P()] += g);
  R(z[1], z[P()] += gz);
  R(uc[1], uc[P()] |= g);
  R(a[1], a[P()] = B[2].a = 4);
  R(a[1], a[P()] = B[2].b = 4);
  R(a[1], a[P()] = ag = 4);
  R(a[1], a[P()] = ag);
}
static void t3(void) {
  R(z[1], z[P()] = gz);
  R(d[1], d[P()] = __real__ gz);
  R(z[1], z[P()] = 1.0);
  R(z[1], __real__ z[P()] = Vd());
  R(z[1], __real__ z[P()] = gl);
  R(z[1], __real__ z[P()] = __real__ gz);
  R(B[1].a, B[P()].a = V());
  R(B[1].b, B[P()].b = V());
  R(B[1].c, B[P()].c = V());
  R(B[1].c, B[P()].c = Vl());
  R(B[1].d, B[P()].d = Vsc());
  R(B[1].d, B[P()].d = V());
}
static void t4(void) {
  R(B[1].a, B[P()].a = g);
  R(B[1].b, B[P()].b = g);
  R(a[1], a[P()] = (int)strlen((V(), "abc")));
  R(l[1], l[P()] = (long)strlen((V(), "abc")));
  R(a[1], a[P()] = memcmp(b, bb, 4) < 0);
  R(vp[1] == b, vp[P()] = gp);
  R(l[1], l[P()] = __builtin_expect(gl, 1));
  R(l[1], l[P()] = __builtin_expect(Vl(), 1));
  R(a[1], a[P()] = __builtin_popcount(g));
  R(c[1], c[P()] = (char)g);
  R(l[1], ll[P()] = gl);
  R(ll[1], ll[P()] = gl);
}
static void t5(void) {
  R(A[1], A[P()] = V());
  R(A[1], A[P()] = g);
  R(A[1], A[P()] = V() + 1);
  R(A[1], A[1] = 0, A[P()] += V());
  R(A[1], A[1] = 0, A[P()] += g);
  R(A[1], A[P()] = id(g));
  R(A[1], A[P()] = Vl());
  R(S[1].x, S[P()] = mb().t);
  R(fp[1] == two, fp[P()] = Vf());
  R(fp[1] == two, fp[P()] = Vv());
  R(fp[1] == two, fp[P()] = fnp);
  R(fp[1] == two, fp[P()] = two);
}
static void t6(void) {
  R(vp[1] == two, vp[P()] = Vf());
  R(vp[1] == two, vp[P()] = (void *)fnp);
  R(vv[1][0], vv[P()] = Vvec());
  R(vv[1][0], vv[P()] = gv);
  R(vv[1][0], vv[P()] = Vvec() + 1);
  R(vv[1][0], vv[P()][0] = V());
  R(bi[1], bi[P()] = Vbi());
  R(bi[1], bi[P()] = Vbi() + 0);
  R(U[1].i, U[P()].i = V());
  R(U[1].i, U[P()] = GU);
  R(c[1], c[P()] = c[2] = 5);
  R(a[1], a[P()] = c[2] = 5);
}
static void t7(void) {
  R(a[1], a[P()] = (_Bool)g);
  R(S[1].x * 10 + S[1].y, S[P()] = Sr(g, T0, gl, h));
  R(S[1].x * 10 + S[1].y, S[P()] = Sr(g, *Vps(), Vd(), Vw()));
  R(d[1], d[P()] = fd(g, h, gl));
  R(d[1], d[P()] = fd(Vd(), Vld(), 1));
  R(a[1], a[P()] = fd(g, h, gl));
  R(f64[1], f64[P()] = fd(g, h, gl));
  R(z[1], z[P()] = gz + 1);
  R(z[1], z[P()] = Vz3());
  R(z[1], z[P()] = V() + gz);
  R(__imag__ z[1], __imag__ z[P()] = V());
  R(z[1], z[P()] = g);
}
static void t8(void) {
  R(w[1], w[P()] = g);
  R(w[1], w[P()] = Vw() + g);
  R(w[1], w[P()] = (__int128)g);
  R(ld[1], ld[P()] = gl);
  R(ld[1], ld[P()] = Vld() + gl);
  R(bo[1], bo[P()] = g > 3);
  R(d[1], d[P()] = (g, gl));
  R(a[1], a[P()] = __builtin_expect(g, 1));
  R(c[1], c[P()] = (char)Vc());
  R(uc[1], uc[P()] = (unsigned char)Vuc());
  R(d[1], d[P()] = d[2] = 3);
  R(a[1], a[P()] = __sync_fetch_and_add(&g, 1));
}
static void t9(void) {
  R(a[1], a[P()] = __atomic_load_n(&g, 5));
  R(u[1], u[P()] = (unsigned)g);
  R(u[1], gu = 1, u[(P(), gu = 7, 1)] = __atomic_fetch_add(&gu, 1, 5));
  R(u[1], gu = 1, u[(P(), gu = 7, 1)] = __sync_lock_test_and_set(&gu, 3));
  R(a[1], gu = 1, a[(P(), gu = 7, 1)] = __atomic_load_n(&gu, 5));
  R(bo[1], g = 7, bo[(P(), g = 1, 1)] = __sync_bool_compare_and_swap(&g, 7, 3));
  R(a[1], a[P()] = __atomic_exchange_n(&g, 3, 5));
  R(z[1], z[P()] = cx(gz));
  R(ip[1] == b, ip[P()] = __builtin_memcpy(a + 2, &g, 4) ? gp : 0);
  R(a[2], ip[P()] = __builtin_memcpy(a + 2, &g, 4));
  R(a[2], ip[P()] = memcpy(a + 2, &g, 4));
  R(a[1], a[P()] = __builtin_memcmp(&g, &a[2], 4));
}
static void t10(void) {
  R(a[1], a[P()] = abs(g));
  R(d[1], d[P()] = __builtin_fabs(gl));
  R(d[1], d[P()] = __builtin_sqrt(gl));
  R(d[1], d[P()] = ({ V(); __real__ gz; }));
  R(z[1], z[P()] = ({ V(); gz; }));
  R(w[1], w[P()] = ({ V(); (__int128)g; }));
  R(a[1], a[P()] = b[0] = c[1] = V());
  R(c[2], a[P()] = b[0] = c[2] = V());
}
/* a local a nested function changes: in a register to gcc where nothing takes its address, read when it is needed */
static void nested(void) {
  int x = 1, y = 1, *py = &y;
  int nx(void) { strcat(tr, "n"); x = 2; return 1; }
  int ny(void) { strcat(tr, "n"); *py = 2; return 1; }
  R(a[1], x = 1, a[nx()] = x);
  R(a[1], x = 1, a[nx()] = x + 1);
  R(a[1], y = 1, a[ny()] = y);
  R(a[1], y = 1, a[ny()] = y + 1);
  R(a[2], y = 1, a[2] = 0, a[y] = ny() + 1);
  R(a[1], y = 1, a[2] = 0, a[y] = ny());
}
int main(void) {
  t0(); t1(); t2(); t3(); t4(); t5(); t6(); t7(); t8(); t9(); t10(); nested();
  return 0;
}
