/* ci-run verdict: exit 0. Expressions of floating, complex and pointer operands gcc rewrites before it orders them (c-order-rest-1224,
   doc/c/SPEC.md §13.3): rows of test/core/diff/order_rest.py kept as text, most of them read otherwise by the rule of one operation alone.
   gcc 15.2's lines, -O0 and -O2 alike. */
#include <stdio.h>
static int mem[999], *hP, *fQ(void);
static double gd; static double fd(void);
static float gf; static float ff(void);
static long double gL; static long double fL(void);
static int * gP; static int * fP(void);
static _Complex double gz; static _Complex double fz(void);
static _Complex float gzf; static _Complex float fzf(void);
static _Complex int gzi; static _Complex int fzi(void);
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
 gd = v; gf = v + 1; gL = v + 2;
 gP = mem + v; hP = mem + v + 1;
 gz = v + 2.0i; gzf = v + 1.0fi; gzi = v + 1i; gd = v; gf = v + 1;
  B.f = B.n = B.m = B.w = B.c = B.s = v;
}
static int say(long long x) { tr[tn++] = (char)(65 + (x & 15)); tr[tn] = 0; return 1; }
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
static double fd(void) { bump('d'); return (tick & 3); }
static float ff(void) { bump('f'); return (tick & 3); }
static long double fL(void) { bump('L'); return (tick & 3); }
static int * fP(void) { bump('P'); return mem + (tick & 3); }
static _Complex double fz(void) { bump('z'); return (tick & 3); }
static _Complex float fzf(void) { bump('z'); return (tick & 3); }
static _Complex int fzi(void) { bump('z'); return (tick & 3); }
static int *fQ(void) { bump('Q'); return mem + 7; }
static void r0(void) {
  { reset(); _Complex int v = -((fzi () * fzi ())); printf("1 %.9g %.9g %s\n", (double)__real__ v, (double)__imag__ v, tr); }
  { reset(); double v = __real__ ((((gz + gzf) - (fb (), gzf)) + (say (2 + gsh), (fz () - fz ())))) * gd; printf("2 %.9g %s\n", v, tr); }
  { reset(); _Complex double v = ((-fd () - gz) + (gz * fzf ())); printf("3 %.9g %.9g %s\n", (double)__real__ v, (double)__imag__ v, tr); }
}
static void r20(void) {
  { reset(); _Complex double v = (-fd () + -(fzf ())); printf("4 %.9g %.9g %s\n", (double)__real__ v, (double)__imag__ v, tr); }
  { reset(); _Complex double v = ((gz + fz ()) + (qsc (), gz)); printf("5 %.9g %.9g %s\n", (double)__real__ v, (double)__imag__ v, tr); }
  { reset(); long v = (((fP () + (fb (), gl)) - (gsh + gl)) + (say (fi () + fu ()), fi ())) - mem; printf("6 %.9g %s\n", (double)v, tr); }
  { reset(); long v = ((&gP[gl]) + (int) (((&gP[gi]) + (int) (gP - gP)) - (&fP ()[1]))) - mem; printf("7 %.9g %s\n", (double)v, tr); }
  { reset(); long v = (((2 + (&gP[gi])) + (fi () - gi)) - (hP + (int) (fP () - (&gP[gi])))) + gi; printf("8 %.9g %s\n", (double)v, tr); }
  { reset(); long v = (((&gP[gi]) + (fuc (), fsh ())) - fQ ()) + fsh (); printf("9 %.9g %s\n", (double)v, tr); }
}
static void r40(void) {
  { reset(); double v = ((fL () * gL) * (say (fu () + gu), fd ())); printf("10 %.9g %s\n", (double)v, tr); }
  { reset(); long v = (((fQ () + gu) + (int) ((hP + (gsh + fi ())) - (fQ () + (int) (mem - mem)))) + (int) (((fb (), gP) + (fb (), 2)) - ((gP - (2 - fl ())) + (int) ((fP () - fi ()) - (fQ () + (fus (), gl)))))) - mem; printf("11 %.9g %s\n", (double)v, tr); }
  { reset(); long v = ((fP () + (fl () + fsh ())) + (fuc (), gu)) == (fP () + fl ()); printf("12 %.9g %s\n", (double)v, tr); }
  { reset(); long v = ((fP () + (fsc (), fu ())) + (fsh () * 3)) - mem; printf("13 %.9g %s\n", (double)v, tr); }
}
static void r60(void) {
  { reset(); _Complex double v = (((say (fi () + fl ()), fz ()) + (fz () - fz ())) + (-(gz) * (fuc (), gzf))); printf("14 %.9g %.9g %s\n", (double)__real__ v, (double)__imag__ v, tr); }
  { reset(); float v = ((gd - fsh ()) - (fu () ? gd : gd)); printf("15 %.9g %s\n", (double)v, tr); }
  { reset(); float v = ((gl ? fd () : 0.0) + (qi (), gd)); printf("16 %.9g %s\n", (double)v, tr); }
  { reset(); long v = (((gu ? (mem - (gl * fl ())) : (gP + fsh ())) - (int) (((gP - gsh) + (say (fu () + 2), fl ())) - ((gP - (say (1 + gl), fl ())) + (say (gu + gu), fi ())))) - (ful (), (mem - fu ()))) + gl; printf("17 %.9g %s\n", (double)v, tr); }
  { reset(); long v = (&((hP - fsh ()) + gu)[3]) < (((&gP[gi]) - (int) (mem - fP ())) + (fi () + gl)); printf("18 %.9g %s\n", (double)v, tr); }
  { reset(); long v = (fP () + (say (fl () + fi ()), gl)) == fP (); printf("19 %.9g %s\n", (double)v, tr); }
}
static void r80(void) {
  { reset(); long v = ((gl ? fQ () : fP ()) + (int) ((qi (), fP ()) - (fP () - (gl - gi)))) - mem; printf("20 %.9g %s\n", (double)v, tr); }
  { reset(); long v = (say (fi () + gl), ((&gP[gi]) + (fsc (), fsh ()))) - mem; printf("21 %.9g %s\n", (double)v, tr); }
  { reset(); long v = ((fQ () + (int) (mem - fP ())) + 3) != (hP + (fuc (), gl)); printf("22 %.9g %s\n", (double)v, tr); }
  { reset(); long v = (((gP + fu ()) + (fsc (), gl)) - (say (gu + gl), fu ())) != ((gP + (fb (), 1)) + (fi () + fsh ())); printf("23 %.9g %s\n", (double)v, tr); }
  { reset(); long v = ((say (gi + gl), ((&gP[gi]) + (fl (), 3))) - (say (gsh + 1), fi ())) - mem; printf("24 %.9g %s\n", (double)v, tr); }
}
static void r100(void) {
  { reset(); long v = (((gP + (fl () - gi)) + (fsh (), gl)) - gi) - mem; printf("25 %.9g %s\n", (double)v, tr); }
  { reset(); long v = (&((&fP ()[2]) + (fuc (), gl))[fu ()]) != (((&gP[gi]) + (fuc (), fu ())) - (fi () * 1)); printf("26 %.9g %s\n", (double)v, tr); }
  { reset(); long v = ((fl (), (fQ () + (gl + gsh))) - (fP () + gu)) + gu; printf("27 %.9g %s\n", (double)v, tr); }
  { reset(); long v = ((((gP + gsh) + gu) - (3 * gl)) - (say (gl + fu ()), (hP + (say (gu + fi ()), fl ())))) + 2; printf("28 %.9g %s\n", (double)v, tr); }
  { reset(); long v = ((qsh (), gP) + (int) ((fP () + (fsh () * fsh ())) - (fuc (), gP))) - mem; printf("29 %.9g %s\n", (double)v, tr); }
}
static void r120(void) {
  { reset(); long v = ((((say (gu + gu), fP ()) + (gl - fi ())) + gsh) - ((fP () + (say (fu () + 2), gu)) - (say (fl () + 3), 3))) + fl (); printf("30 %.9g %s\n", (double)v, tr); }
  { reset(); _Complex int v = (gi + -((say (fl () + gu), fzi ()))); printf("31 %.9g %.9g %s\n", (double)__real__ v, (double)__imag__ v, tr); }
  { reset(); long v = ((say (fi () + fl ()), fQ ()) + (int) (((&gP[gi]) - (fi (), gi)) - (hP + fi ()))) - mem; printf("32 %.9g %s\n", (double)v, tr); }
  { reset(); long v = (gP + (fsc (), 2)) >= hP; printf("33 %.9g %s\n", (double)v, tr); }
  { reset(); long v = ((gsh ? (gP + (qsh (), fl ())) : (fP () - fi ())) + (ful (), 1)) == ((mem + (fi () * fl ())) - fsh ()); printf("34 %.9g %s\n", (double)v, tr); }
}
static void r140(void) {
  { reset(); long v = (((&gP[gi]) + (fsh (), fsh ())) - fl ()) < (gP + fi ()); printf("35 %.9g %s\n", (double)v, tr); }
  { reset(); _Complex double v = (((fz () - -fd ()) + fd ()) + (-fd () * (fz () - gz))); printf("36 %.9g %.9g %s\n", (double)__real__ v, (double)__imag__ v, tr); }
  { reset(); long v = ((((&gP[gi]) - (int) (fQ () - hP)) + (qb (), gl)) - (int) ((2 + (qu (), fP ())) - ((say (gi + fu ()), gP) + (2 + gi)))) - mem; printf("37 %.9g %s\n", (double)v, tr); }
  { reset(); long v = ((gP + gl) - (qus (), fu ())) - mem; printf("38 %.9g %s\n", (double)v, tr); }
}
static void r160(void) {
  { reset(); long v = (fuc (), ((fi (), gP) - (int) ((fQ () - (qb (), gu)) - (gl ? mem : (&gP[gi]))))) - mem; printf("39 %.9g %s\n", (double)v, tr); }
  { reset(); long v = (fP () + (say (gi + 1), gu)) - mem; printf("40 %.9g %s\n", (double)v, tr); }
  { reset(); int v = (((int) (gu * -1.0)) * ((fsc (), fd ()) - (fd () - 0.0))); printf("41 %.9g %s\n", (double)v, tr); }
  { reset(); double v = ((say (gi + fu ()), fL ()) + (fsh () ? gl : fi ())); printf("42 %.9g %s\n", (double)v, tr); }
  { reset(); double v = __real__ ((((fz () + gz) - (ff () + gz)) - (-(fz ()) + -(fz ())))) * fd (); printf("43 %.9g %s\n", v, tr); }
}
static void r180(void) {
  { reset(); _Complex double v = (fi (), (-(fz ()) + (fd () + fz ()))); printf("44 %.9g %.9g %s\n", (double)__real__ v, (double)__imag__ v, tr); }
  { reset(); long v = ((fu (), (fQ () - (int) ((&gP[gi]) - mem))) - (say (fsh () + gu), 2)) - mem; printf("45 %.9g %s\n", (double)v, tr); }
  { reset(); long v = ((((qi (), (&gP[gi])) + (fb (), gi)) + (say (gl + gsh), gsh)) - ((fQ () - gi) + (int) ((mem + (int) (fP () - gP)) - (mem + (say (1 + fi ()), 1))))) + gu; printf("46 %.9g %s\n", (double)v, tr); }
  { reset(); long v = ((gP + (ful (), fu ())) - fP ()) + 2; printf("47 %.9g %s\n", (double)v, tr); }
}
static void r200(void) {
  { reset(); double v = __real__ ((say (gu + gu), (-fd () + fz ()))) * fi (); printf("48 %.9g %s\n", v, tr); }
  { reset(); float v = ((say (fi () + fsh ()), (gsh ? fd () : 2.0)) - ((2.0 > gd) * (fsc (), fd ()))); printf("49 %.9g %s\n", (double)v, tr); }
  { reset(); double v = __real__ ((-(fz ()) + (fz () + fd ()))) - gi; printf("50 %.9g %s\n", v, tr); }
  { reset(); _Complex double v = (-gd - (-fd () + fz ())); printf("51 %.9g %.9g %s\n", (double)__real__ v, (double)__imag__ v, tr); }
  { reset(); double v = ((ff () < 0.0) - -(gf)); printf("52 %.9g %s\n", (double)v, tr); }
  { reset(); long v = ((((&gP[gi]) + (fl () - gl)) + fu ()) + gsh) < ((fQ () - (say (fsh () + fu ()), gu)) - (gl + 1)); printf("53 %.9g %s\n", (double)v, tr); }
}
static void r220(void) {
  { reset(); double v = __real__ (((gz + gz) + (fd () + fz ()))) * gd; printf("54 %.9g %s\n", v, tr); }
  { reset(); long v = ((fQ () + (int) (gP - (&gP[gi]))) + gl) != (hP + (qsc (), gi)); printf("55 %.9g %s\n", (double)v, tr); }
  { reset(); long v = (((hP - gu) + (int) ((mem + 2) - (say (fu () + 1), fP ()))) + (int) (((fQ () - (1 - fi ())) - fsh ()) - ((gP + (say (gsh + fl ()), gi)) + fl ()))) < ((fP () + 2) - gsh); printf("56 %.9g %s\n", (double)v, tr); }
  { reset(); long v = ((fP () + (int) (hP - (&gP[gi]))) - (fb (), 3)) - mem; printf("57 %.9g %s\n", (double)v, tr); }
  { reset(); double v = (1 ? ((say (fi () + gl), gd) + (fd () - -1.0)) : ((gd < gd) * (1 + -1.0))); printf("58 %.9g %s\n", (double)v, tr); }
}
static void r240(void) {
  { reset(); double v = (fl (), ((fd () + gd) + (qb (), fd ()))); printf("59 %.9g %s\n", (double)v, tr); }
  { reset(); _Complex double v = ((say (fu () + gi), gz) - (fuc (), fzf ())); printf("60 %.9g %.9g %s\n", (double)__real__ v, (double)__imag__ v, tr); }
  { reset(); long double v = (fsh () ? (((long double) fsh ()) * (fuc (), gd)) : (-(gf) + (gd * gf))); printf("61 %.9g %s\n", (double)v, tr); }
  { reset(); long v = ((&(fQ () - (int) (hP - fP ()))[fi ()]) + (int) (((say (gi + gsh), (&gP[gi])) + (fi () + gi)) - (fsh () ? (quc (), mem) : (say (fl () + fu ()), fP ())))) - mem; printf("62 %.9g %s\n", (double)v, tr); }
  { reset(); long v = ((fQ () + (say (gl + 2), gi)) + (1 + 1)) - mem; printf("63 %.9g %s\n", (double)v, tr); }
  { reset(); _Complex double v = (fz () + fz ()); printf("64 %.9g %.9g %s\n", (double)__real__ v, (double)__imag__ v, tr); }
  { reset(); double v = __real__ (((ff () * gz) - (gd - fz ()))) - gd; printf("65 %.9g %s\n", v, tr); }
  { reset(); long v = ((gl ? (gP + (say (1 + gu), fi ())) : (2 ? (&gP[gi]) : mem)) + (int) ((3 + (2 ? fQ () : fP ())) - ((fi () ? gP : (&gP[gi])) - (qu (), fu ())))) == ((mem + (say (fsh () + fl ()), fi ())) + gi); printf("66 %.9g %s\n", (double)v, tr); }
  { reset(); long v = ((((hP + gi) + gi) + fi ()) - (((&gP[gi]) + (fi () + fl ())) + (int) ((hP + (fsh (), fsh ())) - (hP - fi ())))) + 2; printf("67 %.9g %s\n", (double)v, tr); }
}
static void r260(void) {
  { reset(); double v = -((-(fd ()) + (gd < fL ()))); printf("68 %.9g %s\n", (double)v, tr); }
  { reset(); long v = (((&gP[gi]) + fsh ()) - 2) == (fuc (), fP ()); printf("69 %.9g %s\n", (double)v, tr); }
  { reset(); _Complex double v = -(((gz * gzf) + (say (fsh () + 2), fz ()))); printf("70 %.9g %.9g %s\n", (double)__real__ v, (double)__imag__ v, tr); }
}
static void r280(void) {
  { reset(); _Complex double v = (-(fz ()) + (gzf + fd ())); printf("71 %.9g %.9g %s\n", (double)__real__ v, (double)__imag__ v, tr); }
  { reset(); long v = (say (fu () + gi), ((fsh (), fQ ()) + (int) ((gP + (fsh (), 3)) - (gsh ? fP () : fP ())))) >= ((gP - (fus (), 3)) - (fb (), 2)); printf("72 %.9g %s\n", (double)v, tr); }
  { reset(); double v = ((gd != 0.0) - (fu () * gf)); printf("73 %.9g %s\n", (double)v, tr); }
  { reset(); long v = (fP () + (fus (), 2)) - mem; printf("74 %.9g %s\n", (double)v, tr); }
  { reset(); _Complex int v = ((-(gzi) + (fzi () + fzi ())) + (fi () - (fzi () + -fi ()))); printf("75 %.9g %.9g %s\n", (double)__real__ v, (double)__imag__ v, tr); }
  { reset(); long double v = ((-(gL) + (gd * ff ())) - ((ff () + gd) - -(0.0))); printf("76 %.9g %s\n", (double)v, tr); }
  { reset(); double v = __real__ ((gzi + fi ())) + gi; printf("77 %.9g %s\n", v, tr); }
}
static void r300(void) {
  { reset(); long v = (3 ? (say (fi () + gl), fQ ()) : (fP () + (int) (mem - mem))) >= (mem + (fsc (), gsh)); printf("78 %.9g %s\n", (double)v, tr); }
  { reset(); long v = (((fi (), gP) - (int) ((fP () + (fl () * 1)) - (hP + (fuc (), fu ())))) - 3) < (((&gP[gi]) + (int) (fQ () - gP)) - (say (fu () + fu ()), fi ())); printf("79 %.9g %s\n", (double)v, tr); }
  { reset(); long v = (say (gu + fi ()), ((fQ () - (ful (), fi ())) + (fu (), fi ()))) != (((&gP[gi]) + (int) (fP () - fP ())) + (fl () * 2)); printf("80 %.9g %s\n", (double)v, tr); }
  { reset(); long v = ((fQ () + fu ()) + (int) ((gP - (int) (gP - gP)) - (qul (), fP ()))) >= (mem + (int) (gP - fP ())); printf("81 %.9g %s\n", (double)v, tr); }
  { reset(); long v = (gi + (fP () + (int) (gP - (&gP[gi])))) == (ful (), gP); printf("82 %.9g %s\n", (double)v, tr); }
  { reset(); long v = ((((gP - (fsc (), 2)) + (2 + gsh)) - gu) - ((fi () ? fQ () : (&gP[gi])) + (int) (((&gP[gi]) + fi ()) - (mem + (1 + fsh ()))))) + gsh; printf("83 %.9g %s\n", (double)v, tr); }
  { reset(); int v = (-(fL ()) * (fb (), gd)); printf("84 %.9g %s\n", (double)v, tr); }
}
static void r320(void) {
  { reset(); double v = (((fd () - fd ()) * ((double) 0.5)) / (qb (), (gd + gL))); printf("85 %.9g %s\n", (double)v, tr); }
  { reset(); double v = __real__ ((fi (), fzf ())) + gi; printf("86 %.9g %s\n", v, tr); }
  { reset(); float v = (-((ff () * fd ())) * ((fd () + gL) / (say (fsh () + fu ()), fL ()))); printf("87 %.9g %s\n", (double)v, tr); }
  { reset(); long v = ((&fQ ()[gsh]) + (fl (), gl)) - mem; printf("88 %.9g %s\n", (double)v, tr); }
}
static void r340(void) {
  { reset(); long v = ((((gP + fi ()) + (int) ((fP () + (ful (), fl ())) - (fuc (), fQ ()))) + gi) - ((fi () + hP) + (say (3 + 3), fsh ()))) + gi; printf("89 %.9g %s\n", (double)v, tr); }
  { reset(); long v = ((qul (), gP) + (int) (((&gP[gi]) - (gi + fi ())) - (fP () - (int) (mem - fQ ())))) - mem; printf("90 %.9g %s\n", (double)v, tr); }
  { reset(); double v = __real__ ((-(fz ()) + (gz - -gd))) - gi; printf("91 %.9g %s\n", v, tr); }
  { reset(); _Complex double v = (-((gz + ff ())) - ((fzf () + fz ()) + (say (3 + fi ()), fz ()))); printf("92 %.9g %.9g %s\n", (double)__real__ v, (double)__imag__ v, tr); }
}
static void r360(void) {
  { reset(); long v = (&mem[fl ()]) - mem; printf("93 %.9g %s\n", (double)v, tr); }
  { reset(); long v = ((fi () + ((&gP[gi]) + (int) (fP () - fP ()))) - (mem - (fuc (), gu))) + fsh (); printf("94 %.9g %s\n", (double)v, tr); }
  { reset(); long v = (((gP + (fsh () * fl ())) + 3) + (int) (((fP () - (int) (fP () - hP)) + 3) - ((gi + (&gP[gi])) - (quc (), gi)))) != ((say (fsh () + gsh), fP ()) + (int) ((fQ () + (int) (gP - hP)) - (hP - gl))); printf("95 %.9g %s\n", (double)v, tr); }
  { reset(); long v = (fl () ? (fQ () + (fsc (), 1)) : (fP () + 2)) - mem; printf("96 %.9g %s\n", (double)v, tr); }
  { reset(); long v = ((fP () + (say (gl + fi ()), fi ())) + (say (fsh () + fu ()), 1)) - mem; printf("97 %.9g %s\n", (double)v, tr); }
}
static void r380(void) {
  { reset(); _Complex int v = ((-(fzi ()) + (say (fu () + fsh ()), fzi ())) - ((fzi () + fzi ()) - (say (gi + 1), gzi))); printf("98 %.9g %.9g %s\n", (double)__real__ v, (double)__imag__ v, tr); }
  { reset(); long v = ((fQ () + (int) (mem - (&gP[gi]))) + (quc (), fsh ())) - mem; printf("99 %.9g %s\n", (double)v, tr); }
  { reset(); long v = ((((&gP[gi]) + (gi + fi ())) - (say (fu () + fu ()), gsh)) + (int) ((1 ? (fb (), fP ()) : (&gP[fl ()])) - ((qi (), fP ()) + (fb (), 3)))) - mem; printf("100 %.9g %s\n", (double)v, tr); }
  { reset(); _Complex double v = (ff () + fzf ()); printf("101 %.9g %.9g %s\n", (double)__real__ v, (double)__imag__ v, tr); }
}
static void r400(void) {
  { reset(); _Complex double v = ((-fd () - fz ()) - (fus (), gzf)); printf("102 %.9g %.9g %s\n", (double)__real__ v, (double)__imag__ v, tr); }
  { reset(); float v = ((fd () * 0.0) > (fb (), gsh)); printf("103 %.9g %s\n", (double)v, tr); }
  { reset(); long v = ((((qsh (), fP ()) + 2) - (fl (), gsh)) - (say (gsh + fi ()), (fuc (), gP))) + fu (); printf("104 %.9g %s\n", (double)v, tr); }
  { reset(); double v = __real__ ((((gz + gd) + (gsh ? gz : gz)) - (fd () + (fz () + fzf ())))) + gi; printf("105 %.9g %s\n", v, tr); }
  { reset(); long v = ((gP + gl) + (int) ((fP () - gi) - (gP + fl ()))) >= (say (fi () + fu ()), fP ()); printf("106 %.9g %s\n", (double)v, tr); }
}
static void r420(void) {
  { reset(); long v = (((mem + (fsc (), gl)) + (fi (), 1)) - (fQ () + fsh ())) + gu; printf("107 %.9g %s\n", (double)v, tr); }
  { reset(); long v = ((((fP () + (2 - 3)) - (int) ((hP + (int) (gP - hP)) - (fP () - gi))) + 3) - ((fus (), fQ ()) + fi ())) + fsh (); printf("108 %.9g %s\n", (double)v, tr); }
  { reset(); _Complex double v = (-fd () + (gzf + gz)); printf("109 %.9g %.9g %s\n", (double)__real__ v, (double)__imag__ v, tr); }
  { reset(); double v = __real__ ((((-fd () - fzf ()) + gd) - (fb (), (say (gi + gsh), gz)))) * gd; printf("110 %.9g %s\n", v, tr); }
  { reset(); long v = (say (fi () + 3), (fQ () - (say (1 + gl), fi ()))) == (&gP[3]); printf("111 %.9g %s\n", (double)v, tr); }
  { reset(); double v = (gi ? (say (3 + fl ()), ff ()) : (gL / -1.0)); printf("112 %.9g %s\n", (double)v, tr); }
}
static void r440(void) {
  { reset(); int v = (-((ful (), gd)) * (fsc (), (gf - ff ()))); printf("113 %.9g %s\n", (double)v, tr); }
  { reset(); long v = (((gP - fu ()) + fi ()) + (int) ((gsh ? (&gP[gi]) : (fsc (), gP)) - ((fQ () + fl ()) + gsh))) - mem; printf("114 %.9g %s\n", (double)v, tr); }
  { reset(); long v = ((((fP () - (fl () - 3)) + 2) + (fl (), fsh ())) - (&(hP - 1)[2])) + 2; printf("115 %.9g %s\n", (double)v, tr); }
  { reset(); double v = (((ff () / fd ()) - (gd * fd ())) - ((fb (), gL) + -(gd))); printf("116 %.9g %s\n", (double)v, tr); }
}
static void r460(void) {
  { reset(); long v = ((hP - (qsh (), 3)) + (fl () - gsh)) - mem; printf("117 %.9g %s\n", (double)v, tr); }
  { reset(); long v = (&(gP + (ful (), gi))[fi ()]) < (gP + (say (gl + fsh ()), 3)); printf("118 %.9g %s\n", (double)v, tr); }
  { reset(); long v = ((mem + (say (1 + fsh ()), gsh)) - (int) ((mem + (say (fi () + fi ()), gi)) - (fP () + (gl * gi)))) < (hP + (say (gl + fi ()), 1)); printf("119 %.9g %s\n", (double)v, tr); }
  { reset(); long v = (gu ? (fQ () - (int) (gP - fQ ())) : (gP + (int) (fP () - gP))) != (hP + (ql (), gi)); printf("120 %.9g %s\n", (double)v, tr); }
  { reset(); long v = ((say (fl () + gu), gP) - gP) + gi; printf("121 %.9g %s\n", (double)v, tr); }
  { reset(); long v = ((((gu + fP ()) + (fl () - 1)) - fu ()) - ((fQ () - (int) (fP () - (&gP[gi]))) - (int) ((fP () + gl) - (fQ () + 1)))) + gl; printf("122 %.9g %s\n", (double)v, tr); }
  { reset(); long v = (&(hP - (ql (), gl))[3]) - mem; printf("123 %.9g %s\n", (double)v, tr); }
}
static void r480(void) {
  { reset(); double v = __real__ (((fz () + gz) - (gz - gzf))) - gd; printf("124 %.9g %s\n", v, tr); }
  { reset(); long v = (((say (2 + 2), (&gP[gi])) + (int) (((&gP[gi]) + (fi () - fsh ())) - ((&gP[gi]) + (say (1 + gu), fsh ())))) + fi ()) - mem; printf("125 %.9g %s\n", (double)v, tr); }
  { reset(); long v = (((say (3 + 2), (&gP[gi])) + (int) ((qi (), gP) - (mem + (say (gi + fu ()), 1)))) + (fl () * 2)) == ((fsh () ? gP : mem) + gsh); printf("126 %.9g %s\n", (double)v, tr); }
  { reset(); long v = (((fP () + (qus (), fu ())) + gu) - gsh) - mem; printf("127 %.9g %s\n", (double)v, tr); }
  { reset(); long v = (&((gP + (fi () * gl)) + (fuc (), 2))[gsh]) == ((fP () + (fi () * 3)) + (qul (), fsh ())); printf("128 %.9g %s\n", (double)v, tr); }
  { reset(); double v = __real__ ((((fl (), gz) - (gzf * fd ())) * ((qu (), fz ()) + (gzf - gzf)))) + gi; printf("129 %.9g %s\n", v, tr); }
}
static void r500(void) {
  { reset(); long v = (say (fi () + gi), ((quc (), hP) + gi)) >= ((gP + fi ()) - (int) ((fl () ? gP : fP ()) - (say (fl () + fi ()), fP ()))); printf("130 %.9g %s\n", (double)v, tr); }
  { reset(); long v = ((fQ () + (fu (), fu ())) + gsh) - mem; printf("131 %.9g %s\n", (double)v, tr); }
  { reset(); long v = ((fP () + gu) - (int) ((&fP ()[2]) - (gP + (fi () * gi)))) >= (gP - (say (gsh + gsh), fl ())); printf("132 %.9g %s\n", (double)v, tr); }
  { reset(); long v = ((((fus (), gP) + (1 * 2)) + (int) ((((&gP[gi]) + (fi (), fsh ())) - (fsh () * fsh ())) - ((mem + gsh) + (fuc (), fu ())))) - (fus (), (gP + (int) (fP () - (&gP[gi]))))) + fi (); printf("133 %.9g %s\n", (double)v, tr); }
  { reset(); int v = (((2.0 * gf) / -(fd ())) * ((fi (), gu) * (fL () - gd))); printf("134 %.9g %s\n", (double)v, tr); }
  { reset(); long v = (((hP + (ful (), 2)) + (fl () * 1)) - (fQ () - fl ())) + fu (); printf("135 %.9g %s\n", (double)v, tr); }
  { reset(); float v = ((fsc (), gf) + (say (gu + gsh), fL ())); printf("136 %.9g %s\n", (double)v, tr); }
}
static void r520(void) {
  { reset(); long v = ((gP + (qus (), fl ())) + (say (fu () + 1), fi ())) < (fQ () + (say (gi + 1), fl ())); printf("137 %.9g %s\n", (double)v, tr); }
  { reset(); double v = __real__ (((fd () + gzf) + -(fz ()))) + gi; printf("138 %.9g %s\n", v, tr); }
}
static void r540(void) {
  { reset(); _Complex double v = (fzf () - fz ()); printf("139 %.9g %.9g %s\n", (double)__real__ v, (double)__imag__ v, tr); }
  { reset(); float v = ((fd () / 0.5) == (ful (), fd ())); printf("140 %.9g %s\n", (double)v, tr); }
  { reset(); float v = ((gsh ? gd : fd ()) * (fuc (), ff ())); printf("141 %.9g %s\n", (double)v, tr); }
}
static void r560(void) {
}
static void r580(void) {
  { reset(); double v = ((-(gf) + (fsh () - gd)) / ((fd () / fsh ()) * (0.0 * fd ()))); printf("142 %.9g %s\n", (double)v, tr); }
}
static void r600(void) {
  { reset(); _Complex double v = (fzf () - gz); printf("143 %.9g %.9g %s\n", (double)__real__ v, (double)__imag__ v, tr); }
}
static void r620(void) {
}
static void r640(void) {
  { reset(); double v = __real__ (-((fl (), fzi ()))) + fd (); printf("144 %.9g %s\n", v, tr); }
}
static void r660(void) {
}
static void r680(void) {
  { reset(); double v = (((say (gi + fl ()), fL ()) - (0.0 * 0.0)) + -((gl + fd ()))); printf("145 %.9g %s\n", (double)v, tr); }
}
static void r700(void) {
  { reset(); double v = (fi () ? (ff () < fd ()) : (fb (), gd)); printf("146 %.9g %s\n", (double)v, tr); }
}
static void r720(void) {
}
static void r740(void) {
  { reset(); double v = ((gd == ff ()) - (gsh ? gd : gd)); printf("147 %.9g %s\n", (double)v, tr); }
}
static void r760(void) {
}
static void r780(void) {
  { reset(); long v = ((gl ? gP : fP ()) + gi) != (say (gi + fu ()), fQ ()); printf("148 %.9g %s\n", (double)v, tr); }
}
static void r800(void) {
}
static void r820(void) {
  { reset(); long double v = -(fd ()); printf("149 %.9g %s\n", (double)v, tr); }
}
static void r840(void) {
  { reset(); _Complex double v = ((fz () - fz ()) + 2.0); printf("150 %.9g %.9g %s\n", (double)__real__ v, (double)__imag__ v, tr); }
}
static void r860(void) {
}
static void r880(void) {
}
int main(void) {
  r0();
  r20();
  r40();
  r60();
  r80();
  r100();
  r120();
  r140();
  r160();
  r180();
  r200();
  r220();
  r240();
  r260();
  r280();
  r300();
  r320();
  r340();
  r360();
  r380();
  r400();
  r420();
  r440();
  r460();
  r480();
  r500();
  r520();
  r540();
  r560();
  r580();
  r600();
  r620();
  r640();
  r660();
  r680();
  r700();
  r720();
  r740();
  r760();
  r780();
  r800();
  r820();
  r840();
  r860();
  r880();
  return 0;
}
