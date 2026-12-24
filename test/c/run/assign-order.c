/* ci-run verdict: exit 0. An assignment's place and its value (c-assign-order-1224; the user's ruling: C's order follows gcc
   where the standard leaves it open), gcc 15.2's lines, -O0 and -O2 alike. P, in the place, changes every object the values
   read; V and W, in a value, write their letter: each line has the assignment, the letters in the order they ran and what was
   stored. gcc evaluates the value first and then the place, but a call's own turn is after the place, its arguments' before
   (`a[P()] = id(V())` V P i), and so is a read's (`a[P()] = g` stores P's 7, `= g + 1` the 2), an assignment's object is
   read again, and a compound assignment of a value without an effect reads it after the place (doc/c/SPEC.md §13.3).
   assign-order-types.c has the conversions, place-order.c the place without a call. */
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
/* objects no address of which is taken, and one with a structure and an array in it */
static int n; static struct s W; static struct { struct s in; int z[2]; } U, U2;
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
/* every object as before the assignment, 1; what P leaves in it, 7 (T1's 8), the pointers and fnp elsewhere */
static void z0(void) {
  tr[0] = 0; g = h = 1; gl = 1; vg = 1; b[0] = b[1] = b[2] = 1; bb[0] = bb[1] = bb[2] = 9; gp = b;
  T0 = (struct s){1, 1}; T1 = (struct s){2, 2}; gs = &T0; fnp = two;
  n = 1; W = T0; U.in = T0; U.z[0] = U.z[1] = 1;
}
static int P(void) {
  strcat(tr, "P"); g = h = 7; gl = 7; vg = 7; b[0] = b[1] = b[2] = 7; gp = bb;
  T0 = (struct s){7, 7}; T1 = (struct s){8, 8}; gs = &T1; fnp = thr;
  n = 7; W = T0; U.in = T0; U.z[0] = U.z[1] = 7; return 1;
}
#define R(r, ...) do { z0(); __VA_ARGS__; printf("%s | %s | %d\n", #__VA_ARGS__, tr, (int)(r)); } while (0)
static void t0(void) {
  R(a[1], a[P()] = b[V() - 5]);
  R(a[1], a[P()] = b[0]);
  R(a[1], a[P()] = *gp);
  R(a[1], a[P()] = gp[1]);
  R(a[1], a[P()] = gs->x);
  R(S[1].x, S[P()] = *gs);
  R(S[1].x, S[P()] = T0);
  R(a[1], a[P()] = b[h - 1]);
  R(a[1], a[P()] = T0.x);
  R(l[1], l[P()] = b[0]);
  R(a[1], a[P()] = id(V()));
  R(a[1], a[P()] = id(g));
}
static void t1(void) {
  R(a[1], a[P()] = rd());
  R(a[1], a[P()] = rda(g));
  R(a[1], a[P()] = rda(V()));
  R(l[1], l[P()] = rda(g));
  R(a[1], a[P()] = fnp());
  R(S[1].x * 10 + S[1].y, S[P()] = mk(g));
  R(S[1].x * 10 + S[1].y, S[P()] = mk(V()));
  R(a[1], a[P()] = 0 + V());
  R(a[1], a[P()] = V() - 0);
  R(a[1], a[P()] = 1 * V());
  R(a[1], a[P()] = V() / 1);
  R(a[1], a[P()] = V() | 0);
}
static void t2(void) {
  R(a[1], a[P()] = V() ^ 0);
  R(a[1], a[P()] = V() << 0);
  R(a[1], a[P()] = V() >> 0);
  R(a[1], a[P()] = V() & -1);
  R(a[1], a[P()] = - -V());
  R(a[1], a[P()] = ~~V());
  R(a[1], a[P()] = 1 ? V() : 2);
  R(a[1], a[P()] = 0 ?: V());
  R(a[1], a[P()] = V() * 1 + 0);
  R(a[1], a[P()] = (int)(long)V());
  R(a[1], a[P()] = (int)(double)V());
  R(a[1], a[P()] = (int)(char)V());
}
static void t3(void) {
  R(a[1], a[P()] = (int)(unsigned long)V());
  R(a[1], a[P()] = (int)(float)V());
  R(a[1], a[P()] = (V(), V2()));
  R(a[1], a[P()] = (V(), g));
  R(a[1], a[P()] = (V(), g + 1));
  R(a[1], a[P()] = ({ V(); V2(); }));
  R(a[1], a[P()] = ({ V(); g; }));
  R(a[1], a[P()] = ({ int t = g; t; }));
  R(a[1], a[P()] = ({ g; }));
  R(a[1], a[P()] = ({ g + 1; }));
  R(l[1], l[P()] = (V(), g));
  R(l[1], l[P()] = ({ V(); g; }));
}
static void t4(void) {
  R(a[1], a[P()] = ({ V(); (V2(), g); }));
  R(S[1].x, S[P()] = (V(), T0));
  R(S[1].x, S[P()] = ({ V(); T0; }));
  R(S[1].x, S[P()] = ({ V(); mk(g); }));
  R(a[1], a[P()] += g);
  R(a[1], a[P()] += g + 1);
  R(a[1], a[P()] += b[0]);
  R(a[1], a[P()] += id(g));
  R(a[1], a[P()] += *gp);
  R(a[1], a[P()] -= g);
  R(a[1], a[P()] *= g);
  R(a[1], a[P()] <<= g);
}
static void t5(void) {
  R(l[1], l[P()] += g);
  R(a[1], a[P()] += (V(), g));
  R(a[1], a[P()] += g ? h : 3);
  R(a[1], a[P()] += vg);
  R(ip[1] - a, ip[1] = a, ip[P()] += g);
  R(ip[1] - a, ip[1] = a, ip[P()] -= g);
  R(a[1], a[P()] /= g);
  R(a[1], a[P()] = h ? g : 2);
  R(S[1].x, S[P()] = h - 1 ? T1 : T0);
  R(S[1].x, S[P()] = h - 1 ? Vs() : T0);
  R(S[1].x, S[P()] = (struct s){g, h});
  R(S[1].x, S[P()] = (struct s){V(), h});
}
static void t6(void) {
  R(S[1].x, S[P()] = (struct s){id(g)});
  R(a[1], a[P()] = g = 5);
  R(a[1], a[P()] = ++g);
  R(a[1], a[P()] = g++);
  R(a[1], a[P()] = g += 3);
  R(a[1], a[P()] = b[0] = 5);
  R(a[1], a[P()] = gl = 5);
  R(l[1], l[P()] = g = 5);
  R(a[1], a[P()] = b[V() - 5] = V2());
  R(a[1], a[P()] = b[id(0)] = V());
  R(S[1].x, S[P()] = T0 = T1);
  R(a[1], a[P()] = (g = 5) + 1);
}
static void t7(void) {
  R(a[1], a[P()] = (g = V()));
  R(a[1], a[P()] = T0.x = 5);
  R(a[1], a[P()] = --g);
  R(a[1], a[P()] = b[0]++);
  R(a[1], a[P()] = gp[0] = 4);
  R(a[1], a[P()] = vg = 4);
  R(a[1], a[P()] = vg);
  R(l[1], l[P()] = vg);
  R(ip[1] == b, ip[P()] = b);
  R(ip[1] == b, ip[P()] = gp);
  R(ip[1] == &b[1], ip[P()] = gp + 1);
  R(ip[1] == b, ip[P()] = gp + 0);
}
static void t8(void) {
  R(ip[1] == &b[0], ip[P()] = &gp[0]);
  R(ip[1] == &b[1], ip[P()] = &gp[1]);
  R(ip[1] == &b[1], ip[P()] = &b[h]);
  R(ip[1] == &T0.x, ip[P()] = &gs->x);
  R(a[1], a[P()] = !g);
  R(a[1], a[P()] = g == 1);
  R(a[1], a[P()] = g && h);
  R(a[1], a[P()] = g * 1);
  R(a[1], a[P()] = 0 + g);
  R(a[1], a[P()] = (int)(long)g);
  R(a[1], a[P()] = _Generic(1, int: g));
  R(a[1], a[P()] = __extension__ g);
}
static void t9(void) {
  R(a[1], a[P()] = 1 ? g : h);
  R(a[1], a[P()] = (int){V()});
  R(a[1], a[P()] = (int){g});
  R(a[1], a[P()] = (struct s){g, 2}.x);
  R(a[1], a[P()] = Vs().x);
  R(a[1], a[P()] = Vsp()->x);
  R(a[1], a[P()] = *Vip());
  R(a[1], a[P()] = (*Vip())++);
  R(a[1], a[P()] = ++*Vip());
  R(a[1], a[P()] = *Vip() = 3);
  R(a[1], a[P()] = *Vip() + 1);
  R(S[1].x, S[P()] = *Vsp());
}
static void t10(void) {
  R(a[1], a[P()] = ab(V(), g));
  R(a[1], a[P()] = ab(V(), V2()));
  R(a[1], a[P()] = ab(g, V()));
  R(a[1], a[P()] = ab(g, h));
  R(a[1], a[P()] = id(id(g)));
  R(a[1], a[P()] = (V(), id(g)));
  R(a[1], a[P()] = (V(), id(V2())));
  R(a[1], a[P()] = (V(), b[V2() - 6]));
  R(a[1], a[P()] = 1 ? id(g) : 0);
  R(a[1], a[P()] = (id(g)));
  R(a[1], a[P()] = Vf()());
  R(a[1], a[P()] = (*fnp)());
}
static void t11(void) {
  R(a[1], a[P()] = (g ? two : thr)());
  R(a[1], *(P(), &a[1]) = V());
  R(a[1], *(P(), &a[1]) = V() + 1);
  R(a[1], a[gp == bb] = 0, *gp = V());
  R(b[0], *gp = (P(), 3));
  R(bb[0], *gp = (P(), 3));
  R(bb[0], *gp = P());
  R(bb[0], *gp = P() + 1);
  R(bb[1], gp[1] = P() * 3);
  R(T1.x, gs->x = P() + 4);
  R(T0.x, gs->x = P());
  R(T1.x, gs->x += P());
}
static void t12(void) {
  R(bb[1], gp[1] += P());
  R(T0.x, *gs = Vs());
  R(bb[0], *gp++ = P() + 1);
  R(b[1], *++gp = P() + 1);
  R(a[1], a[P()] = b[0] = g = 5);
  R(a[1], a[P()] = b[V() - 5] = b[V2() - 6] = 5);
  R(a[1], a[P()] = b[0] = V() + 1);
  R(a[1], a[P()] = (V(), g = 5));
  R(a[1], (a[P()] = V()) + 1);
  R(a[2], a[2] = (a[P()] = V2()));
  R(a[2], a[2] = a[P()] = V2() + 1);
  R(a[1], a[P()] = b[0] += 2);
}
static void t13(void) {
  R(a[1], a[P()] = b[0] -= V());
  R(a[1], a[P()] = (g));
  R(a[1], a[P()] = *&g);
  R(a[1], a[P()] = b[0] ? g : 0);
  R(a[1], a[P()] = (g, h));
  R(N[1].s.x, N[P()].s = T0);
  R(N[1].s.x, N[P()].s.x = T0.y);
  R(N[1].k[1], N[P()].k[1] = V() + g);
  R(N[1].k[1], N[P()].k[g - 6] = V());
  R(arr2[1][1], arr2[P()][g - 6] = V());
  R(N[1].s.x, (&N[P()])->s.x = *&T0.x);
  R(ps[1] == &T1, ps[P()] = gs);
}
static void t14(void) {
  R(ps[1] == &T1, ps[P()] = gs + 0);
  R(l[1], l[P()] = gs - &T0);
  R(1[a], 1[a] = 0, P()[a] = V() + 1);
  R(a[1], a[P()] = 0[b]);
  R(a[1], a[P()] = 0[gp]);
  R(a[1], a[P()] = b[0] = b[1] = b[2] = V() + 1);
  R(a[1], (a[P()] = g = 5, 0));
  R(g, g = a[P()] = V());
  R(g, g = a[P()] = V() + 2);
  R(T0.x, gs->x = a[P()] = V());
  R(T1.x, gs->x = a[P()] = V());
  R(gl, gl = a[P()] = V() + 2);
}
static void t15(void) {
  R(b[1], b[g - 6] = a[P()] = V());
  R(a[1], g = 1, (a[P()] = g) + (a[P()] = V()));
  R(a[1], a[P()] = ((void)V(), g));
  R(a[1], a[P()] = *(V(), &g));
  R(a[1], a[P()] = (V(), T0).x);
  R(a[1], a[P()] = (V(), gs)->x);
  R(a[1], a[P()] = (V() ? g : h));
  R(a[1], a[P()] = -g);
  R(a[1], a[P()] = - -g);
  R(a[1], a[P()] = (int)-1 & g);
  R(a[1], a[P()] = g & -1);
  R(a[1], a[P()] = g | 0);
}
static void t16(void) {
  R(a[1], a[P()] = g - 0);
  R(S[1].x, S[P()] = mm(T0, T1));
  R(a[1], a[P()] = mm(T0, T1).x);
  R(a[1], a[P()] = by(T0));
  R(a[1], a[P()] = by(gs[0]));
  R(a[1], a[P()] = by((struct s){g}));
  R(a[1], a[P()] = ({ int k = V(); k + g; }));
  R(a[1], a[P()] = ({ for (int k = 0; k < 2; k++) V(); g; }));
  R(S[1].x, S[P()] = ({ struct s q = T0; q; }));
  R(a[1], a[P()] = ({ g = 5; }));
  R(a[1], a[P()] = (g = 5, h));
  R(a[1], a[P()] = *&*gp);
}
static void t17(void) {
  R(a[1], a[P()] = *(gp + 0));
  R(a[1], a[P()] = (&T0)->x);
  R(a[1], a[P()] = (*gs).x);
  R(S[1].x, S[P()] = (*gs));
  R(S[1].x, S[2] = S[P()] = T0);
  R(S[2].x, S[2] = S[P()] = T0);
  R(S[1].x, S[P()] = S[2] = T0);
  R(a[1], a[P()] = Vi()(V2()));
  R(a[1], a[P()] = Vi()(V2()) + 1);
  R(a[1], a[P()] = Vi()(g));
}
/* a member of an aggregate gcc copies before the place, a conditional's or a statement expression's; a constant condition is its arm */
static void t18(void) {
  R(a[1], a[P()] = (h - 1 ? T1 : T0).x);
  R(a[1], a[P()] = (V() ? *Vsp() : Vs()).x);
  R(a[1], a[P()] = (V() ? *gs : T1).y);
  R(a[1], a[P()] = ({ V(); T0; }).x);
  R(a[1], a[P()] = ({ T0; }).x);
  R(a[1], a[P()] = (V(), h ? T0 : T1).x);
  R(a[1], a[P()] = (h ? (V(), T0) : T1).x);
  R(a[1], a[P()] = (h ? N[0] : N[1]).s.x);
  R(a[1], a[P()] = (h ? gp : a)[1]);
  R(a[1], a[P()] = (*(h ? gs : &T1)).x);
  R(a[1], a[P()] = (T1 = T0).x);
}
static void t19(void) {
  R(S[1].x, S[P()] = 1 ? T0 : T1);
  R(T1.x * 100 + T0.x, *gs = 9 ? S[P()] : T0);
  R(T1.x * 100 + T0.x, *gs = 1 ? mk(P()) : T0);
  R(T1.x * 100 + T0.x, *gs = 0 ? T0 : mk(P()));
  R(S[1].x, S[P()] = 1 ? (V(), T0) : T1);
  R(a[1], a[P()] = (1 ? T0 : T1).x);
  R(a[1], a[P()] = (0 ? T0 : T1).x);
  R(a[1], a[P()] = (1 ? *gs : T1).x);
}
/* the value of an assignment to a static is the one assigned, whatever a call after it changes */
static void t20(void) {
  R(a[0], a[0] = --n + P());
  R(a[0], a[0] = (n += 2) + P());
  R(a[0], a[0] = (n = 3) + P());
  R(a[0], a[0] = n++ + P());
  R(a[1], a[P()] = (h = 4) - id(P()));
  R(S[1].x, S[P()] = (V(), h ? mk(g) : T1));
  R(S[1].x, S[P()] = (V(), h ? T0 : T1));
  R(S[1].x, S[P()] = (V(), V2(), h - 1 ? Vs() : T0));
  R(S[1].x, S[P()] = (V(), (struct s){h ? V2() : 1, g}));
}
/* a structure argument is read at the call, after the place: what stands before it runs first; one copied (?:, a statement expression) is not */
static void t21(void) {
  R(a[1], a[P()] = by((V(), T0)));
  R(a[1], a[P()] = by((V(), *gs)));
  R(a[1], a[P()] = by((V(), (V2(), *gs))));
  R(a[1], a[P()] = by((V(), T1 = T0)));
  R(a[1], a[P()] = by(T1 = T0));
  R(a[1], a[P()] = by((V(), h ? T1 : T0)));
  R(a[1], a[P()] = by((V(), 1 ? T1 : T0)));
  R(a[1], a[P()] = by(({ V(); T0; })));
  R(a[1], a[P()] = by((V(), mk(g))));
  R(a[1], a[P()] = by((V(), Vs())));
  R(a[1], a[P()] = by((V(), *Vsp())));
}
static void t22(void) {
  R(a[1], a[P()] = (h ? by : 0)((V(), *gs)));
  R(a[1], a[P()] = (V(), by)((V2(), T0)));
  R(a[1], a[P()] = id(by((V(), *gs))));
  R(a[1], a[P()] = ab(by((V(), T0)), by((V2(), *gs))));
  R(S[1].x, S[P()] = mk(by((V(), T0))));
  R(S[1].x, S[P()] = mm((V(), T0), (V2(), *gs)));
  R(a[1], a[P()] = (V(), T1 = T0).y);
  R(a[1], a[P()] = (T1 = T0).x + 1);
}
static void t23(void) {
  R(a[1], a[P()] = by(S[V() - 5] = T0));
  R(a[1], a[P()] = by(Vs()));
  R(a[1], a[P()] = by(mk(V())));
  R(a[1], a[h] = by(h ? Vs() : T0));
}
/* a bit-field assigned as a value: what the field holds */
static struct { unsigned u : 3; signed int n : 3; } bf;
static void t24(void) {
  R(a[1], a[1] = (bf.u = 13));
  R(a[1], a[P()] = (bf.u = V() + 8));
  R(a[1], a[1] = (bf.n = 7) * 10 + V());
  R(a[1], a[1] = (bf.u = V() + 8) + id(2));
  R(a[1], a[1] = bf.n = bf.u = 15);
}
static void t25(void) {
  R(a[1], a[P()] = by(W));
  R(a[1], a[P()] = by((V(), W)));
  R(S[1].x, S[P()] = mm(W, T1));
  R(a[1], a[P()] = by((V(), U).in));
  R(a[1], a[P()] = by((U2 = U).in));
  R(a[1], a[P()] = (V(), U).z[V2() - 5]);
  R(a[1], a[P()] = (V(), U2 = U).z[1]);
  R(S[1].x, S[P()] = (V(), U).in);
}
/* an element of an array in what a comma leaves, and the arm a constant condition or _Generic chooses (the review of c2r-order-random-1224) */
static struct { struct { int v[2]; struct s q[2]; } in; int w[2][2]; struct { int m; struct s p[2]; } an; } D, D2;
static void d0(void) { memset(&D, 0, sizeof D); D2 = D; }
static int PD(void) { P(); D.in.q[1].y = 21; D.w[1][0] = 22; D.an.p[1].x = 23; D.in.v[1] = 24; return 1; }
static int byy(struct s x) { return x.x * 10 + x.y; }
static void t26(void) {
  R(a[1], d0(), a[PD()] = (V(), D).in.q[1].y);
  R(a[1], d0(), a[PD()] = (V(), D).w[1][0]);
  R(a[1], d0(), a[PD()] = (V(), D).w[V2() - 5][0]);
  R(a[1], d0(), a[PD()] = (V(), D2 = D).an.p[1].x);
  R(a[1], d0(), D2.an.p[1].x = 3, a[PD()] = (V(), D = D2).an.p[1].x);
  R(a[1], d0(), a[PD()] = byy((V(), D).in.q[1]));
  R(a[1], d0(), a[PD()] = byy((V(), D).an.p[V2() - 5]));
  R(a[1], d0(), a[PD()] = byy((V(), D = D2).an.p[1]));
  R(a[1], d0(), a[PD()] = byy((V(), (V2(), D).in).q[1]));
  R(S[1].y, d0(), S[PD()] = (V(), D).in.q[1]);
}
static void t27(void) {
  R(a[1], a[P()] = (1 ? (V(), T0) : T1).x);
  R(a[1], a[P()] = (0 ? (V(), T0) : (V2(), T1)).x);
  R(a[1], d0(), a[PD()] = (1 ? (V(), D) : D2).in.q[1].y);
  R(a[1], a[P()] = _Generic(1, int: (V(), T0), long: T1).x);
  R(a[1], a[P()] = by(0 ? (V(), T0) : (V2(), T1)));
  R(a[1], a[P()] = 1 ? (V(), g) : (V2(), g));
  R(a[1], a[P()] = 0 ? (V(), g) : (V2(), ({ int k = g; k + 1; })));
  R(a[1], a[P()] = ({ (V(), T0); }).x);
}
/* the arm of a condition whose text does not show the constant it is */
static void t28(void) {
  R(a[1], a[P()] = !0 ? (V(), g) : (V2(), g));
  R(a[1], a[P()] = (3 && 2 > 1) ? (V(), g) : (V2(), h));
  R(a[1], a[P()] = by((0 || !1) ? (V(), T0) : (V2(), T1)));
  R(a[1], a[P()] = (!1 ? T1 : (V(), T0)).x);
  R(a[1], a[P()] = !1 ?: (V(), g));
}
/* the arm left out reads a local */
static void t29(void) {
  int k = V();
  R(a[1], a[P()] = 1 ? (V(), g) : k);
  R(a[1], a[P()] = (3 && 2 > 1) ? ({ a[2] = 0; a[P()] = (V(), g); 5; }) : k);
}
/* a local's: one whose address the program takes is what the place left in it, any other its own */
static int Q(int *p) { strcat(tr, "Q"); *p = 7; return 1; }
static int self(int d) {
  static int st;
  if (d) { strcat(tr, "s"); st = 7; return 1; }
  R(a[1], st = 1, a[self(1)] = st + 1);
  return 0;
}
static void locals(void) {
  int x, y = 3; static int st; int v[2]; struct s t;
  R(a[1], x = 1, a[Q(&x)] = x);
  R(a[1], x = 1, a[Q(&x)] = x + 1);
  R(a[1], x = 1, a[Q(&x)] += x + 1);
  R(a[1], x = 1, a[Q(&x)] = id(x));
  R(a[1], x = 4, a[1] = --x + Q(&x));
  R(a[1], x = 1, a[Q(&x)] = y + 1);
  R(a[1], st = 1, a[Q(&st)] = st + 1);
  R(a[1], v[0] = 1, a[Q(v)] = v[0] + 1);
  R(a[1], v[0] = 1, a[Q(v)] = v[0]);
  R(a[1], t.y = 1, a[Q(&t.y)] = t.y + 1);
  R(a[1], t = (struct s){1, 1}, a[Q(&t.x)] = by(t) + 1);
}
/* the same of objects no address of which is taken */
static struct gv { int k; struct s in; int v[2]; struct s q[2]; int w[2][2]; } E, E2;
static int PE(void) { strcat(tr, "P"); E.v[1] = 7; E.q[1].y = 8; E.w[1][0] = 9; E.in.y = 5; E2.v[1] = 6; E2.q[1].x = 4; return 1; }
static void e0(void) { E.k = E.in.y = E.v[0] = E.v[1] = E.q[1].y = E.w[1][0] = 1; E2 = E; }
static void t30(void) {
  R(a[1], e0(), a[PE()] = (V(), E).v[1]);
  R(a[1], e0(), a[PE()] = (V(), E).v[V2() - 5]);
  R(a[1], e0(), a[PE()] = (V(), E).v[1] + 1);
  R(a[1], e0(), a[PE()] = (V(), E).q[1].y);
  R(a[1], e0(), a[PE()] = (V(), E).w[1][0]);
  R(a[1], e0(), a[PE()] = (V(), E).in.y);
}
static void t31(void) {
  R(a[1], e0(), a[PE()] = byy((V(), E).q[1]));
  R(a[1], e0(), a[PE()] = (V(), E2 = E).v[1]);
  R(a[1], e0(), a[PE()] = (E2 = E).q[1].x);
  R(a[1], e0(), a[PE()] = (1 ? E : E2).v[1]);
}
/* a copy made: ci's machine in cgo, no room in the frame for it */
static void t32(void) {
  R(a[1], e0(), a[PE()] = (V() ? E : E2).v[1]);
  R(a[1], e0(), a[PE()] = ({ E; }).v[1]);
}
int main(void) {
  t0(); t1(); t2(); t3(); t4(); t5(); t6(); t7(); t8(); t9(); t10(); t11(); t12(); t13(); t14(); t15(); t16(); t17(); t18(); t19(); t20(); t21(); t22(); t23(); t24(); t25(); t26(); t27(); t28(); t29(); t30(); t31(); t32(); locals(); self(0);
  return 0;
}
