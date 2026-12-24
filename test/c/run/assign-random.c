/* ci-run verdict: exit 0. Five of the 200 random programs of assignments (order-random-1224: test/core/diff/order.py, seeds 1, 42,
   99, 143 and 185; the text is kept, not the seeds), a line
   each: the letters of the calls in the order they ran and every object, gcc 15.2's, -O0 and -O2 alike. Place and value see each other's effects; doc/c/SPEC.md §13.3 has the order and its limits. */
#include <stdio.h>
#include <string.h>
struct s { int x, y; };
struct bf { unsigned f : 5; int i : 7; unsigned long long w : 40; _Bool o : 1; };
static char tr[256];
static int a[3], b[3], bb[3], g, h, *gp, *ip[3];
static long l[3], gl;
static unsigned u;
static short sh[3];
static unsigned char uc;
static volatile int vg, va[3];
static double d, da[3];
static struct s S[3], T0, T1, *gs, *ps[3];
static struct bf B[3], B0, B1, *bp;
static int id(int x) { strcat(tr, "i"); return x; }
static int inc(int x) { strcat(tr, "+"); return x + 1; }
static int (*fnp)(int);
/* every object as before a line, small and distinct */
static void z0(void) {
  tr[0] = 0; memset(B, 0, sizeof B);
  for (int k = 0; k < 3; k++) {
    a[k] = 10 + k; b[k] = 1 + k; bb[k] = 20 + k; ip[k] = a; l[k] = 30 + k; sh[k] = 40 + k; va[k] = 50 + k; da[k] = k + .5;
    S[k] = (struct s){60 + k, 70 + k}; ps[k] = S;
  }
  g = 1; h = 2; gp = b; gl = 3; u = 4; uc = 5; vg = 6; d = 1.5; T0 = (struct s){1, 2}; T1 = (struct s){3, 4}; gs = &T0; fnp = id;
  B0 = (struct bf){1, -2, 3, 1}; B1 = (struct bf){4, 5, 6, 0}; bp = &B0;
}
/* the effects: P changes every object a value reads, C a few, V, W, L and D none */
static int P(void) {
  strcat(tr, "P"); g = 7; h = 8; b[0] = 9; b[1] = 11; b[2] = 13; bb[0] = 27; bb[1] = 28; bb[2] = 29; gp = bb; gl = 17; u = 18; uc = 19; vg = 21;
  d = 2.5; T0 = (struct s){31, 32}; T1 = (struct s){33, 34}; gs = &T1; fnp = inc; B0 = (struct bf){7, -8, 9, 0}; B1 = (struct bf){10, 11, 12, 1}; bp = &B1;
  return 1;
}
static int C(int k) { strcat(tr, "c"); g += 2; b[0] = 14; gs = &T1; T0.x = 35; d = 3.5; gl = 23; B0.f = 13; return k; }
static int V(void) { strcat(tr, "V"); return 5; }
static int W(void) { strcat(tr, "W"); return 6; }
static long L(void) { strcat(tr, "L"); return 4; }
static double D(void) { strcat(tr, "D"); return 2.25; }
static int rd(void) { strcat(tr, "r"); return g + b[0]; }
static int ab(int x, int y) { strcat(tr, "f"); return x - y; }
static int sx(struct s p) { strcat(tr, "x"); return p.x; }
static int at(int *p) { strcat(tr, "*"); return p[0]; }
static struct s mk(int x) { strcat(tr, "m"); return (struct s){x, g}; }
static struct s Vs(void) { strcat(tr, "s"); return T0; }
static struct s *Vsp(void) { strcat(tr, "S"); return gs; }
static int *Vip(void) { strcat(tr, "p"); return gp; }
static int (*Vf(void))(int) { strcat(tr, "F"); return fnp; }
static int wh(int *p) { for (int k = 0; k < 3; k++) { if (p == a + k) return k; if (p == b + k) return 10 + k; if (p == bb + k) return 20 + k; } return 99; }
static void out(int seed, int n) {
  printf("%d.%d %s |", seed, n, tr);
  for (int k = 0; k < 3; k++) printf(" %d %d %d %d %ld %d %d %g %d %d %d", a[k], b[k], bb[k], wh(ip[k]), l[k], sh[k], va[k], da[k], S[k].x, S[k].y, ps[k] == &T0 ? -1 : ps[k] == &T1 ? -2 : (int)(ps[k] - S));
  for (int k = 0; k < 3; k++) printf(" %d %d %llu %d", B[k].f, B[k].i, (unsigned long long)B[k].w, B[k].o);
  printf(" | %d %d %d %ld %u %d %d %g | %d %d %d %d %d", g, h, wh(gp), gl, u, uc, vg, d, T0.x, T0.y, T1.x, T1.y, gs == &T1);
  printf(" | %d %d %llu %d %d %d %llu %d %d\n", B0.f, B0.i, (unsigned long long)B0.w, B0.o, B1.f, B1.i, (unsigned long long)B1.w, B1.o, bp == &B1);
}

/* seed 1, family order */
static void p1_l1(void) { z0(); vg = ((((bp->i, B0.f) ? id : inc)((l[P()] |= 7)) ^ W()) * (a[id(0)] = C(3))); out(1, 1); }
static void p1_l2(void) { z0(); S[P()] = mk(C(3)); out(1, 2); }
static void p1_l3(void) { z0(); sh[V() - 4] = (((bp->w > V()) ? ((uc, gp))[1] : 5) ? ((B0.o && u) + (7 || gs->y)) : ((bp->i ? id : fnp)(5) % 3)); out(1, 3); }
static void p1_l4(void) { z0(); l[C(0)] = ((sh[P()])--); out(1, 4); }
static void p1_l5(void) { z0(); ip[vg & 1] = &b[(P() + 1) % 2]; out(1, 5); }
static void p1_l6(void) { z0(); *gs = mk(bp->i); out(1, 6); }
static void p1_l7(void) { z0(); S[C(1)].x = ab(((D(), Vs())).x, C(((u != D()) ? 7 : vg))); out(1, 7); }
static void p1_l8(void) { z0(); (&S[bp->f & 1])->y = id(gp[1]); out(1, 8); }
static void p1_l9(void) { z0(); l[*gp & 1] = (*fnp)(((T0.x)--)); out(1, 9); }
static void p1_l10(void) { z0(); va[2] = ((*(id(0), &a[1]))--); out(1, 10); }
static void p1_l11(void) { z0(); S[P()].x = (unsigned char)g; out(1, 11); }
static void p1_l12(void) { z0(); va[P()] = (sh[P()] = (W(), ((!D()), (L() && gs->x)))); out(1, 12); }
static void p1_l13(void) { z0(); sh[id(1)] = (Vf()((g - 9)) ? (D(), ((S[0].y, gp))[1]) : C(3)); out(1, 13); }
static void p1_l14(void) { z0(); bp->o = (b[0] = L()); out(1, 14); }
static void p1_l15(void) { z0(); a[vg & 1] = (Vip())[1]; out(1, 15); }
static void p1_l16(void) { z0(); gp[P()] = sx(mk((a[0] | L()))); out(1, 16); }
static void p1_l17(void) { z0(); Vsp()->y = (C(3) ? B0.o : rd()); out(1, 17); }
static void p1_l18(void) { z0(); S[id(1)].y = (C(gp[1]) ? (bp->w | C(3)) : (vg ? W() : *gp)); out(1, 18); }
static void p1_l19(void) { z0(); l[P()] = (a[0], B0.o); out(1, 19); }
static void p1_l20(void) { z0(); Vsp()->y = D(); out(1, 20); }
static void p1_l21(void) { z0(); ip[P()] = &gp[1]; out(1, 21); }
static void p1_l22(void) { z0(); a[C(1)] = at((gp + 1)); out(1, 22); }
static void p1_l23(void) { z0(); sh[P() + 1] = ((~at((gp + 0))), id(({ int t = ({ L(); va[1]; }); t; }))); out(1, 23); }
static void p1_l24(void) { z0(); a[P()] -= (l[C(1)] = (fnp((T0).y) || (!(D() < vg)))); out(1, 24); }
static void p1_l25(void) { z0(); ps[vg & 1] = Vsp(); out(1, 25); }
static void p1_l26(void) { z0(); ip[(V(), 2)] = &gp[1]; out(1, 26); }
static void p1_l27(void) { z0(); (&B[(V(), 1)])->w ^= g; out(1, 27); }
static void p1_l28(void) { z0(); l[C(1)] = ab(((6, D()), (gs->x = B0.o)), id(vg)); out(1, 28); }
static void p1_l29(void) { z0(); l[C(2)] = ((T1).y ? vg : sx(*Vsp())); out(1, 29); }
static void p1_l30(void) { z0(); sh[id(2)] %= (h & 1) + 1; out(1, 30); }
static void p1_l31(void) { z0(); S[id(0)] = mk(rd()); out(1, 31); }
static void p1_l32(void) { z0(); va[C(1)] = ((~gs->x), V()); out(1, 32); }
static void p1_l33(void) { z0(); S[P()].x = (*fnp)((T0.x, vg)); out(1, 33); }
static void p1_l34(void) { z0(); ip[gl & 1] = (ab(vg, u) ? gp : a); out(1, 34); }
static void p1_l35(void) { z0(); ps[(V(), 2)] = gs; out(1, 35); }
static void p1_l36(void) { z0(); ps[id(0)] = gs; out(1, 36); }
static void p1_l37(void) { z0(); da[(V(), 1)] = ab((S[0].y * L()), ((bp->i, L()) ? (unsigned char)id(u) : (-C(b[0])))); out(1, 37); }
static void p1_l38(void) { z0(); ps[P() + 1] = Vsp(); out(1, 38); }
static void p1_l39(void) { z0(); sh[P()] = (T0.x == gs->y); out(1, 39); }
static void p1_l40(void) { z0(); sh[V() - 4] = ab(bp->i, gs->y); out(1, 40); }
/* seed 42, family order */
static void p42_l1(void) { z0(); l[id(1)] *= (C(3) == gp[1]); out(42, 1); }
static void p42_l2(void) { z0(); vg = ((mk(W())).x, ((sh[g++ & 1])--)); out(42, 2); }
static void p42_l3(void) { z0(); l[L() - 3] = (((&S[C(0)])->y)++); out(42, 3); }
static void p42_l4(void) { z0(); ip[L() - 3] = &b[(P()) % 2]; out(42, 4); }
static void p42_l5(void) { z0(); l[2] = ((va[(V(), 0)])--); out(42, 5); }
static void p42_l6(void) { z0(); sh[id(0)] = (((mk(a[0])).y == W()) ? id : fnp)(((({ int t = gs->y; t; }), (T0.x, mk(*gp)))).x); out(42, 6); }
static void p42_l7(void) { z0(); da[P()] = ({ D(); V(); }); out(42, 7); }
static void p42_l8(void) { z0(); va[P()] = ((T0).y / V()); out(42, 8); }
static void p42_l9(void) { z0(); (&B[P()])->f = (inc(ab((T0).y, (-W()))) < (l[P()] = ({ int t = C(3); t; }))); out(42, 9); }
static void p42_l10(void) { z0(); ps[C(1)] = Vsp(); out(42, 10); }
static void p42_l11(void) { z0(); ip[L() - 3] = Vip(); out(42, 11); }
static void p42_l12(void) { z0(); *(P(), &a[1]) = (rd(), gp[1]); out(42, 12); }
static void p42_l13(void) { z0(); S[P()] = mk(((d + W()), (4 < d))); out(42, 13); }
static void p42_l14(void) { z0(); da[C(2)] = (((&S[P()])->y = C(3)) + g); out(42, 14); }
static void p42_l15(void) { z0(); va[1] += (++((&S[P()])->y)); out(42, 15); }
static void p42_l16(void) { z0(); ps[0] = (V(), gs); out(42, 16); }
static void p42_l17(void) { z0(); l[g++ & 1] = ({ bp->i; V(); }); out(42, 17); }
static void p42_l18(void) { z0(); va[L() - 3] = at(Vip()); out(42, 18); }
static void p42_l19(void) { z0(); (&B[P()])->i |= (b[0] ? b[0] : V()); out(42, 19); }
static void p42_l20(void) { z0(); S[P()] = Vs(); out(42, 20); }
static void p42_l21(void) { z0(); g = id(({ ((gp)[1] ? id : fnp)((gl ? id : fnp)(gs->x)); ((S[C(2)].x)--); })); out(42, 21); }
static void p42_l22(void) { z0(); a[P()] -= va[1]; out(42, 22); }
static void p42_l23(void) { z0(); va[L() - 3] = at(gp); out(42, 23); }
static void p42_l24(void) { z0(); S[P() + 1].y = (V() ? ({ gs->x; vg; }) : (Vs()).x); out(42, 24); }
static void p42_l25(void) { z0(); b[0] = ((sh[C(2)])--); out(42, 25); }
static void p42_l26(void) { z0(); (&B[(V(), 2)])->o = V(); out(42, 26); }
static void p42_l27(void) { z0(); ps[P()] = (h, gs); out(42, 27); }
static void p42_l28(void) { z0(); S[V() - 4] = S[P()]; out(42, 28); }
static void p42_l29(void) { z0(); *Vip() = (((!B0.f) - ((D() == uc) ? *gp : gl)) / V()); out(42, 29); }
static void p42_l30(void) { z0(); ip[C(1)] = gp; out(42, 30); }
static void p42_l31(void) { z0(); Vsp()->y = V(); out(42, 31); }
static void p42_l32(void) { z0(); (&B[vg & 1])->f = ((L() != a[0]) ? uc : 8); out(42, 32); }
static void p42_l33(void) { z0(); da[P() + 1] *= (((T1).x > C(gl)) ? (_Bool)((g)++) : C(3)); out(42, 33); }
static void p42_l34(void) { z0(); sh[L() - 3] = (short)(((W() ? gp : a))[1] - (&b[(C(0)) % 2])[1]); out(42, 34); }
static void p42_l35(void) { z0(); ps[P()] = (V(), gs); out(42, 35); }
static void p42_l36(void) { z0(); gs->x = (B[P()].o = ((gp[1], D()) || ((gl < V()) ? L() : at(gp)))); out(42, 36); }
static void p42_l37(void) { z0(); da[vg & 1] *= (gp[2] = W()); out(42, 37); }
static void p42_l38(void) { z0(); S[id(0)] = (inc(((va[1] < C(3)) ? V() : W())), mk((sh[1] += B0.o))); out(42, 38); }
static void p42_l39(void) { z0(); va[C(1)] = ({ ((d != V()) ? gs->y : 6); sx(Vs()); }); out(42, 39); }
static void p42_l40(void) { z0(); S[P() + 1].y = ({ int t = ab((L() % V()), (int)B0.o); t; }); out(42, 40); }
/* seed 99, family order */
static void p99_l1(void) { z0(); *(uc & 1, &a[1]) = (B[P()].i = (vg == bp->i)); out(99, 1); }
static void p99_l2(void) { z0(); ip[C(2)] = gp; out(99, 2); }
static void p99_l3(void) { z0(); uc = (S[P()].y = (!(!(((V() == vg) ? gp : a))[1]))); out(99, 3); }
static void p99_l4(void) { z0(); sh[P()] = (-3); out(99, 4); }
static void p99_l5(void) { z0(); S[*gp & 1] = S[(V(), 2)]; out(99, 5); }
static void p99_l6(void) { z0(); va[C(1)] = ((vg)++); out(99, 6); }
static void p99_l7(void) { z0(); (&S[C(0)])->y = (~bp->w); out(99, 7); }
static void p99_l8(void) { z0(); ip[(V(), 1)] = gp; out(99, 8); }
static void p99_l9(void) { z0(); da[P() + 1] = (va[1] && C(3)); out(99, 9); }
static void p99_l10(void) { z0(); ps[2] = Vsp(); out(99, 10); }
static void p99_l11(void) { z0(); *gs = (9 ? S[P()] : mk(S[0].y)); out(99, 11); }
static void p99_l12(void) { z0(); da[P()] = (gp[1] ? rd() : D()); out(99, 12); }
static void p99_l13(void) { z0(); da[P()] = ab((sx(S[g++ & 1]) * ((D() < bp->w) ? (*gs).x : *(Vip()))), (V() / 2)); out(99, 13); }
static void p99_l14(void) { z0(); va[P()] = (--(sh[bp->f & 1])); out(99, 14); }
static void p99_l15(void) { z0(); va[P()] = C(Vf()(((gp + 1))[1])); out(99, 15); }
static void p99_l16(void) { z0(); bp->w = ({ double t = ((da[P() + 1] = W()), (bp->i, D())); t; }); out(99, 16); }
static void p99_l17(void) { z0(); B[g++ & 1].i = V(); out(99, 17); }
static void p99_l18(void) { z0(); l[P() + 1] = id(bp->i); out(99, 18); }
static void p99_l19(void) { z0(); l[2] = (h ? id : fnp)(vg); out(99, 19); }
static void p99_l20(void) { z0(); ip[gs->x & 1] = &b[(P()) % 2]; out(99, 20); }
static void p99_l21(void) { z0(); sh[0] = (C(*((B0.f ? gp : a))) ? id : inc)(inc(bp->w)); out(99, 21); }
static void p99_l22(void) { z0(); l[V() - 4] = (5 ? (D() ? 0 : 9) : (!vg)); out(99, 22); }
static void p99_l23(void) { z0(); da[2] = (((l[2])--) + ((4, V()) ? ({ int t = W(); t; }) : (bp->i - va[1]))); out(99, 23); }
static void p99_l24(void) { z0(); l[P() + 1] = (inc((*fnp)(gp[1])) ? (*Vsp()).y : inc(((sh[g++ & 1])++))); out(99, 24); }
static void p99_l25(void) { z0(); ip[P()] = ((va[1] == g), gp); out(99, 25); }
static void p99_l26(void) { z0(); g = ((S[0].y && u) ^ *(Vip())); out(99, 26); }
static void p99_l27(void) { z0(); da[P() + 1] = (d == ((struct s){(D() ? id : inc)(S[0].y), L()}).x); out(99, 27); }
static void p99_l28(void) { z0(); bp->f = (++(sh[P()])); out(99, 28); }
static void p99_l29(void) { z0(); ip[(V(), 2)] = Vip(); out(99, 29); }
static void p99_l30(void) { z0(); va[P()] += (gp[1], gs->x); out(99, 30); }
static void p99_l31(void) { z0(); a[P()] = ((B[P()].w = ((W() ^ C(3)) >> V())) | va[1]); out(99, 31); }
static void p99_l32(void) { z0(); va[P()] /= (id(1) + 1); out(99, 32); }
static void p99_l33(void) { z0(); *gs = mk((gp[2] |= ((C(3), bp->i) / 3))); out(99, 33); }
static void p99_l34(void) { z0(); *(P(), &a[1]) = (l[P()] = B0.o); out(99, 34); }
static void p99_l35(void) { z0(); Vsp()->y = ((*Vsp()).x & (char)(S[(V(), 2)]).x); out(99, 35); }
static void p99_l36(void) { z0(); da[(V(), 1)] = g; out(99, 36); }
static void p99_l37(void) { z0(); g -= sx(Vs()); out(99, 37); }
static void p99_l38(void) { z0(); da[W() - 5] = id((long)({ int t = C(3); t; })); out(99, 38); }
static void p99_l39(void) { z0(); l[C(0)] <<= (h & 1) + 1; out(99, 39); }
static void p99_l40(void) { z0(); va[h & 1] = ((B0.f == gs->x) ? (unsigned)gs->y : L()); out(99, 40); }
/* seed 143, family order */
static void p143_l1(void) { z0(); sh[P() + 1] = (rd(), 3); out(143, 1); }
static void p143_l2(void) { z0(); ps[P() + 1] = Vsp(); out(143, 2); }
static void p143_l3(void) { z0(); l[g++ & 1] = at(gp); out(143, 3); }
static void p143_l4(void) { z0(); bp->o = *(&b[(P()) % 2]); out(143, 4); }
static void p143_l5(void) { z0(); sh[P()] = (l[gl & 1] |= W()); out(143, 5); }
static void p143_l6(void) { z0(); l[g++ & 1] ^= ((struct s){(bp->w % 2), (&b[(P()) % 2])[1]}).y; out(143, 6); }
static void p143_l7(void) { z0(); ip[P()] = &gp[1]; out(143, 7); }
static void p143_l8(void) { z0(); a[L() - 3] &= (*gp |= L()); out(143, 8); }
static void p143_l9(void) { z0(); Vsp()->y = (gl ? id : inc)(6); out(143, 9); }
static void p143_l10(void) { z0(); va[(V(), 2)] = ((T0).x, (_Bool)(-3)); out(143, 10); }
static void p143_l11(void) { z0(); l[vg & 1] = (({ int t = sx(T0); t; }) % 3); out(143, 11); }
static void p143_l12(void) { z0(); *(C(1), &a[1]) = ({ (({ int t = (sh[P() + 1] = 7); t; }), ((sh[2])--)); *(gp); }); out(143, 12); }
static void p143_l13(void) { z0(); (&S[P()])->y = ((W() % 2) ^ sx(Vs())); out(143, 13); }
static void p143_l14(void) { z0(); l[gl & 1] = (--(a[P()])); out(143, 14); }
static void p143_l15(void) { z0(); gs->x = ab((l[V() - 4] += (-V())), (vg & ((mk(B0.o)).x ? ab(gp[1], rd()) : (T0).y))); out(143, 15); }
static void p143_l16(void) { z0(); gs->x = (((W() | B0.o), V()) ? (C(3), ({ 2; B0.o; })) : (unsigned char)(a[0] % 2)); out(143, 16); }
static void p143_l17(void) { z0(); va[P()] = ((&B[P()])->w = (gs->x, B0.o)); out(143, 17); }
static void p143_l18(void) { z0(); va[P() + 1] &= *((h, gp)); out(143, 18); }
static void p143_l19(void) { z0(); B[C(2)].f += *(&b[(0) % 2]); out(143, 19); }
static void p143_l20(void) { z0(); l[L() - 3] = Vf()(a[0]); out(143, 20); }
static void p143_l21(void) { z0(); l[P()] = ({ int t = h; t; }); out(143, 21); }
static void p143_l22(void) { z0(); da[C(0)] = ((0 - C(sx(T1))), bp->i); out(143, 22); }
static void p143_l23(void) { z0(); (&S[P()])->y = (gp[P() + 1] = V()); out(143, 23); }
static void p143_l24(void) { z0(); gp[P()] = ((D() ? mk(C(3)) : *Vsp())).x; out(143, 24); }
static void p143_l25(void) { z0(); g *= ({ int t = (C(3), b[0]); t; }); out(143, 25); }
static void p143_l26(void) { z0(); ps[g++ & 1] = Vsp(); out(143, 26); }
static void p143_l27(void) { z0(); sh[C(1)] = C(3); out(143, 27); }
static void p143_l28(void) { z0(); a[P()] *= ({ d; 3; }); out(143, 28); }
static void p143_l29(void) { z0(); *Vip() = (++(vg)); out(143, 29); }
static void p143_l30(void) { z0(); b[0] = id(((B0.o, L()), (gp)[1])); out(143, 30); }
static void p143_l31(void) { z0(); l[P()] = rd(); out(143, 31); }
static void p143_l32(void) { z0(); a[V() - 4] /= (h & 1) + 1; out(143, 32); }
static void p143_l33(void) { z0(); l[P()] = (--(va[P()])); out(143, 33); }
static void p143_l34(void) { z0(); B[W() - 5].o = ((d < rd()) ? (*gs).y : (uc ^ 4)); out(143, 34); }
static void p143_l35(void) { z0(); sh[P()] = (gl |= C(3)); out(143, 35); }
static void p143_l36(void) { z0(); S[V() - 4] = (((C(g) ? gs->y : ((gs->x > bp->i) ? id : fnp)(g)) & (sh[P()] = (a[0] % V()))), T1); out(143, 36); }
static void p143_l37(void) { z0(); gs->x |= ({ ((gp = bb))[1]; (va[2] += (((l[g++ & 1])++) < (B[P()].f = B0.o))); }); out(143, 37); }
static void p143_l38(void) { z0(); B[P()].o = ({ ab(({ ((uc < g) ? T0.x : uc); (B0.o, C(3)); }), ab((W() && rd()), (uc << 3))); 6; }); out(143, 38); }
static void p143_l39(void) { z0(); B[g++ & 1].w ^= ((L(), gs->x) && (bp->w ? 1 : rd())); out(143, 39); }
static void p143_l40(void) { z0(); (&S[C(2)])->y *= B0.f; out(143, 40); }
/* seed 185, family order */
static void p185_l1(void) { z0(); l[P()] = ({ id(id(u)); (((a[0] < D()) ? W() : d), (rd() || C(3))); }); out(185, 1); }
static void p185_l2(void) { z0(); sh[V() - 4] = D(); out(185, 2); }
static void p185_l3(void) { z0(); B[gl & 1].o = (vg, (va[P()] |= V())); out(185, 3); }
static void p185_l4(void) { z0(); bp->o = ((g == sx(T0)) ? id((uc << 3)) : uc); out(185, 4); }
static void p185_l5(void) { z0(); va[P()] = *gp; out(185, 5); }
static void p185_l6(void) { z0(); gl = (gl / V()); out(185, 6); }
static void p185_l7(void) { z0(); ip[1] = (((L() ? d : V()) * gs->x), gp); out(185, 7); }
static void p185_l8(void) { z0(); B[2].i *= (~V()); out(185, 8); }
static void p185_l9(void) { z0(); ip[P()] = ((b[0] != d) ? gp : a); out(185, 9); }
static void p185_l10(void) { z0(); S[(V(), 2)] = S[P()]; out(185, 10); }
static void p185_l11(void) { z0(); sh[vg & 1] <<= (id(2) + 1); out(185, 11); }
static void p185_l12(void) { z0(); l[P() + 1] = (-b[0]); out(185, 12); }
static void p185_l13(void) { z0(); gp[(V(), 1)] = rd(); out(185, 13); }
static void p185_l14(void) { z0(); bp->o = (l[id(1)] |= V()); out(185, 14); }
static void p185_l15(void) { z0(); va[P()] -= sx(T1); out(185, 15); }
static void p185_l16(void) { z0(); ps[vg & 1] = Vsp(); out(185, 16); }
static void p185_l17(void) { z0(); ps[bp->f & 1] = (((da[P()])--), gs); out(185, 17); }
static void p185_l18(void) { z0(); sh[P()] = (va[1] ^ g); out(185, 18); }
static void p185_l19(void) { z0(); bp->w = (bp->i == (B0.f ? (!D()) : (b[0] < ab(vg, B0.o)))); out(185, 19); }
static void p185_l20(void) { z0(); da[C(2)] = ((va[P()] = W()) % V()); out(185, 20); }
static void p185_l21(void) { z0(); S[C(2)] = mk(h); out(185, 21); }
static void p185_l22(void) { z0(); sh[g++ & 1] = (B[W() - 5].w = ({ L(); 1; })); out(185, 22); }
static void p185_l23(void) { z0(); va[P()] = T0.x; out(185, 23); }
static void p185_l24(void) { z0(); bp->w += (va[P()] |= (C(3) ? id : inc)(B0.f)); out(185, 24); }
static void p185_l25(void) { z0(); ps[P()] = (V(), gs); out(185, 25); }
static void p185_l26(void) { z0(); ip[P()] = &b[(P()) % 2]; out(185, 26); }
static void p185_l27(void) { z0(); sh[id(2)] *= at(&b[(P()) % 2]); out(185, 27); }
static void p185_l28(void) { z0(); d = at(Vip()); out(185, 28); }
static void p185_l29(void) { z0(); ps[(V(), 1)] = (V(), gs); out(185, 29); }
static void p185_l30(void) { z0(); (&B[V() - 4])->o = (-gs->x); out(185, 30); }
static void p185_l31(void) { z0(); a[P() + 1] += (gs->x |= (long)({ (mk(gp[1])).y; (~W()); })); out(185, 31); }
static void p185_l32(void) { z0(); ip[P()] = (rd() ? gp : a); out(185, 32); }
static void p185_l33(void) { z0(); ps[g++ & 1] = Vsp(); out(185, 33); }
static void p185_l34(void) { z0(); b[0] = (b[0] && rd()); out(185, 34); }
static void p185_l35(void) { z0(); gs->x = (((gp[1], va[1]) == g), inc((W() % V()))); out(185, 35); }
static void p185_l36(void) { z0(); sh[P()] = ((C(3), (3 ? id : inc)(va[1])), fnp((2 < g))); out(185, 36); }
static void p185_l37(void) { z0(); gs->x = (((T0).x < C(3)) ? ((W() ? a[0] : d), ({ rd(); g; })) : *(gp)); out(185, 37); }
static void p185_l38(void) { z0(); ps[(V(), 1)] = Vsp(); out(185, 38); }
static void p185_l39(void) { z0(); l[P()] -= ((bp->i, (++(sh[P() + 1]))) / V()); out(185, 39); }
static void p185_l40(void) { z0(); sh[V() - 4] = gs->y; out(185, 40); }
int main(void) {
  p1_l1(); p1_l2(); p1_l3(); p1_l4(); p1_l5(); p1_l6(); p1_l7(); p1_l8(); p1_l9(); p1_l10(); p1_l11(); p1_l12(); p1_l13(); p1_l14(); p1_l15(); p1_l16(); p1_l17(); p1_l18(); p1_l19(); p1_l20(); p1_l21(); p1_l22(); p1_l23(); p1_l24(); p1_l25(); p1_l26(); p1_l27(); p1_l28(); p1_l29(); p1_l30(); p1_l31(); p1_l32(); p1_l33(); p1_l34(); p1_l35(); p1_l36(); p1_l37(); p1_l38(); p1_l39(); p1_l40();
  p42_l1(); p42_l2(); p42_l3(); p42_l4(); p42_l5(); p42_l6(); p42_l7(); p42_l8(); p42_l9(); p42_l10(); p42_l11(); p42_l12(); p42_l13(); p42_l14(); p42_l15(); p42_l16(); p42_l17(); p42_l18(); p42_l19(); p42_l20(); p42_l21(); p42_l22(); p42_l23(); p42_l24(); p42_l25(); p42_l26(); p42_l27(); p42_l28(); p42_l29(); p42_l30(); p42_l31(); p42_l32(); p42_l33(); p42_l34(); p42_l35(); p42_l36(); p42_l37(); p42_l38(); p42_l39(); p42_l40();
  p99_l1(); p99_l2(); p99_l3(); p99_l4(); p99_l5(); p99_l6(); p99_l7(); p99_l8(); p99_l9(); p99_l10(); p99_l11(); p99_l12(); p99_l13(); p99_l14(); p99_l15(); p99_l16(); p99_l17(); p99_l18(); p99_l19(); p99_l20(); p99_l21(); p99_l22(); p99_l23(); p99_l24(); p99_l25(); p99_l26(); p99_l27(); p99_l28(); p99_l29(); p99_l30(); p99_l31(); p99_l32(); p99_l33(); p99_l34(); p99_l35(); p99_l36(); p99_l37(); p99_l38(); p99_l39(); p99_l40();
  p143_l1(); p143_l2(); p143_l3(); p143_l4(); p143_l5(); p143_l6(); p143_l7(); p143_l8(); p143_l9(); p143_l10(); p143_l11(); p143_l12(); p143_l13(); p143_l14(); p143_l15(); p143_l16(); p143_l17(); p143_l18(); p143_l19(); p143_l20(); p143_l21(); p143_l22(); p143_l23(); p143_l24(); p143_l25(); p143_l26(); p143_l27(); p143_l28(); p143_l29(); p143_l30(); p143_l31(); p143_l32(); p143_l33(); p143_l34(); p143_l35(); p143_l36(); p143_l37(); p143_l38(); p143_l39(); p143_l40();
  p185_l1(); p185_l2(); p185_l3(); p185_l4(); p185_l5(); p185_l6(); p185_l7(); p185_l8(); p185_l9(); p185_l10(); p185_l11(); p185_l12(); p185_l13(); p185_l14(); p185_l15(); p185_l16(); p185_l17(); p185_l18(); p185_l19(); p185_l20(); p185_l21(); p185_l22(); p185_l23(); p185_l24(); p185_l25(); p185_l26(); p185_l27(); p185_l28(); p185_l29(); p185_l30(); p185_l31(); p185_l32(); p185_l33(); p185_l34(); p185_l35(); p185_l36(); p185_l37(); p185_l38(); p185_l39(); p185_l40();
  return 0;
}
