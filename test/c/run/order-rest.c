/* ci-run verdict: exit 0. Integer expressions gcc rewrites before it orders their operands (c-order-rest-1224, doc/c/SPEC.md §13.3): rows of
   test/core/diff/order_rest.py kept as text, most of them read otherwise by the rule of one operation alone. gcc 15.2's lines, -O0 and -O2
   alike. */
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
static void r0(void) {
  { reset(); signed char v = (idus (gl) - (fl () | fsc ())); printf("0 %lld %s\n", (long long)v, tr); }
  { reset(); long long v = (B.w = ((((int) fsc ()) - (1 + fsh ())) - ((fuc () - fu ()) - (ful () << (fb () & 3))))); printf("1 %lld %lld %s\n", v, (long long)B.w, tr); }
  { reset(); long long v = (gi = ((unsigned char) qb ())); printf("2 %lld %lld %s\n", v, (long long)gi, tr); }
  { reset(); unsigned long v = idsc (((int) (fi () << (B.n & 3)))); printf("3 %lld %s\n", (long long)v, tr); }
  { reset(); gul ^= (5 + ful ()); printf("4 %lld %s\n", (long long)gul, tr); }
  { reset(); B.w -= ~((gu << (ful () & 3))); printf("5 %lld %s\n", (long long)B.w, tr); }
  { reset(); unsigned long v = (qb (), ((signed char) (fi () ? aul[1] : fi ()))); printf("6 %lld %s\n", (long long)v, tr); }
  { reset(); gb |= (qsh (), fsc ()); printf("7 %lld %s\n", (long long)gb, tr); }
  { reset(); unsigned char v = ((ql (), (ful (), gsc)) + iduc ((qu () & qus ()))); printf("8 %lld %s\n", (long long)v, tr); }
  { reset(); short v = ((qus (), (7 ? 5 : gsc)) + ((int) ((short) fuc ()))); printf("9 %lld %s\n", (long long)v, tr); }
  { reset(); gsc += (7 != qu ()); printf("10 %lld %s\n", (long long)gsc, tr); }
  { reset(); int v = (ful () < qul ()); printf("11 %lld %s\n", (long long)v, tr); }
  { reset(); *pul += (guc - fu ()); printf("12 %lld %s\n", (long long)*pul, tr); }
  { reset(); long long v = (gus = ~((fu (), fi ()))); printf("13 %lld %lld %s\n", v, (long long)gus, tr); }
  { reset(); B.m &= (fuc (), (5 | 2)); printf("14 %lld %s\n", (long long)B.m, tr); }
  { reset(); unsigned short v = ((((signed char) B.m) | (gus | ql ())) + ((unsigned long) (fl (), 3))); printf("15 %lld %s\n", (long long)v, tr); }
  { reset(); unsigned v = (fi () - B.w); printf("16 %lld %s\n", (long long)v, tr); }
  { reset(); long long v = (gi = ((long) (fb () + qul ()))); printf("17 %lld %lld %s\n", v, (long long)gi, tr); }
  { reset(); unsigned v = ((fsh (), gb) < (fl () - fsc ())); printf("18 %lld %s\n", (long long)v, tr); }
  { reset(); unsigned short v = (qus (), (gul ^ gl)); printf("19 %lld %s\n", (long long)v, tr); }
}
static void r20(void) {
  { reset(); signed char v = ((fl (), (gul & ful ())) - (idsh (qsh ()) - (fu () ? qus () : *puc))); printf("20 %lld %s\n", (long long)v, tr); }
  { reset(); unsigned char v = -(fi ()); printf("21 %lld %s\n", (long long)v, tr); }
  { reset(); long long v = (gl = ~(-((fl () & gi)))); printf("22 %lld %lld %s\n", v, (long long)gl, tr); }
  { reset(); long long v = (B.f = (((3 + qus ()) * (gsh & ful ())) + (qsc (), ((unsigned char) gl)))); printf("23 %lld %lld %s\n", v, (long long)B.f, tr); }
  { reset(); unsigned char v = -((qsc (), 2)); printf("24 %lld %s\n", (long long)v, tr); }
  { reset(); unsigned long v = ((-(gul) + (fi () + gsc)) << (B.c & 3)); printf("25 %lld %s\n", (long long)v, tr); }
  { reset(); gsc -= ((ful () + fi ()) | (qi (), B.f)); printf("26 %lld %s\n", (long long)gsc, tr); }
  { reset(); gl &= (((qi (), *pi) | (qu (), qsh ())) + (~(gu) * (qb (), *psc))); printf("27 %lld %s\n", (long long)gl, tr); }
  { reset(); short v = ((((long) fu ()) & (gl * gul)) & -((fi (), gi))); printf("28 %lld %s\n", (long long)v, tr); }
  { reset(); *puc &= (((signed char) ~(B.s)) + ((fb () + gul) | (fus (), gul))); printf("29 %lld %s\n", (long long)*puc, tr); }
  { reset(); gul ^= ((qu (), (guc ? gsc : asc[1])) - ((fl (), gb) & (fb (), fsh ()))); printf("30 %lld %s\n", (long long)gul, tr); }
  { reset(); short v = (fuc () ? ((fsc () | *pul) - (fb (), fsc ())) : (fsc (), (fi (), B.w))); printf("31 %lld %s\n", (long long)v, tr); }
  { reset(); B.c -= (((unsigned short) gul) == (fi (), gu)); printf("32 %lld %s\n", (long long)B.c, tr); }
  { reset(); long long v = (al[1] = (((gu + 7) & -(fb ())) * (idsh (qb ()) + (fus (), gul)))); printf("33 %lld %lld %s\n", v, (long long)al[1], tr); }
  { reset(); long long v = (gb = (-(fi ()) - -(fuc ()))); printf("34 %lld %lld %s\n", v, (long long)gb, tr); }
  { reset(); long v = (((signed char) gi) + (fb (), 2)); printf("35 %lld %s\n", (long long)v, tr); }
  { reset(); short v = ~((gsh - fsc ())); printf("36 %lld %s\n", (long long)v, tr); }
  { reset(); long long v = (*pu = (((long) qb ()) - (fus (), 5))); printf("37 %lld %lld %s\n", v, (long long)*pu, tr); }
  { reset(); signed char v = (((fi () * gi) + ~(fl ())) - ((fb (), quc ()) & (quc () & fus ()))); printf("38 %lld %s\n", (long long)v, tr); }
  { reset(); int v = (((fsc (), B.s) ^ ~(fsh ())) + ((signed char) (3 + fi ()))); printf("39 %lld %s\n", (long long)v, tr); }
}
static void r40(void) {
  { reset(); guc |= idl (((gus | 2) | (qul (), fi ()))); printf("40 %lld %s\n", (long long)guc, tr); }
  { reset(); int v = ((fsc () - ai[1]) ^ ~(qsc ())); printf("41 %lld %s\n", (long long)v, tr); }
  { reset(); gus ^= ((fb () << (qb () & 3)) | (qi (), fus ())); printf("42 %lld %s\n", (long long)gus, tr); }
  { reset(); long long v = (gu = (~((fb (), gul)) ^ idsc (-(ful ())))); printf("43 %lld %lld %s\n", v, (long long)gu, tr); }
  { reset(); unsigned short v = ((gul + gu) + (fl () - gu)); printf("44 %lld %s\n", (long long)v, tr); }
  { reset(); B.w *= ((qsh () ? (fi () ? 7 : fsh ()) : (gl * fi ())) <= ((fsh (), fl ()) + (qb () & gl))); printf("45 %lld %s\n", (long long)B.w, tr); }
  { reset(); unsigned long v = ((~(qsh ()) ^ (fl (), qsh ())) - idsc ((*psc ^ B.s))); printf("46 %lld %s\n", (long long)v, tr); }
  { reset(); unsigned short v = (((unsigned) idu (guc)) & ((5 * fi ()) - (qus () - fuc ()))); printf("47 %lld %s\n", (long long)v, tr); }
  { reset(); short v = (((1 + gb) - (7 & qb ())) * ((unsigned long) (fi (), fl ()))); printf("48 %lld %s\n", (long long)v, tr); }
  { reset(); long v = ((((unsigned) gsh) - (1 & 7)) - -((qi (), fus ()))); printf("49 %lld %s\n", (long long)v, tr); }
  { reset(); unsigned short v = ((2 ? (quc () - fsh ()) : -(3)) + ((fl (), *psc) - (fu () - fb ()))); printf("50 %lld %s\n", (long long)v, tr); }
  { reset(); unsigned char v = (~(fsc ()) - (fb () - qsc ())); printf("51 %lld %s\n", (long long)v, tr); }
  { reset(); B.m -= ((fsc () * gus) & (fl (), gus)); printf("52 %lld %s\n", (long long)B.m, tr); }
  { reset(); unsigned long v = idsc ((~(qi ()) - (3 * gb))); printf("53 %lld %s\n", (long long)v, tr); }
  { reset(); long long v = (B.s = (((fb () - 2) + (ful (), 1)) - ((gi * qul ()) + ((short) gul)))); printf("54 %lld %lld %s\n", v, (long long)B.s, tr); }
  { reset(); B.n += (((gi != fl ()) + idus (qsc ())) * (ql (), (qi () ^ guc))); printf("55 %lld %s\n", (long long)B.n, tr); }
  { reset(); long long v = (gu = (((short) fsh ()) * (fuc (), 5))); printf("56 %lld %lld %s\n", v, (long long)gu, tr); }
  { reset(); unsigned short v = -((~(gsh) | ~(ful ()))); printf("57 %lld %s\n", (long long)v, tr); }
  { reset(); unsigned long v = ((quc () ? (fl () << (fuc () & 3)) : ((short) 5)) | (fus (), ((unsigned long) 3))); printf("58 %lld %s\n", (long long)v, tr); }
  { reset(); long long v = (B.f = ((-(*psh) - (qsc () ? 3 : B.c)) ^ (fsc (), ((signed char) ful ())))); printf("59 %lld %lld %s\n", v, (long long)B.f, tr); }
}
static void r60(void) {
  { reset(); unsigned v = (-(((unsigned char) fu ())) & ((qi (), *psc) | idu (1))); printf("60 %lld %s\n", (long long)v, tr); }
  { reset(); unsigned long v = (-(qul ()) + (quc (), fsh ())); printf("61 %lld %s\n", (long long)v, tr); }
  { reset(); unsigned long v = (~((gus - 5)) != ((fu () + gb) - (fl (), fus ()))); printf("62 %lld %s\n", (long long)v, tr); }
  { reset(); unsigned short v = -((fl () - fu ())); printf("63 %lld %s\n", (long long)v, tr); }
  { reset(); unsigned long v = -((fu () - fus ())); printf("64 %lld %s\n", (long long)v, tr); }
  { reset(); long long v = (gi = (-(gsc) - (fu (), qus ()))); printf("65 %lld %lld %s\n", v, (long long)gi, tr); }
  { reset(); gi += (((ful () + 7) | (ful () ? fus () : fu ())) + (fuc (), (B.s - gu))); printf("66 %lld %s\n", (long long)gi, tr); }
  { reset(); long long v = (gsc = (~((B.w ^ guc)) ^ ((*pu - qu ()) * (fb (), gsh)))); printf("67 %lld %lld %s\n", v, (long long)gsc, tr); }
  { reset(); unsigned short v = (((3 - 3) + (aul[1] - qsc ())) - (((long) qu ()) + -(guc))); printf("68 %lld %s\n", (long long)v, tr); }
  { reset(); signed char v = ((ql () - fi ()) & (fu (), guc)); printf("69 %lld %s\n", (long long)v, tr); }
  { reset(); unsigned long v = (~(guc) ^ (fi (), fi ())); printf("70 %lld %s\n", (long long)v, tr); }
  { reset(); unsigned short v = (-(idi (fb ())) + ((1 | qi ()) + ((long) *pl))); printf("71 %lld %s\n", (long long)v, tr); }
  { reset(); B.f *= (fu (), ((fu (), qul ()) + (fl (), ash[1]))); printf("72 %lld %s\n", (long long)B.f, tr); }
  { reset(); unsigned char v = (((gu + B.f) - (fus (), 7)) + ((2 << (5 & 3)) + (B.c == B.f))); printf("73 %lld %s\n", (long long)v, tr); }
  { reset(); unsigned v = ((fi () - B.m) ^ (ql (), 5)); printf("74 %lld %s\n", (long long)v, tr); }
  { reset(); *psh *= ((fu (), (gsc != 1)) + ((guc ^ gb) * (qu (), qsc ()))); printf("75 %lld %s\n", (long long)*psh, tr); }
  { reset(); unsigned short v = (((signed char) (guc + 1)) | ((gb + ash[1]) * (fsh (), fl ()))); printf("76 %lld %s\n", (long long)v, tr); }
  { reset(); unsigned v = (fuc (), ((qsh (), gsh) != (ful (), gus))); printf("77 %lld %s\n", (long long)v, tr); }
  { reset(); gul &= (((1 - fl ()) ^ (fi (), fus ())) | ((fu () ? gsc : fsc ()) << (gul & 3))); printf("78 %lld %s\n", (long long)gul, tr); }
  { reset(); long long v = (gsc = ((fsc (), (*pul - fsh ())) ^ (-(2) * (ful (), gsh)))); printf("79 %lld %lld %s\n", v, (long long)gsc, tr); }
}
static void r80(void) {
  { reset(); long long v = (guc = (((fsh () << (fsh () & 3)) | (fsc (), 1)) - ((qu (), fsh ()) ^ (*pul < fsh ())))); printf("80 %lld %lld %s\n", v, (long long)guc, tr); }
  { reset(); unsigned v = ((fl (), fsh ()) - (quc (), 7)); printf("81 %lld %s\n", (long long)v, tr); }
  { reset(); guc *= ((-(gu) - (gl ^ gb)) - (ql (), (fi (), gul))); printf("82 %lld %s\n", (long long)guc, tr); }
  { reset(); gsh *= (-((aul[1] ? *pi : qul ())) & ((fu (), auc[1]) | -(fl ()))); printf("83 %lld %s\n", (long long)gsh, tr); }
  { reset(); unsigned char v = (fl (), (~(ql ()) + (qi (), gl))); printf("84 %lld %s\n", (long long)v, tr); }
  { reset(); unsigned char v = (ql (), (idsc (ful ()) + (fus (), B.w))); printf("85 %lld %s\n", (long long)v, tr); }
  { reset(); unsigned v = ((fus (), (5 + fb ())) + (quc (), ((signed char) ql ()))); printf("86 %lld %s\n", (long long)v, tr); }
  { reset(); *pl &= (-((fb (), qsh ())) + ((fsc (), gsh) * (fb () + qsc ()))); printf("87 %lld %s\n", (long long)*pl, tr); }
  { reset(); long long v = (gl = (~((fuc (), gu)) ^ ((fsc () - fuc ()) & (fl (), fsc ())))); printf("88 %lld %lld %s\n", v, (long long)gl, tr); }
  { reset(); unsigned v = (idu (fl ()) <= (fu (), gsc)); printf("89 %lld %s\n", (long long)v, tr); }
  { reset(); unsigned char v = (((fb () + fuc ()) - (fuc (), fu ())) + ((qi () << (1 & 3)) | ((long) ql ()))); printf("90 %lld %s\n", (long long)v, tr); }
  { reset(); guc *= (-((fi () + 7)) | ~((fl (), ql ()))); printf("91 %lld %s\n", (long long)guc, tr); }
  { reset(); B.s -= ((7 ? qul () : B.s) & (fsh (), B.n)); printf("92 %lld %s\n", (long long)B.s, tr); }
  { reset(); gul &= ((((unsigned long) fuc ()) - (fl (), 7)) != -((qus () < 3))); printf("93 %lld %s\n", (long long)gul, tr); }
  { reset(); long long v = (au[1] = ((((unsigned short) fu ()) * (7 | fsh ())) * (fu (), (fus () - gu)))); printf("94 %lld %lld %s\n", v, (long long)au[1], tr); }
  { reset(); gb ^= ((qb (), (fus () == fsc ())) + (fb (), (gsh + ql ()))); printf("95 %lld %s\n", (long long)gb, tr); }
  { reset(); long long v = (gl = (((guc - gsh) + (fi () & fuc ())) & ~((fuc (), fb ())))); printf("96 %lld %lld %s\n", v, (long long)gl, tr); }
  { reset(); long long v = (gsh = ((-(fi ()) | (ful () - gl)) & (-(7) < (ful (), aus[1])))); printf("97 %lld %lld %s\n", v, (long long)gsh, tr); }
  { reset(); unsigned short v = ((ful () - qi ()) * (ful (), fsh ())); printf("98 %lld %s\n", (long long)v, tr); }
  { reset(); unsigned v = ((B.c ^ 5) | (fi (), 1)); printf("99 %lld %s\n", (long long)v, tr); }
}
static void r100(void) {
  { reset(); unsigned v = (~((fus () + fus ())) + ((fl () | 2) + (5 | 7))); printf("100 %lld %s\n", (long long)v, tr); }
  { reset(); unsigned long v = ~(((fus () ^ B.n) & (fuc (), ai[1]))); printf("101 %lld %s\n", (long long)v, tr); }
  { reset(); signed char v = ((ful () - gsc) | (fsc (), gul)); printf("102 %lld %s\n", (long long)v, tr); }
  { reset(); long long v = (al[1] = (-(gu) + (fi () * gsh))); printf("103 %lld %lld %s\n", v, (long long)al[1], tr); }
  { reset(); long long v = (gl = ((fu (), (2 - fb ())) + ((short) (fus (), fi ())))); printf("104 %lld %lld %s\n", v, (long long)gl, tr); }
  { reset(); signed char v = (((3 <= qsh ()) - (fb (), ful ())) - ((3 | gus) << (fi () & 3))); printf("105 %lld %s\n", (long long)v, tr); }
  { reset(); signed char v = ((5 ? gu : qsc ()) | (au[1] | fb ())); printf("106 %lld %s\n", (long long)v, tr); }
  { reset(); B.m &= -((fl () - B.w)); printf("107 %lld %s\n", (long long)B.m, tr); }
  { reset(); signed char v = ((unsigned) ((7 ^ fsh ()) ^ ~(B.s))); printf("108 %lld %s\n", (long long)v, tr); }
  { reset(); gu ^= (((qsh (), fsc ()) | (guc & qul ())) == (ql (), ((long) quc ()))); printf("109 %lld %s\n", (long long)gu, tr); }
  { reset(); long long v = (gu = (fsc () + gul)); printf("110 %lld %lld %s\n", v, (long long)gu, tr); }
  { reset(); long long v = (*pul = (fsh () + qsh ())); printf("111 %lld %lld %s\n", v, (long long)*pul, tr); }
  { reset(); unsigned char v = (gsc + qul ()); printf("112 %lld %s\n", (long long)v, tr); }
  { reset(); gl += (((fsh () + gul) + fi ()) + gul); printf("113 %lld %s\n", (long long)gl, tr); }
  { reset(); gu -= (gl ^ fl ()); printf("114 %lld %s\n", (long long)gu, tr); }
  { reset(); short v = (gl * fi ()); printf("115 %lld %s\n", (long long)v, tr); }
  { reset(); unsigned short v = (ql () ^ asc[1]); printf("116 %lld %s\n", (long long)v, tr); }
  { reset(); unsigned char v = (qul () * gsh); printf("117 %lld %s\n", (long long)v, tr); }
  { reset(); gus |= (fuc () - gsh); printf("118 %lld %s\n", (long long)gus, tr); }
  { reset(); unsigned short v = (quc () * fus ()); printf("119 %lld %s\n", (long long)v, tr); }
}
static void r120(void) {
  { reset(); long v = (qsh () +   aus[1]); printf("120 %lld %s\n", (long long)v, tr); }
  { reset(); signed char v = ((fuc () + gsh) + 1); printf("121 %lld %s\n", (long long)v, tr); }
  { reset(); unsigned v = (gl - ((gsc * fsh ()) * gl)); printf("122 %lld %s\n", (long long)v, tr); }
  { reset(); unsigned short v = ((gu + 4) + fi ()); printf("123 %lld %s\n", (long long)v, tr); }
  { reset(); int v = (((((((gsh & ((gsh ^ gsh)))) ^ gl)) + fuc ()) + 1518500249) + fb ()); printf("124 %lld %s\n", (long long)v, tr); }
  { reset(); signed char v = ((guc -   1) + fu ()); printf("125 %lld %s\n", (long long)v, tr); }
  { reset(); unsigned short v = ((gsh -   1) + fu ()); printf("126 %lld %s\n", (long long)v, tr); }
  { reset(); int v = ((((((gsh ^ gu) ^ gsh)) + fb ()) +   1859775393) + fi ()); printf("127 %lld %s\n", (long long)v, tr); }
  { reset(); unsigned char v = (gsh + (((gsc - gsc)) * ful ())); printf("128 %lld %s\n", (long long)v, tr); }
  { reset(); gsc *= (((gsh * ((2 * (fi ())))) + gsc) + 1); printf("129 %lld %s\n", (long long)gsc, tr); }
}
static void r130(void) {
  { reset(); auc[1] += (((fu (), 2) | (gsc ? ful () : 7)) + ((5 + qus ()) < -(1))); printf("130 %lld %s\n", (long long)auc[1], tr); }
  { reset(); long long v = (guc = (-((gi - fl ())) ^ ~((B.f + gu)))); printf("131 %lld %lld %s\n", v, (long long)guc, tr); }
  { reset(); long long v = (gul = (((unsigned short) (3 ? gsh : fuc ())) ^ ((unsigned short) (fu () - 3)))); printf("132 %lld %lld %s\n", v, (long long)gul, tr); }
  { reset(); int v = (-((fi () ? 7 : gl)) + ((fu (), aul[1]) ^ (*pus <= fu ()))); printf("133 %lld %s\n", (long long)v, tr); }
  { reset(); long long v = (gu = (((fb () == fb ()) | ((unsigned char) 3)) ^ ((qi () - qi ()) - (fsh (), gb)))); printf("134 %lld %lld %s\n", v, (long long)gu, tr); }
  { reset(); int v = ((fl (), -(ql ())) * ((ful () << (qb () & 3)) - (quc (), gl))); printf("135 %lld %s\n", (long long)v, tr); }
  { reset(); long long v = (int) (((gi + fl ()) ^ 3) << 1); printf("136 %lld %s\n", v, tr); }
  { reset(); long long v = ((fu () | 3) & 1) + gu; printf("137 %lld %s\n", v, tr); }
  { reset(); long long v = ((fuc () | 255) + gi) - (fsh (), 1); printf("138 %lld %s\n", v, tr); }
  { reset(); long long v = (-gu * -(fu () + 0u)) + gu; printf("139 %lld %s\n", v, tr); }
  { reset(); long long v = -(fu ()) * -gu; printf("140 %lld %s\n", v, tr); }
  { reset(); long long v = gi & -(fi () == 5); printf("141 %lld %s\n", v, tr); }
  { reset(); long long v = gi - (gi & fi ()); printf("142 %lld %s\n", v, tr); }
  { reset(); long long v = (B.c = ((((unsigned char) B.n) + (fu () << (2 & 3))) + (((short) qb ()) | ((long) 7)))); printf("143 %lld %lld %s\n", v, (long long)B.c, tr); }
  { reset(); long long v = (idu (gu + 1 + fu ()), 3) + 1; printf("144 %lld %s\n", v, tr); }
  { reset(); long long v = 5 + (idu (gu + 1 + fu ()), idu (gu + 2 + fu ()), gu); printf("145 %lld %s\n", v, tr); }
  { reset(); long long v = fi () - (fb () | 1); printf("146 %lld %s\n", v, tr); }
  { reset(); long long v = fi () - (fb () | 7); printf("147 %lld %s\n", v, tr); }
  { reset(); long long v = fi () - ((fuc () & 3) & 4); printf("148 %lld %s\n", v, tr); }
  { reset(); auto v = B.w + 1 + fi (); printf("149 %lld %s\n", (long long)v, tr); }
  { reset(); long long t = 0; for (auto v = fl () - (B.f - 1 - fi ()); v < 30; v += 9) t += v; printf("150 %lld %s\n", t, tr); }
}
int main(void) {
  r0();
  r20();
  r40();
  r60();
  r80();
  r100();
  r120();
  r130();
  return 0;
}
