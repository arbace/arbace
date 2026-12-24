/* ci-run verdict: exit 0. order-rest.c's rows with _BitInt operands (c-order-rest-1224), apart: c2r prints no _BitInt. gcc 15.2's lines, -O0 and
   -O2 alike. */
#include <stdio.h>
static signed char gsc, asc[3]; static signed char *psc = &gsc;
static unsigned char guc, auc[3]; static unsigned char *puc = &guc;
static short gsh, ash[3]; static short *psh = &gsh;
static unsigned short gus, aus[3]; static unsigned short *pus = &gus;
static int gi, ai[3]; static int *pi = &gi;
static unsigned gu, au[3]; static unsigned *pu = &gu;
static long gl, al[3]; static long *pl = &gl;
static unsigned long gul, aul[3]; static unsigned long *pul = &gul;
static _Bool gb, ab[3]; static _Bool *pb = &gb;
static _BitInt(17) gb1, ab1[3]; static _BitInt(17) *pb1 = &gb1;
static _BitInt(40) gb4, ab4[3]; static _BitInt(40) *pb4 = &gb4;
static unsigned _BitInt(40) gv4, av4[3]; static unsigned _BitInt(40) *pv4 = &gv4;
static unsigned _BitInt(17) gv1, av1[3]; static unsigned _BitInt(17) *pv1 = &gv1;
static struct { unsigned f : 5, n : 12; int m : 20; unsigned long w : 40; signed char c; short s; } B;
static char tr[99]; static int tn, tick;
static void bump(char c) {
  tr[tn++] = c; tr[tn] = 0; tick++; int v = 3 * tick + 2;
  gsc = asc[1] = v;
  guc = auc[1] = v;
  gsh = ash[1] = v;
  gus = aus[1] = v;
  gi = ai[1] = v;
  gu = au[1] = v;
  gl = al[1] = v;
  gul = aul[1] = v;
  gb = ab[1] = v > 4;
  gb1 = ab1[1] = v;
  gb4 = ab4[1] = v;
  gv4 = av4[1] = v;
  gv1 = av1[1] = v;
  B.f = B.n = B.m = B.w = B.c = B.s = v;
}
static void reset(void) { tick = -1; tn = 0; bump('.'); tick = 0; tn = 0; tr[0] = 0; }
static signed char fsc(void) { bump('s'); return tick & 3; } static signed char (*qsc)(void) = fsc; static signed char idsc(signed char x) { return x; }
static unsigned char fuc(void) { bump('u'); return tick & 3; } static unsigned char (*quc)(void) = fuc; static unsigned char iduc(unsigned char x) { return x; }
static short fsh(void) { bump('s'); return tick & 3; } static short (*qsh)(void) = fsh; static short idsh(short x) { return x; }
static unsigned short fus(void) { bump('u'); return tick & 3; } static unsigned short (*qus)(void) = fus; static unsigned short idus(unsigned short x) { return x; }
static int fi(void) { bump('i'); return tick & 3; } static int (*qi)(void) = fi; static int idi(int x) { return x; }
static unsigned fu(void) { bump('u'); return tick & 3; } static unsigned (*qu)(void) = fu; static unsigned idu(unsigned x) { return x; }
static long fl(void) { bump('l'); return tick & 3; } static long (*ql)(void) = fl; static long idl(long x) { return x; }
static unsigned long ful(void) { bump('u'); return tick & 3; } static unsigned long (*qul)(void) = ful; static unsigned long idul(unsigned long x) { return x; }
static _Bool fb(void) { bump('b'); return tick & 3; } static _Bool (*qb)(void) = fb; static _Bool idb(_Bool x) { return x; }
static _BitInt(17) fb1(void) { bump('b'); return tick & 3; } static _BitInt(17) (*qb1)(void) = fb1; static _BitInt(17) idb1(_BitInt(17) x) { return x; }
static _BitInt(40) fb4(void) { bump('b'); return tick & 3; } static _BitInt(40) (*qb4)(void) = fb4; static _BitInt(40) idb4(_BitInt(40) x) { return x; }
static unsigned _BitInt(40) fv4(void) { bump('v'); return tick & 3; } static unsigned _BitInt(40) (*qv4)(void) = fv4; static unsigned _BitInt(40) idv4(unsigned _BitInt(40) x) { return x; }
static unsigned _BitInt(17) fv1(void) { bump('v'); return tick & 3; } static unsigned _BitInt(17) (*qv1)(void) = fv1; static unsigned _BitInt(17) idv1(unsigned _BitInt(17) x) { return x; }
static void r0(void) {
  { reset(); unsigned _BitInt(40) v = ((qsc () + fi ()) | (1 ^ gi)); printf("0 %lld %s\n", (long long)v, tr); }
  { reset(); unsigned _BitInt(17) v = (~((qb1 (), ai[1])) - ((fi () + 1) + (ful () + gu))); printf("1 %lld %s\n", (long long)v, tr); }
  { reset(); long long v = (gv1 = (fv4 (), (fv1 () * 7))); printf("2 %lld %lld %s\n", v, (long long)gv1, tr); }
  { reset(); long v = (((qi () - gv1) | (fsc () ^ fb ())) + ((fv1 () * *pb4) + (B.n + ai[1]))); printf("3 %lld %s\n", (long long)v, tr); }
  { reset(); long long v = (gi = ~((quc (), (gi | fv4 ())))); printf("4 %lld %lld %s\n", v, (long long)gi, tr); }
  { reset(); unsigned _BitInt(40) v = (fv1 (), ((gb1 ^ 1) | (fus () ^ 5))); printf("5 %lld %s\n", (long long)v, tr); }
  { reset(); unsigned _BitInt(17) v = ((fb (), qv1 ()) - (fv4 (), 2)); printf("6 %lld %s\n", (long long)v, tr); }
  { reset(); unsigned char v = (((fb1 () + B.m) + (fb4 (), qb1 ())) - ((aus[1] + 3) & (fv1 () - qsc ()))); printf("7 %lld %s\n", (long long)v, tr); }
  { reset(); gb4 -= (((fv1 () + fb4 ()) | (1 & 2)) + (qv1 (), ((_BitInt(40)) fb4 ()))); printf("8 %lld %s\n", (long long)gb4, tr); }
  { reset(); long long v = (gb1 = (((unsigned _BitInt(17)) gv1) | (fl () ^ B.c))); printf("9 %lld %lld %s\n", v, (long long)gb1, tr); }
  { reset(); long long v = (gb4 = ((7 * qu ()) ^ (fl (), B.s))); printf("10 %lld %lld %s\n", v, (long long)gb4, tr); }
  { reset(); unsigned _BitInt(40) v = ((1 & ql ()) * (ful (), fv1 ())); printf("11 %lld %s\n", (long long)v, tr); }
  { reset(); long long v = (gsc = ((2 + fi ()) - (qv4 (), fb1 ()))); printf("12 %lld %lld %s\n", v, (long long)gsc, tr); }
  { reset(); guc += (fv1 (), ((unsigned _BitInt(40)) (gl ^ qv1 ()))); printf("13 %lld %s\n", (long long)guc, tr); }
  { reset(); _BitInt(17) v = (((unsigned char) (qsc () + gv1)) & ((qul (), B.n) ^ (2 + gl))); printf("14 %lld %s\n", (long long)v, tr); }
  { reset(); gb4 += ((gv4 * B.f) + (fb4 (), fv4 ())); printf("15 %lld %s\n", (long long)gb4, tr); }
  { reset(); signed char v = ((-(qv4 ()) | ((short) 5)) & ((*pb1 + 2) * (7 * qv4 ()))); printf("16 %lld %s\n", (long long)v, tr); }
  { reset(); long long v = (*pv4 = ((-(fb4 ()) - (av4[1] ^ gul)) + -((fsc (), fv4 ())))); printf("17 %lld %lld %s\n", v, (long long)*pv4, tr); }
  { reset(); gb4 |= (gb1 ^ qsh ()); printf("18 %lld %s\n", (long long)gb4, tr); }
  { reset(); _BitInt(40) v = (((gv4 + ful ()) * (fv1 () + fv4 ())) - ((gsh & 7) - (2 + qsc ()))); printf("19 %lld %s\n", (long long)v, tr); }
}
static void r20(void) {
  { reset(); gb4 += (((gl + av4[1]) - (qv4 (), fb4 ())) - ((fuc () - fsc ()) & -(fl ()))); printf("20 %lld %s\n", (long long)gb4, tr); }
  { reset(); B.m -= ((gv4 & fl ()) - ~(fv1 ())); printf("21 %lld %s\n", (long long)B.m, tr); }
  { reset(); long long v = (gi = (~((fv4 (), fv4 ())) + ((fv4 (), 7) ^ ~(B.f)))); printf("22 %lld %lld %s\n", v, (long long)gi, tr); }
  { reset(); long long v = (B.s = (((fv4 (), fsh ()) * ((_BitInt(40)) gb)) - ((gb1 ^ fsh ()) - (*pv1 - av1[1])))); printf("23 %lld %lld %s\n", v, (long long)B.s, tr); }
  { reset(); unsigned _BitInt(17) v = ((-(fus ()) + (fb4 () & 5)) & ~(-(fl ()))); printf("24 %lld %s\n", (long long)v, tr); }
  { reset(); gsh += (((unsigned _BitInt(17)) qv4 ()) | (fl (), fsh ())); printf("25 %lld %s\n", (long long)gsh, tr); }
  { reset(); unsigned _BitInt(40) v = (~(fb1 ()) | (gv1 ^ fsh ())); printf("26 %lld %s\n", (long long)v, tr); }
  { reset(); long long v = (gus = ((fus () + B.w) + (fb (), *pi))); printf("27 %lld %lld %s\n", v, (long long)gus, tr); }
  { reset(); _BitInt(17) v = (((5 - fb1 ()) * (gv1 & fv4 ())) + ((*pus + B.s) * (qsc (), fsh ()))); printf("28 %lld %s\n", (long long)v, tr); }
  { reset(); unsigned long v = (((_BitInt(17)) ful ()) - (fuc (), gl)); printf("29 %lld %s\n", (long long)v, tr); }
  { reset(); _BitInt(40) v = (-(qul ()) ^ (fus (), fv4 ())); printf("30 %lld %s\n", (long long)v, tr); }
  { reset(); unsigned _BitInt(17) v = -((gus - qsc ())); printf("31 %lld %s\n", (long long)v, tr); }
  { reset(); _BitInt(17) v = (((unsigned short) ~(B.s)) | (~(fv1 ()) - -(fb4 ()))); printf("32 %lld %s\n", (long long)v, tr); }
  { reset(); unsigned _BitInt(17) v = (((unsigned _BitInt(17)) (fi (), 5)) + ((gi * gv1) * (fv1 (), fl ()))); printf("33 %lld %s\n", (long long)v, tr); }
  { reset(); _BitInt(40) v = (gb1 & fus ()); printf("34 %lld %s\n", (long long)v, tr); }
  { reset(); long long v = (gb4 = ((3 & fb4 ()) - (fb4 (), fb4 ()))); printf("35 %lld %lld %s\n", v, (long long)gb4, tr); }
  { reset(); unsigned char v = (-(fuc ()) + (gv1 + 3)); printf("36 %lld %s\n", (long long)v, tr); }
  { reset(); av1[1] -= ((-(fu ()) - ((unsigned) gb1)) + (fsc (), (fv4 () - 2))); printf("37 %lld %s\n", (long long)av1[1], tr); }
  { reset(); unsigned _BitInt(17) v = ((fv4 () - ful ()) | (fsh (), fv4 ())); printf("38 %lld %s\n", (long long)v, tr); }
  { reset(); unsigned long v = ((fv4 (), gb4) | ((int) fv4 ())); printf("39 %lld %s\n", (long long)v, tr); }
}
static void r40(void) {
  { reset(); B.w ^= ((_BitInt(40)) (~(fv4 ()) + (gl | 2))); printf("40 %lld %s\n", (long long)B.w, tr); }
  { reset(); unsigned _BitInt(17) v = ((-(aul[1]) - (qi () - 5)) + (((_BitInt(17)) qb4 ()) - ((unsigned _BitInt(17)) fu ()))); printf("41 %lld %s\n", (long long)v, tr); }
  { reset(); _BitInt(17) v = (fl (), (qv1 (), (gv4 + ql ()))); printf("42 %lld %s\n", (long long)v, tr); }
  { reset(); gus ^= (((_BitInt(40)) qb4 ()) | (qv4 (), qb1 ())); printf("43 %lld %s\n", (long long)gus, tr); }
  { reset(); long long v = (B.w = (((qv4 () + gi) * (fv1 () + ab4[1])) + ((fuc (), fi ()) ^ (fi () | gsc)))); printf("44 %lld %lld %s\n", v, (long long)B.w, tr); }
  { reset(); *pl &= ((-(7) - (ful (), fv1 ())) - (fsh (), -(gv4))); printf("45 %lld %s\n", (long long)*pl, tr); }
  { reset(); unsigned v = (((fus () | qv1 ()) - (1 * qsc ())) + ((*pus - qus ()) - (fb4 (), qb1 ()))); printf("46 %lld %s\n", (long long)v, tr); }
  { reset(); unsigned _BitInt(17) v = (((gb - B.m) - (fv1 () & fsh ())) - ((fuc (), fb4 ()) + ((unsigned short) gb4))); printf("47 %lld %s\n", (long long)v, tr); }
  { reset(); long long v = (gsh = ((fv4 () & *psh) - (fi (), fb4 ()))); printf("48 %lld %lld %s\n", v, (long long)gsh, tr); }
  { reset(); _BitInt(40) v = ((fl (), (gi - gb)) - ((fb4 (), fv1 ()) - ((long) fuc ()))); printf("49 %lld %s\n", (long long)v, tr); }
}
static void r50(void) {
  { reset(); long long v = (gv4 = (((fuc () - fv4 ()) & -(gb)) - ((fb1 () - 5) + -(fb1 ())))); printf("50 %lld %lld %s\n", v, (long long)gv4, tr); }
  { reset(); gi &= (((qb1 (), fv4 ()) - (qb1 () - 7)) ^ ~(((_BitInt(40)) gb4))); printf("51 %lld %s\n", (long long)gi, tr); }
  { reset(); unsigned char v = ((-(1) - (fv1 () ? 2 : fu ())) + ((fv1 () + fb4 ()) - (ql (), B.f))); printf("52 %lld %s\n", (long long)v, tr); }
  { reset(); gb4 += (~((B.m ? fi () : gv4)) + (fb1 (), (B.s == fv1 ()))); printf("53 %lld %s\n", (long long)gb4, tr); }
}
int main(void) {
  r0();
  r20();
  r40();
  r50();
  return 0;
}
