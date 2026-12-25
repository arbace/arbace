/* ci-run verdict: exit 0. A volatile structure's reads (c-volatile-struct-1224), gcc 15.2's lines, -O0 and -O2 alike: one passed by value
   is read at the call, after an assignment's place (`a[P()] = by (v)`), what a comma puts before it first; one assigned as a value is
   not read again, its value what was assigned (`by (v = t)`); a part of what a comma leaves of one is an access to the part. P, in the
   place, changes every object. doc/c/SPEC.md §13.3; assign-order.c has the other objects. */
#include <stdio.h>
#include <string.h>
static char tr[64]; struct s { int x, y; }; struct cv { int k; struct s in; int v[2]; };
static volatile struct s VS, V2, VA[3]; static volatile struct cv CV; static struct s T, S[3]; static int a[3];
static volatile union { int i; float f; } VU; static struct { volatile int x; int y; } M; static volatile struct s *vp = &VS;
static volatile double _Complex VC; static double _Complex c1;
static int V(void) { strcat(tr, "V"); return 1; }
static int P(void) { strcat(tr, "P"); VS.x = 7; VS.y = 8; V2.x = 9; T.x = 6; CV.in.x = 5; CV.v[1] = 4; CV.k = 3; VU.i = 12; M.x = 13; VC = 7.0; return 1; }
static int by(struct s p) { strcat(tr, "b"); return p.x * 10 + p.y; }
static int by2(struct s p, int k, struct s q) { return p.x * 100 + k * 10 + q.x; }
static int bc(struct cv p) { return p.in.x * 100 + p.v[1] * 10 + p.k; }
static volatile struct s *f(void) { strcat(tr, "f"); return &VS; }
static struct s mk(void) { strcat(tr, "m"); return (struct s){2, 3}; }
static void z0(void) { tr[0] = 0; a[1] = 0; VS.x = VS.y = 1; V2.x = V2.y = 2; T.x = 3; T.y = 4; S[1] = T; CV.k = 1; VU.i = 2; M.x = M.y = 3; CV.in.x = CV.in.y = 1; CV.v[0] = CV.v[1] = 1; VA[1].x = 0; VC = 1.0; }
#define R(r, ...) do { z0(); __VA_ARGS__; printf("%s | %s | %d\n", #__VA_ARGS__, tr, (int)(r)); } while (0)
static int bu(typeof_unqual(VU) p) { return p.i; }
static int bm(typeof(M) p) { return p.x; }
static struct s ret(void) { return VS = T; }
static void g(void) {
  R(a[1], a[P()] = by(VS));
  R(a[1], a[P()] = by((V(), VS)));
  R(a[1], a[P()] = by((V(), V(), CV).in));
  R(a[1], a[P()] = (V(), CV).v[1]);
  R(a[1], a[P()] = (V(), CV).in.x + 1);
  R(a[1], a[P()] = by((V(), (V(), VS))));
  R(a[1], a[P()] = by(VS = T));
  R(a[1], a[P()] = (VS = T).x);
  R(a[1], a[P()] = by(*f() = T));
  R(a[1], a[P()] = by(VS = V2));
  R(a[1], a[P()] = by(VS = mk()));
  R(S[1].x, S[P()] = VS = V2 = T);
  R(VA[1].x, VA[P()] = VS = T);
  R(a[1], a[P()] = by2(VS = T, V(), V2));
  R(a[1], a[P()] = by2(VS, V(), V2));
  R(a[1], a[P()] = bc(CV));
  R(a[1], a[P()] = bc((V(), CV)));
  R(a[1], a[1] = by(ret()));
  R(a[1], a[1] = by(VS = T) + 1);
  R(VS.x, VS = T);
  R(VS.x, (void)(VS = V2));
  R(V2.y, V2 = VS = T, V());
  R(a[1], struct s q = VS = T; a[1] = q.x);
  R(a[1], a[1] = (V() ? VS = T : T).y);
  R(a[1], a[P()] = by(1 ? VS = T : T));
  R(a[1], a[1] = sizeof(VS = T) + VS.x);
  R(a[1], a[P()] = by(V() ? VS : T));
  R(a[1], a[P()] = (int)(VC = 3.0) + 1);
  R(a[1], a[P()] = (int)__real__ VC);
  R(a[1], a[1] = ({ VS = T; }).x);
  R(c1, c1 = VC = 5.0);
  R(a[1], a[P()] = by(*vp));
  R(a[1], a[P()] = by(1 ? VS : T));
  R(a[1], a[P()] = by(CV.in));
  R(a[1], a[P()] = by(VA[2]));
  R(a[1], a[P()] = bu(VU));
  R(a[1], a[P()] = bm(M));
  R(a[1], a[P()] = vp->x);
  R(S[1].x, S[P()] = (V(), CV).in);
  for (z0(); (VS = T).x < 5; T.x++) V(); printf("for | %s | %d\n", tr, VS.x);
}
/* a volatile structure no address of which is taken, an element of an array in it (found by cgo's Go variable) */
static volatile struct gv { int k; int v[2]; struct s q[2]; } F, F2;
static int PF(void) { strcat(tr, "P"); F.v[1] = 3; F.q[1].x = 2; F.k = 4; F2.v[1] = 5; return 1; }
static void f0(void) { F.k = F.v[1] = F.q[1].x = F2.v[1] = 1; }
static void held(void) {
  R(a[1], f0(), a[PF()] = (V(), F).v[1]);
  R(a[1], f0(), a[PF()] = (V(), F).q[1].x);
  R(a[1], f0(), a[PF()] = (V(), F).k);
  R(a[1], f0(), a[PF()] = (V(), F).v[1] + 1);
  R(a[1], f0(), a[PF()] = (F2 = F).v[1]);
}
/* a volatile structure to the right of an argument with an effect: read at the call, after it (c-volatile-struct-1224's reading) */
static int W(void) { strcat(tr, "W"); VS.x += 1; T.x += 1; return VS.x; }
static int r2(int i, struct s p) { strcat(tr, "r"); return i * 100 + p.x; }
static int r3(struct s p, int i, struct s q) { return p.x * 100 + q.x + i; }
static int r4(int i, struct s p, struct s q) { return p.x * 100 + q.x + i; }
static struct s rs(int i, struct s p) { p.y = i; return p; }
static int (*fr)(int, struct s) = r2;
/* what a call gives is of every kind (c-window-1224's reading: a void one stopped ci) */
static void rv(int i, struct s p) { a[0] = i * 100 + p.x; }
static double rd(int i, struct s p) { return i * 100 + p.x; }
static float rf(int i, struct s p) { return i * 100 + p.x; }
static int *rp(int i, struct s p) { return a + (p.x & 1); }
static void turn(void) {
  VS.x = T.x = 1; V2.x = 5;
  R(a[1], a[1] = r2(W(), VS));
  R(a[1], a[1] = r2(W(), T));
  R(a[1], a[1] = r2(W(), *vp));
  R(a[1], a[1] = r2(VS.x++, VS));
  R(a[1], a[1] = r3(VS, W(), VS));
  R(a[1], a[1] = r4(W(), VS, VS));
  R(a[1], a[1] = r4(W(), T, VS));
  R(a[1], a[1] = r2(W(), (V(), VS)));
  R(a[1], a[1] = r2(W(), 1 ? VS : T));
  R(a[1], a[1] = fr(W(), VS));
  R(a[1], a[1] = rs(W(), VS).x);
  R(a[1], a[1] = r2(W(), V2) + r2(W(), VS));
  R(a[1], a[1] = r2(W(), VS = T));
  R(a[1], a[W() & 1] = r2(W(), VS); a[1] += a[0]);
  R(a[0], rv(W(), VS));
  R(a[0], (rv(W(), VS), V()));
  R(a[0], W() ? rv(W(), VS) : (void)0);
  R(a[1], a[1] = rd(W(), VS));
  R(a[1], a[1] = rf(W(), VS) + 1);
  R(a[0], *rp(W(), VS) = 9);
  R(a[1], rd(W(), VS); a[1] = VS.x);
}
int main(void) { g(); held(); turn(); return 0; }
