/* c2r-run: equal
   Nine random programs (doc/core/SPEC.md §50), each a seed of test/core/diff/gen.py that a road of the core got wrong or refused
   until core-diff-1223: 559 (ci: a designator among elided braces), 1004 (c2r: an address past an array), 1035 and 1201 (cgo: a
   _Bool updated, a _Bool initialized), 1048 (cgo: a declaration goto leaves dead), 1107 (cgo: a constant switch), 1117 (cgo: a
   128-bit shift count), 1279 (cgo: a char's switch), 54259 (cgo, c2r: a constant rounded to float twice). kept.gcc: gcc
   15.2.0's output. The text is kept, not made again: a change of gen.py's gives other programs of the same seeds. */
#include <stdio.h>
#include <stdarg.h>
#include <string.h>
static unsigned long long h;
static int tr;
static void ck(unsigned long long v) {
  h = (h ^ v) * 0x100000001b3ull;
  h ^= h >> 31;
#ifdef TRACE
  printf("  %d: %llx\n", tr++, v);
#endif
}
static void ckw(unsigned __int128 v) { ck((unsigned long long)v); ck((unsigned long long)(v >> 64)); }
static void ckd(double d) {
  unsigned long long u;
  memcpy(&u, &d, sizeof u);
  ck(u);
}
static void pt(int seed, int n) { printf("%d.%d %016llx\n", seed, n, h); }

/* seed 559, family mix */
struct p559_s0 { signed char m0 : 7; unsigned m1 : 1; _Bool m2 : 1; int m3 : 21; unsigned char m4[2]; int m5 : 25; };
struct __attribute__((packed)) p559_s1 { struct p559_s0 m0; unsigned char m1 : 6; long m2[4]; short m3 : 15; };
static long p559_g1 = '0' & ('\0') & '\n' % 0xffffffffLL;
static int p559_g2;
unsigned char p559_g3 = 2UL % ('\xff' | 1) ^ ('~') % 7402078528410707109LL;
static struct p559_s0 p559_g4 = {.m2 = ~0xe1fb, .m4[0] = -0x800200000001l, .m0 = ('a') * -65536L};
unsigned long p559_g5 = (9007199263129600u != (0x6L)) > -5L;
static long p559_g6[4] = {281474978807809UL ^ -699818432, -4294967295L | (0x7)};
unsigned p559_f7(long *a8, unsigned long long a9, int a10) {
  signed char v11 = p559_g6[1l] % 32768UL & (a9 ^ a9);
  long v12 = ((0x0l[p559_g6]) == 95) ? 2 : '\0' >= v11;
  {
    long *q13 = p559_g6, *q14 = p559_g6 + 4;
    while (q13 < q14) *q13++ = a9 + a9;
    ck(q13 - p559_g6);
    while (q14-- > p559_g6 + 1) ck(*q14);
  }
  unsigned short v15[3] = {(a8[0]),};
  for (unsigned char i16 = 0; i16 < 9; ++i16) {
    if (v11 <= i16 == a8[1UL] / ((v12 & 0x7) + 1) ^ 9800048825151822213u > v12 <= (v12, p559_g2)) {
      ck(0x800000000000801UL ^ (p559_g4.m4[0x1u] ? (v15[0x0L]) : i16) >> (short)(5L));
    } else {
      --p559_g3;
      p559_g4 = p559_g4;
    }
    if (2147483647l) continue;
    for (int i17 = 0; i17 <= 2; i17 = i17 + 1) {
      v11 ^= ((i17 & 416973675u) % (72057611217797121LL % 7 | 1));
      if (v11) continue;
      --p559_g4.m0;
    }
  }
  return ~(0xffffffff ^ 0xe9u) & ((v12 ? p559_g2 : (v15[0x1l])) | a9 - v12);
}
static void p559_main(void) {
  ck((p559_f7(p559_g6, (int)p559_g1, 3u >= p559_g2)));
  pt(559, 1);
  ck(p559_f7((p559_g6), p559_g2 <= 1125899906875392u, p559_g5 >> (p559_g5) % 64));
  pt(559, 2);
  ck(p559_f7(p559_g6, 0[p559_g4.m4] / ((p559_g2 & 7) + 3), '\n' ? 6115791414749871053u : '\0'));
  pt(559, 3);
  ck((unsigned long long)(p559_g6[0x0L] / (p559_g5 % 0x8 + 2)) >= (int)(p559_g3 | p559_g3));
  pt(559, 4);
  ck((p559_g6[0x3l] % 0x1e8ffe9c419cecafL - ((p559_g4.m0 + ((p559_g6[3UL]) & 0x3fffffffffffffffL)) & 0x3fffffffffffffffL) & (p559_g5 ^ p559_g5) - ((p559_g3) ^ 0LL[p559_g6])));
  pt(559, 5);
  struct p559_s0 v18 = {(unsigned char)0UL[p559_g4.m4]};
  pt(559, 6);
  ck(p559_g1);
  ck(p559_g2);
  ck(p559_g3);
  ck(p559_g4.m0);
  ck(p559_g4.m1);
  ck(p559_g4.m2);
  ck(p559_g4.m3);
  for (int k0 = 0; k0 < 2; k0++) {
    ck(p559_g4.m4[k0]);
  }
  ck(p559_g4.m5);
  ck(p559_g5);
  for (int k0 = 0; k0 < 4; k0++) {
    ck(p559_g6[k0]);
  }
  ck(v18.m0);
  ck(v18.m1);
  ck(v18.m2);
  ck(v18.m3);
  for (int k0 = 0; k0 < 2; k0++) {
    ck(v18.m4[k0]);
  }
  ck(v18.m5);
  pt(559, 7);
}

/* seed 1004, family arrays */
static unsigned long p1004_g1 = 1517714751ull;
static short p1004_g2[3][2] = {{(1517283754 >= (0x10000ull)),}, {125029068ull}, {9}};
static unsigned p1004_g3[8] = {4, 0x5, 2147483647u, 6, (unsigned long long)0xf98f728d19d0986bu, (3u + (168u)), -3UL << (6484794753096752012LL & 0x3f), 0x28 < 45905l};
static long long p1004_f4(unsigned *a5, unsigned *a6, unsigned *a7, char a8) {
  unsigned v9 = a8 | a8 ^ 5L;
  char v10 = a7[0] * 3UL[a6] / (v9 << (v9 & 31) | 1);
  v10 = (0x766eUL | p1004_g3[5l]) * (a7[0u] - a8);
  int v11[5] = {0l[a7] & a8, a7[0LL], (0x0L[p1004_g2][0ull] * (a8)), -0x97d525f522dcf9cb, ((v10) - 1ull[p1004_g3])};
  char v12 = v11[4ull];
  v9--;
  return ((0xc589UL ? v11[0x2u] : v11[2UL]) || 9u == v12) + (v9 - (v12) > (v10));
}
static void p1004_main(void) {
  ck(p1004_f4(&p1004_g3[2], p1004_g3, p1004_g3 + 7, 5l[p1004_g3] ^ p1004_g2[1u][1ull]));
  pt(1004, 1);
  ck(p1004_f4(p1004_g3 + 3, p1004_g3, (p1004_g3 + 3), p1004_g2[0ull][0UL] != p1004_g3[3ull]));
  pt(1004, 2);
  long long v13[3] = {(p1004_g2[0x2UL][1l] & 255) << (0xe8ull & 0)};
  pt(1004, 3);
  p1004_g3[(+v13[2l]) & 7] <<= (-'\n') - (0xb009L) & 0x1f;
  pt(1004, 4);
  p1004_g3[1l] ^= 1;
  pt(1004, 5);
  long v14[3][3] = {{(p1004_g3[0x0] < p1004_g2[0x1][0x1]), 0x6[p1004_g3] / ((v13[0u] & 7) + 2)}, {32767UL ^ 2[p1004_g3], p1004_g1 / ((v13[1u]) | 1),}, {2UL[p1004_g2][0x1UL] - (v13[0x2ull] & 0x3fffffffffffffffL), (v13[0x1]) % (0x1780fc1ac6792078L) - (v13[2ull] & 0x3fffffffffffffffL), (v13[0x1UL]) ^ 1ull[v13]}};
  pt(1004, 6);
  for (long long *q15 = &v13[3]; q15 != v13; ) {
    --q15;
    ck(0x9ce7);
  }
  pt(1004, 7);
  ck(p1004_g1);
  for (int k0 = 0; k0 < 3; k0++) {
    for (int k1 = 0; k1 < 2; k1++) {
      ck(p1004_g2[k0][k1]);
    }
  }
  for (int k0 = 0; k0 < 8; k0++) {
    ck(p1004_g3[k0]);
  }
  for (int k0 = 0; k0 < 3; k0++) {
    ck(v13[k0]);
  }
  for (int k0 = 0; k0 < 3; k0++) {
    for (int k1 = 0; k1 < 3; k1++) {
      ck(v14[k0][k1]);
    }
  }
  pt(1004, 8);
}

/* seed 1035, family bool */
const int p1035_g1 = (1904660588l) % ((_Bool)0 | 1) - (2 - 4294967295ull);
unsigned char p1035_g2 = 7 ? ((_Bool)0 % 0x23) : 'a' / 9;
_Bool p1035_f3(unsigned a4, int a5, unsigned long a6, char a7, _Bool a8, unsigned char a9, _Bool a10) {
  unsigned char v11 = (a6 / (a10 | 1) ^ a10 % 40ull);
  _Bool v12 = (a5);
  ck((a4 > (_Bool)0 < +a7) - (a6 - 0x100u) % (a10 ^ 9007474132647936u | 1));
  return a6 | (~a9 || -12LL % (-0x4000002000000001L));
}
signed char p1035_f13(_Bool a14, int a15, int a16, signed char a17) {
  unsigned long long v18 = ((_Bool)1 ^ -1L) - (0x4b47a042 & (0x7fff)) * (unsigned char)a15;
  _Bool v19 = a17;
  ck((unsigned long)((_Bool)v18 * (-0x3e85566el >= v18)));
  v19 *= ((a15) & 1073741823) - p1035_g2 + (p1035_f3(v19, a15, v18, a16, v19, v19, 5l));
  return ((a16 | v19) != (a14 != v18)) % ((v18 % (v18 | 1) ^ a17 <= a14) % 8 + 3);
}
static void p1035_main(void) {
  ck(p1035_f3(!(p1035_g2), p1035_g2 | p1035_g2, !0x5c9acc4f, p1035_f13((p1035_g2), (p1035_g2), p1035_g2, p1035_g1), 0xaau, p1035_g2, p1035_g2 - p1035_g2));
  pt(1035, 1);
  ck(p1035_f13(p1035_g2, ((p1035_g2) % (p1035_g2 | 1)), p1035_g2 - 0x7UL, (p1035_f13((_Bool)0, p1035_g2, p1035_g2, (p1035_g2)))));
  pt(1035, 2);
  ck(p1035_f13(p1035_g2 >> (p1035_g2 & 31), p1035_g2 ^ p1035_g2, p1035_g1, (-1433 < p1035_g1)));
  pt(1035, 3);
  ck((p1035_f13(~(p1035_g2), (p1035_g2) % ((p1035_g1 & 7) + 1), (p1035_g1 % (1073741824) + p1035_g2), p1035_f3(p1035_g2, p1035_g2, p1035_g2, (p1035_g2), p1035_g2, p1035_g2, -179LL))));
  pt(1035, 4);
  register _Bool v20 = (p1035_g2 && p1035_g2) >= (0xceb5455ull < p1035_g2);
  pt(1035, 5);
  p1035_g2 = v20 ^ p1035_g2 ^ (7 ^ p1035_g2);
  pt(1035, 6);
  if (p1035_f13(p1035_f3(v20, v20, p1035_g2, v20, v20, v20, '\xff') << ((0x1725bf4dull) & 2ull), +(v20 < 36028797019488257u), p1035_g2 + p1035_g2, v20)) {
    ck(7UL);
    v20 = (p1035_f13((v20), p1035_f3(v20, p1035_g1, p1035_g1, v20, (_Bool)0, p1035_g2, v20), 32768LL & 0l, (p1035_g1 & 1073741823) + (p1035_g2)));
  } else {
    ck(-!(v20) >> (-0x10000000002000ull >> 59));
    ++v20;
  }
  pt(1035, 7);
  ck(p1035_g1);
  ck(p1035_g2);
  ck(v20);
  pt(1035, 8);
}

/* seed 1048, family goto */
char p1048_g1;
static long long p1048_g2 = -41 ? -(2L) - 0x73c7800eu : '\n';
unsigned short p1048_g3 = (-4294967295u);
unsigned long long p1048_g4 = (2305843009213693985 + (54639UL)) ^ 6755184175002410286l;
static long long p1048_g5 = (1152921504623624192u - ('a') & 54723);
static long long p1048_f6(unsigned long a7) {
  unsigned short v8 = p1048_g5;
  {
    v8 = !(p1048_g4 ^ p1048_g5);
    if (p1048_g4 + 128 - (-5 - p1048_g1)) goto L1;
    {
      {
        p1048_g5 *= !v8 + a7 % (p1048_g3 | 1);
        if ('\xff') goto L2;
        {
          unsigned char v9 = a7;
          v8 = a7 * v8 ^ (446391625UL << (v9 & 0x3f));
          if (a7) goto L2;
        }
        p1048_g4 -= a7 + v8 >> (v8 << (p1048_g2 & 3) & 0x3f);
      L2: ;
      }
      ck(p1048_g5);
      for (int i10 = 0; i10 < 6; i10++) {
        for (int j11 = 0; j11 < 6; j11++) {
          v8--;
          if (p1048_g5 + a7 | p1048_g5 != '~') goto L3;
          p1048_g3 |= i10 <= ((j11) == v8);
        }
        ck(!p1048_g5);
      }
      L3:
      ck(v8);
      if (a7 || p1048_g5) goto L1;
    }
    ck(v8 * ((p1048_g5 & p1048_g4) - p1048_g4));
  L1: ;
  }
  p1048_g4 <<= p1048_g5 & 63;
  ck((unsigned long)('\n') || p1048_g3 - 528837762L && a7 % (p1048_g3 | 1));
  short v12 = (p1048_g2 > v8) + (36LL >= p1048_g4);
  for (int i13 = 0; i13 <= 6; i13++) {
    for (int i14 = 4; i14 >= 0; i14--) {
      long v15 = i13 * (4159971512950815151u - i14);
    }
    if (8UL * (2251799813685761l) >= v8 ^ v12 - p1048_g4 - (unsigned long long)0x14ull) {
      p1048_g4 <<= ((unsigned char)v12 << (v12 & 0x1) ? (v8 ? i13 : p1048_g5) : p1048_g5) & 63;
      --p1048_g4;
      ck(a7);
    }
  }
  return ((unsigned char)(143u + -(5257512565839378336)) << 1L) + (-0x2u < 0xb839) % - -381335914480275357;
}
static int p1048_f16(unsigned char a17, unsigned a18, char a19, unsigned long a20, unsigned a21, int a22, int a23, unsigned long long a24) {
  char v25 = (a23 >> a21 % 0x17 & 0x3fffffff) - -'\xff';
  long v26 = (v25 ^ (a21)) % ((unsigned char)p1048_g3 | 1);
  volatile short v27 = (-5295435610463155350l) / +4503599627372545;
  ck((0xf9L - 5L ? 0x8956 : '~' <= 10340877508193829062u) - ((unsigned char)-8476943499101766561l << ((-42010) & (3))));
  if ((unsigned short)a20 <= p1048_f6(v27)) {
    p1048_g2 = -(a18 > a17);
    if ((0x6 >> (a19 & 31)) + 3 * '~') goto L4;
    if ((a18) <= v27 != 0x3) {
      v26 &= (long)0x30L / 9007199254741504;
      if (((-8177998196259263423) ^ (a18)) != (v26 ? a23 : a23)) goto L5;
      p1048_g5 = (v27 + (p1048_g5 % (0x1cd0427a0fed261fL))) - (int)a23;
    } else {
      a19 >>= (v27 & 0x1f);
    L5:
      a24 = (a19) - ((unsigned char)a23) ^ a18;
    }
  } else {
    for (signed char i28 = 0; i28 != 2; i28++) {
      v25 = (~6 ^ a24);
    }
  L4:
    for (unsigned i29 = 0; i29 <= 7; i29 += 1) {
      ck(((v27 ^ i29 ^ (a20 | a24)) ^ '\xff'));
      signed char v30 = 23714LL;
    }
  }
  v27 -= (47u) << (int)6LL;
  return p1048_g5 % (a21 << (a19 & 0x1f) | 1) + (0xff / 196LL ? (unsigned char)v27 << 6l : a19 && 3UL);
}
static void p1048_main(void) {
  ck(p1048_f6(p1048_g5));
  pt(1048, 1);
  ck(p1048_f6(p1048_g4 << p1048_g4 % 59));
  pt(1048, 2);
  ck((p1048_f16(p1048_f16(p1048_g5, p1048_g1, p1048_g5, 25470, (p1048_g5), 4398583382017, p1048_g3, -0x5), 16220229870959554668ul, 0xe0, -1l >> (1446032519LL & 0x3f), 0x3, (0xf8UL) % (0 | 1), p1048_g1 - 5ull, 13715994222734158738ul)));
  pt(1048, 3);
  unsigned v31 = p1048_g4;
  pt(1048, 4);
  p1048_g5 = (unsigned)0x8000000010001;
  pt(1048, 5);
  ck(p1048_f16((v31), p1048_g4, (p1048_g5), v31, '\n', p1048_g5, p1048_g5, p1048_g4) / ((v31 < 0x5UL) | 1) ^ 10145u);
  pt(1048, 6);
  ck(p1048_g1);
  ck(p1048_g2);
  ck(p1048_g3);
  ck(p1048_g4);
  ck(p1048_g5);
  ck(v31);
  pt(1048, 7);
}

/* seed 1107, family switch */
volatile unsigned char p1107_g1 = (-(0x85) & 256L) / ((0xb93c87bb04befd2LL) - -0x8UL | 1);
static unsigned p1107_g2 = (0x6L);
int p1107_g3;
long long p1107_f4(signed char a5, long a6, unsigned a7) {
  int v8 = ((unsigned char)45) + p1107_g2 % (a7 | 1);
  switch (-3) {
  case -0x3:
    v8 -= (p1107_g2 + v8) | v8;
  default:
    switch (-0x2ull) {
    case 0x1l:
    case 255:
      a7 /= (9ull ^ a7) >> (a7) % 64 & 255 | 0x1u;
      break;
    case 4u:
    default:
      {
        p1107_g3 /= (!(a7) && 0x1L) | 0x1;
        ck((((v8 <= a7) + (a6) % (p1107_g2 | 1) & 255) << 7l));
      }
      break;
    }
    a6 %= (-0x7ef8bcd73b2c8e8au ? (a7) : 0x95a2b60ffb91156) <= (2147483647 < v8) | (1LL);
    break;
  }
  char v9 = -+-3ull;
  switch (v8 <= a7) {
  case 0LL:
    {
      switch (a6 % 0x7) {
      case -0x2LL:
        {
          int v10 = ~v9 ? '\0' - p1107_g2 : a6 > a7;
        }
      case -1 ... 1:
        ck((unsigned char)-(0x3ba749ded6016b7cLL < 11423367635523786503ul));
        ck(((v8) % 1055933803 - p1107_g1 ? (8u) && a7 : v8 % 0x3LL) - (a5 - a7 ? v8 || (8) : a7 ^ v8));
        break;
      case 0x7full:
        {
          volatile unsigned short v11 = (signed char)(p1107_g3) + (signed char)v8 - (10787l | 54441);
        }
      default:
      case -0x3L:
        {
          a6 %= (p1107_g3 ^ ((a7) ? '\0' : a7)) & 255 | 1L;
          ck((v9));
        }
        break;
      }
      switch (((unsigned)p1107_g3 << (1L)) % 0x4) {
      case 1:
        v8 = (signed char)4503599694479361u - a7;
        ck((0x5 + -0xddu ^ '\xff' % 2) <= -1 >> ('\0' & 31));
      case 0:
        a7 = (32768L ^ 0x57l) != (a7) / ((p1107_g3 & 7) + 2);
        v8 = v8;
        break;
      case 65535:
      case 3LL:
      default:
        ck(~(a7 + ((a6) & 0x3fffffffffffffffL)) / (((v8) & (p1107_g2)) | 1));
        ck((v8 ? a7 : (a6 & 0x3fffffffffffffffL) - p1107_g1) >= ((a7 - (v8)) || v9 > v8));
        break;
      }
    }
    break;
  case 0x1:
    a5 = a7;
    ck((a6 & 0x3fffffffffffffffL) + (v9 + 9L / -0xcbl));
    break;
  }
  if (a5 ^ 0x32108c4fu + 9LL + (((unsigned char)p1107_g3) << (a6 & 31 & 15))) {
    unsigned v12 = (int)(unsigned long long)p1107_g3;
    switch (a6 % 0xa) {
    case 9 ... 11:
      {
        ck((((p1107_g3) & 1073741823) + -55917 <= 0x8) != (v9 ? v12 ^ v9 : p1107_g3 % 0x40000000 + v9));
      }
      break;
    case -6l:
    case -0x3:
    default:
      p1107_g3 /= ((a7 | a7 >> (v9 & 31)) & 255 | (1ull));
      if (((5ull) > (9LL)) >> (-13343754211283087879ull & 31)) break;
    }
    ++a7;
  }
  return a6 || (0UL | 0x54LL);
}
static long p1107_f13(long long a14, unsigned long long a15, int a16, unsigned long long a17, char a18, signed char a19) {
  unsigned v20 = (-0xc1e0c53LL) >> (-181l >> (61713 & 0x3f) & (63));
  unsigned v21 = !0x7fUL >> (v20 ? a15 : '~') % 0x20;
  a17 = 123l + '\xff' ? 51 ^ 0xd1c0b89l : -0x3L + 8796093022225u;
  return p1107_f4(6L, a18, v21) % ((((long long)'\n') & 7) + 2) & (v21 << ((v21) & (0x0)) & 2147483647) * ((8110685895379883130 >> v20 % 40) & (2147483647));
}
static void p1107_main(void) {
  ck(p1107_f4(p1107_g3 ^ p1107_g3, p1107_g3, -1460770686L - p1107_g2));
  pt(1107, 1);
  ck(p1107_f13(+8874350637734286994L, (32767 * 61LL), p1107_f4(p1107_g3, p1107_g3, p1107_g3), (0xce5cfa3138a7a8e0l | 0x2ba5), 4, 160UL));
  pt(1107, 2);
  for (unsigned char i22 = 0; i22 != 6; i22 += 1) {
    switch (168135149545802011 + (3L * 3 > (long long)i22) & 0x7) {
    case 0u:
      p1107_g1++;
      break;
    case 2:
      {
        p1107_g3 ^= (unsigned long long)(long)i22;
      }
      break;
    case 4l:
    default:
      {
        ck(!~(p1107_g2 % (i22 | 1)));
      }
    }
    p1107_g2 = i22 << (p1107_g1 & (1)) >= 255UL;
  }
  pt(1107, 3);
  for (int i23 = 0; 3 > i23; i23 = i23 + 1) {
    if (p1107_g3) {
      long long v24 = i23 - p1107_g2 - (144UL ? 235u : i23);
      unsigned long long v25 = p1107_g2 > 4L;
    } else {
      p1107_g2 >>= (p1107_f13(150377728ull - p1107_g2, (p1107_g3) | 1l, p1107_g3 % 0x24fdacf6 - (p1107_g3 & 0x3fffffff), i23, (~(i23)), 0x61a9UL)) & 31;
    }
    p1107_g3 ^= (unsigned)'0' - (i23 | p1107_g2);
  }
  pt(1107, 4);
  switch (((p1107_f13(p1107_f13(p1107_g3, p1107_g3, 3, p1107_g3, p1107_g3, (p1107_g3)), 63171ull, 0xc3, p1107_g2 ^ -5LL, 3u, 0x5b03)) % 0x2000000000000001L + 0x4LL) % 0x8) {
  case -5:
    {
      switch ((p1107_g3 + 30525ull + 0x8db84ebdb7aac1cfL ^ (4l & -1ull | 9L * 35543ull)) % 7) {
      case 127LL:
      case 0x1ull:
        p1107_g2 = (p1107_g2 > p1107_g3) ^ +p1107_g2;
        break;
      case 3L:
        ck((p1107_g3 >> (p1107_g2 & 0x1f)) + (p1107_g3 - -4294967295) != (p1107_g3 & p1107_g3 >= p1107_g3));
        break;
      }
    }
    break;
  case 1 ... 3:
  case 2147483647L:
    {
      ck((int)((0x0l ? p1107_g2 : p1107_g3) || p1107_g2 ^ p1107_g3));
    }
    break;
  default:
  case (-2 - 1):
  case (-6L - 1):
    p1107_g2--;
  case 4 ... 5:
    {
      switch (0x8b > 1535548514 > 144115188080050176UL <= ((256 >= (0xffffl)) | +0x4)) {
      case 1ull:
      case 0x7fL:
        ck((2305843009247248385LL));
      case 0ull:
        p1107_g2--;
      }
    }
  }
  pt(1107, 5);
  p1107_g2 = p1107_g2 + (p1107_g2 + p1107_g1);
  pt(1107, 6);
  ck(p1107_g1);
  ck(p1107_g2);
  ck(p1107_g3);
  pt(1107, 7);
}

/* seed 1117, family int128 */
static __int128 p1117_g1;
static unsigned char p1117_g2 = (short)0x73e99f61;
static __attribute__((noinline)) unsigned __int128 p1117_f3(char a4, int a5, long long a6, int a7, long a8, __int128 a9, char a10) {
  __int128 v11 = (p1117_g2 - (8272LL & a8));
  for (unsigned char i12 = 0; 8 > i12; i12++) {
    a7 = (v11 & 0x3fffffffffffffffL) - (int)v11 - (0x4l - (a10));
  }
  if (-(8LL) + '\0' + (a10) && (unsigned)(a10 < a10)) {
    ck((- -'a') && 197ull * (a10) >> (v11 & (63)));
    a5 = (char)((v11) | a9);
    unsigned __int128 v13 = (-(v11 & 0x3fffffffffffffffL) ? (unsigned)v11 * a4 : v11 ? a8 : a10);
  }
  a9 = a5;
  return a8;
}
char p1117_f14(char a15, unsigned short a16, short a17) {
  unsigned short v18 = ((a17) + a15) >> (0x6LL << (a17 & 1));
  register unsigned short v19 = (p1117_f3(p1117_f3((a17), 0x10000, p1117_g2, p1117_g2, a17, 14395ull, a16), v18, ((unsigned long long)5), (v18) << (a17 & (0x1)), a16 & a16, a16 | a17, a15 & a16));
  v19 = v19 % ((a15 & 0x7) + 1) + +-3;
  a15 -= v19 > (v19 * a17);
  for (int i20 = 0; i20 < 6; i20 = i20 + 1) {
    v18 >>= (p1117_f3(v18, i20, a17, v18, v18, v19, a16) - (v19 ^ 1)) % (0x10);
  }
  ck(!((a17) / (v18 | 1)) + v19);
  return ((signed char)v18 & 255) << (~v18 & 0x1f & 15) != (int)(7ull <= a16);
}
static __int128 p1117_f21(unsigned a22, __int128 a23, __int128 a24) {
  unsigned char v25 = a22 * ((a23 & 0xff) << (a24 & 0x1));
  a24 /= ((v25) - (unsigned short)p1117_g1) >= (unsigned short)p1117_g2 | 1UL;
  a23 = a23;
  for (unsigned short i26 = 0; i26 <= 7; i26 += 1) {
    if (((p1117_g2) % ((v25) | 1) % (((a24 & p1117_g2) & (0x7)) + 1)) << ('\0' % ((a23 % (256L) & 7) + 3) & 3)) {
      char v27 = i26;
      ck(-((235UL | 2u) + (i26 & (1))));
    } else {
      a24 = 157ull;
    }
    if (p1117_f14('~' * 9205994119533906150u, ~a23, (a23 & 255) << (v25 & 0x3)) ^ ((a23 | a24) ^ p1117_g1 & (a23))) {
      volatile unsigned char v28 = (a23) % (v25 >= a24 | 1);
      __int128 v29 = (a23 & 0x3fffffffffffffffL) * v28 + v25;
    } else {
      ckw((0x3 - (p1117_f3(a23, a24, a24, v25, a22, -144115188075864064LL, (p1117_g2)) + (a24 <= i26))));
    }
    if (-(1011064381l) != 0 ^ p1117_g2) break;
    long long v30 = 1l | i26 * i26;
  }
  ck((~+(223 ? (v25) : v25)));
  return p1117_f14((v25 + (p1117_g1 & 0x3fffffffffffffffL)), p1117_g2 + a22 | p1117_g1 < p1117_g2, 173L << 0x5 ^ 4l & (25248ull));
}
static void p1117_main(void) {
  ckw((p1117_f3((p1117_g2 != p1117_g1), p1117_g2 << (p1117_g1 & 0x3), p1117_g2, p1117_g2 && (121), (p1117_g2) + p1117_g2, p1117_g1, p1117_f14(p1117_g1, p1117_g1, p1117_g2))));
  pt(1117, 1);
  ckw(p1117_f3((p1117_g2 | p1117_g1), (p1117_g2) << (144115462953762817u >> 61), ((p1117_g2) ^ (7L)), (p1117_g2) * p1117_g2, ~p1117_g2, p1117_g2 % (p1117_g1 | 1), (unsigned long)p1117_g2));
  pt(1117, 2);
  ckw(p1117_f3(p1117_g1, p1117_g2 < p1117_g2, p1117_g2 << ((88u) & (0x1f)) % 0x10, p1117_g2 * p1117_g2, p1117_g2 * (p1117_g1 & 0x3fffffffffffffffL), p1117_g2 + p1117_g2, p1117_g2 + p1117_g2));
  pt(1117, 3);
  ck(p1117_f14(p1117_g2, p1117_g2, (p1117_g2) - (unsigned char)p1117_g1));
  pt(1117, 4);
  ck((p1117_f14((p1117_f3(p1117_g2, p1117_g1, p1117_g2, p1117_g1, (p1117_g2), (11280798285416682618UL), p1117_g2)), (unsigned)p1117_g1 - p1117_g2, p1117_g2 <= p1117_g2)));
  pt(1117, 5);
  ckw(p1117_f21(p1117_g1 ? p1117_g1 : p1117_g2, p1117_g1 >> 0x9UL, p1117_g2 / ((p1117_g1 & 7) + 1)));
  pt(1117, 6);
  unsigned v31 = p1117_f21(14594u, p1117_g1, p1117_g1) ^ p1117_g2 << (p1117_g2 & 7);
  pt(1117, 7);
  __int128 v32 = (v31 > -(0LL)) >> ((-56u) & 0x1f);
  pt(1117, 8);
  unsigned v33 = p1117_g2 ^ -1ull / (p1117_g2 | 1);
  pt(1117, 9);
  ckw(p1117_g1);
  ck(p1117_g2);
  ck(v31);
  ckw(v32);
  ck(v33);
  pt(1117, 10);
}

/* seed 1201, family bitfields */
struct p1201_s0 { unsigned short m0 : 7; long m1[4]; _Bool m2 : 1; signed char m3[1]; int m4 : 21; short m5; int m6; };
struct p1201_s1 { int m0 : 18; unsigned long m1; unsigned m2 : 23; int m3[1]; unsigned char m4; unsigned long long m5 : 60; unsigned char m6 : 6; };
struct __attribute__((packed)) p1201_s2 { struct p1201_s0 m0[2]; long m1 : 23; struct p1201_s1 m2[2]; struct p1201_s0 m3; signed char m4 : 2; };
static unsigned short p1201_g1 = 12UL;
static unsigned p1201_g2 = (168ull ^ 4) << (((53447l) & (255)) << ((0x11896e58 & 0x3f) & 0x1f) & 0);
static struct p1201_s0 p1201_g3 = {44887u / 0xeeu, {3ull ? (31724u) : '~'}, 6l, {(0x8ae9ull) - '0',}, 101ull + 5L, -127u, 8L / -37411};
static __attribute__((noinline)) char p1201_f4(int a5) {
  struct p1201_s0 v6 = {a5};
  unsigned short v7 = 990206033;
  if (~((v6.m6 & 0x7fff) * (v7 & 0x7fff)) && +(char)p1201_g3.m2) {
    ck((unsigned short)p1201_g3.m6 + v7 >= p1201_g1 == (v6.m1[0x2] & 0x3fffffffffffffffL) + v7 / ((a5 & (7)) + 3));
    {
      struct p1201_s0 *q8 = &v6;
      ck((!- -209940048u));
      ++q8->m4;
      v7 = v7;
    }
    v6.m3[0LL] = ((a5) % (865609398) - v6.m5) | v6.m6;
  }
  p1201_g3.m6 = (long)3l + (2147483647 ^ 0x2u);
  return 45032l | a5;
}
static void p1201_main(void) {
  ck(p1201_f4((p1201_g2 % (p1201_g2 | 1))));
  pt(1201, 1);
  struct p1201_s1 v9 = {~p1201_g3.m3[0l], ~p1201_g3.m6, p1201_g2 << (p1201_g2 & 31), {p1201_g1,}, ((unsigned long long)p1201_g3.m0), (p1201_g3.m0)};
  pt(1201, 2);
  if (p1201_g2 + (p1201_f4(v9.m3[0UL] >> (p1201_g2 % 0x1d)))) {
    p1201_g1 = (int)((v9.m6) ? v9.m1 : p1201_g3.m0);
    --p1201_g2;
  }
  pt(1201, 3);
  ck(((p1201_g2 & -5) - (0x1l ? v9.m2 : -2) + (128LL >> (0x37e30a67c718113 & 0x3f)) % (-5 >= 491425066u | 1)));
  pt(1201, 4);
  p1201_g3 = p1201_g3;
  pt(1201, 5);
  ck(p1201_g1);
  ck(p1201_g2);
  ck(p1201_g3.m0);
  for (int k0 = 0; k0 < 4; k0++) {
    ck(p1201_g3.m1[k0]);
  }
  ck(p1201_g3.m2);
  for (int k0 = 0; k0 < 1; k0++) {
    ck(p1201_g3.m3[k0]);
  }
  ck(p1201_g3.m4);
  ck(p1201_g3.m5);
  ck(p1201_g3.m6);
  ck(v9.m0);
  ck(v9.m1);
  ck(v9.m2);
  for (int k0 = 0; k0 < 1; k0++) {
    ck(v9.m3[k0]);
  }
  ck(v9.m4);
  ck(v9.m5);
  ck(v9.m6);
  pt(1201, 6);
}

/* seed 1279, family mix */
struct p1279_s0 { unsigned char m0[2]; char m1[3]; };
struct p1279_s1 { struct p1279_s0 m0; struct p1279_s0 m1[2]; struct p1279_s0 m2; struct p1279_s0 m3; };
static short p1279_g1 = 109ull;
unsigned long p1279_g2[5] = {'\0' + 5L,};
static unsigned long long p1279_rec3(int n, unsigned long long x) {
  struct p1279_s0 v4 = {{(n) ? x : 2[p1279_g2],}, {x && x, p1279_g2[0x4LL] - n, x,}};
  v4 = (struct p1279_s0){.m1 = {+(x != (x)), (unsigned long)(0x1ull)}};
  {
    struct p1279_s0 *q5 = &v4;
    struct p1279_s0 v6 = {{n >> ((167ull) >> 59), v4.m0[0x1ull],}, {(2L[q5->m1]), q5->m0[0x0]}};
    unsigned long long v7[7] = {v6.m1[2LL] > -0x8000, +(p1279_g2[0x0UL]), x ^ 0l[q5->m1]};
    struct p1279_s0 v8 = {{v7[2l] / ((n & 0x7) + 2), (q5->m0[0x1L]),}};
  }
  if (n <= 0) return ~(v4.m1[2u] - x) & 511;
  unsigned long long y = p1279_rec3(n - 1, (unsigned char)(65536 / (0u[v4.m1] % ((n & 0x7) + 2) | 1)));
  ck(y);
  return y ^ x;
}
typedef unsigned short p1279_sig9(struct p1279_s0, struct p1279_s0);
unsigned short p1279_f10(struct p1279_s0 a11, struct p1279_s0 a12) {
  unsigned v13 = (signed char)a12.m0[0] ^ a12.m0[1L] & 0x6089fdacUL;
  for (unsigned long *q14 = &p1279_g2[5]; q14 != p1279_g2; ) {
    --q14;
    ck(((signed char)a12.m0[0l] ^ (v13)));
    a12.m1[(a12.m1[0LL] | (a12.m1[2u])) & (1)] >>= *q14 + a11.m0[0UL] == (*q14);
  }
  {
    unsigned long *q15 = &p1279_g2[1l];
    a11 = (struct p1279_s0){.m0 = {p1279_g2[2] - (*q15 + -75ull), v13 / (v13 | 1) * (-6 - v13)}, .m1 = {((a12.m0[0x0u]) / (a12.m0[0x0l] | 1) ^ a12.m0[1ull] > p1279_g2[3UL]), !(unsigned)(v13), ((unsigned)2147483647ull) ? (unsigned)a12.m0[0u] : v13 >= v13}};
    a11.m1[2l]++;
  }
  return 1648355537 * (127l) + (3638219828686807175 ^ '\xff') & (7L) + 41l > 114ull / 2;
}
static __attribute__((noinline)) unsigned short p1279_f16(struct p1279_s0 a17, struct p1279_s0 a18) {
  struct p1279_s1 v19[8] = {{{{+p1279_g2[2UL]}}, {{{3ull}, {(a18.m1[0x1UL]) * a17.m0[0l], 0x7LL, (unsigned long)(a18.m1[1u])}}}}, {{{(a18.m0[1]) ^ a18.m0[0L], a17.m0[0x0] * a18.m0[1l]}, {a17.m1[0x1LL], a18.m1[1] ? p1279_g1 : 0x1[a17.m1], 0xe2ull >= a17.m0[0l],}}, {{{~a18.m1[2],}, {-(1099511693312UL) + -2147483647,}},}, {{0x4[p1279_g2] ? (a18.m0[1]) : a18.m1[1UL], (char)2ull[a18.m1]}}}, {{{76L | a18.m0[0LL]}}, {{{(a18.m0[0x0]) || p1279_g2[2]}, {a18.m1[0x1], !a18.m1[1l], a17.m1[1] % (a18.m0[1ull] | 1),}}}, {{1u[a17.m0] - p1279_g2[4l], (a18.m0[0] > p1279_g2[0x4LL]),}}}, {{{0L[p1279_g2] - 8l, 0x5l * p1279_g2[1UL],}, {a18.m1[0x1u] | 'a', p1279_g2[0L] < a18.m1[1l], a17.m0[0x0] / ((a17.m0[0x1] & (7)) + 3),}}}, {{{p1279_g1 > a18.m1[1L], (unsigned)a18.m1[0x0]}, {a18.m1[0x1UL] - a17.m0[0x0l], a18.m1[0x2], 1867290345u}}, {{{2L[a18.m1] >> (-17592186044545l & 0x1f),}, {0 << 6, (0x1L)}}, {{144115188075872257UL | 0xf63bull, 47041}, {0x5ull ^ p1279_g2[4L], 0[p1279_g2], a17.m1[1] ? a18.m0[0LL] : 199LL,}}}}, {{{a17.m0[1], 1ull[a18.m0] * 0ull[a17.m0]}, {a17.m1[0x0ull] ? p1279_g2[0x0l] : a17.m1[1]}}},};
  short v20 = (4ull & -7086184355640635036UL) + (17ull | p1279_g2[0]);
  a18.m1[(0x1[a18.m1] ^ (36)) & 1]--;
  return 2117876260LL || v20 - 24161 + p1279_f10((struct p1279_s0){.m1 = {v19[4].m3.m0[0x1l],}, .m0 = {a17.m0[0u]}}, ((struct p1279_s0){.m0 = {v19[0x1].m2.m1[0x0ull], v20,}}));
}
static p1279_sig9 *const p1279_tab21[4] = {p1279_f10, &p1279_f16, &p1279_f10, p1279_f16};
typedef int p1279_sig22(struct p1279_s0, unsigned long long, unsigned long *);
static inline int p1279_f23(struct p1279_s0 a24, unsigned long long a25, unsigned long *a26) {
  register unsigned long long v27 = +~a25;
  unsigned char v28 = v27;
  {
    struct p1279_s0 *q29 = &a24;
    --q29->m0[260302842LL << ((v28) & 1) & 1];
  }
  return v28;
}
static inline int p1279_f30(struct p1279_s0 a31, unsigned long long a32, unsigned long *a33) {
  struct p1279_s0 v34 = {{~a32, a33[0] ^ a33[0]}, {5 | 0x0[a33]}};
  a31 = v34;
  return (8UL) & (-26255UL - a31.m0[0] & +v34.m1[0x2ull]);
}
int p1279_f35(struct p1279_s0 a36, unsigned long long a37, unsigned long *a38) {
  struct p1279_s1 v39 = {{{-0UL + a38[0l], a37 << ('\0' & 1)}}};
  {
    p1279_sig9 *fp40 = p1279_f10((struct p1279_s0){.m0 = {+65536l}, .m1 = {9LL,}}, (struct p1279_s0){.m0 = {(char)a37}, .m1 = {5u, (signed char)(2144279956u)}}) ? p1279_f10 : &p1279_f16;
    ck(fp40(a36, (struct p1279_s0){.m1 = {(v39.m2.m0[1] * 'a'), (unsigned long long)a37}}));
    ck(fp40 == p1279_f10);
  }
  return (v39.m0.m0[0x0] << (0x1a54u & 0)) * (a38[0L] % (v39.m0.m0[1] | 1)) & (p1279_f23((struct p1279_s0){.m1 = {(int)164ull}}, v39.m0.m1[0x2] + a38[0x0L], (p1279_g2 + 3)));
}
static p1279_sig22 *const p1279_tab41[3] = {p1279_f23, p1279_f30, p1279_f35};
static struct p1279_s1 p1279_f42(void) {
  struct p1279_s0 v43 = {{(p1279_g1 % 0x1UL)}};
  struct p1279_s1 v44 = {{{('0' <= p1279_g2[0L])}}};
  struct p1279_s1 v45 = {{{p1279_g2[4] - v43.m0[0LL], v44.m3.m1[2LL] ? v44.m3.m0[1] : (1125902054326272LL)}, {v44.m1[0x0].m1[1LL] <= p1279_g2[1L], v43.m1[2L] & v43.m0[1LL]}}};
  switch ((((v44.m0.m1[0LL] & 255) << (v43.m1[1] & 7) || 0LL[v45.m1[0].m1] <= 0) * ((signed char)p1279_f30((struct p1279_s0){.m1 = {(v45.m0.m0[1L]), -0x73d0l, v45.m3.m0[0x1UL]}}, v45.m1[0LL].m1[2UL], (p1279_g2)) + (v45.m2.m1[2l] ? p1279_g1 : v45.m0.m0[0x1u]))) & (7)) {
  case 0x6:
  default:
  case 0x2UL:
    for (int i46 = 5; i46 >= 0; i46 -= 1) {
      {
        p1279_sig22 *fp47 = 0x3d4574f1u % 0x9u ^ (60 ^ 0x5u) ? p1279_f23 : p1279_f23;
        ck(fp47((struct p1279_s0){.m1 = {-(732667387UL), (i46 ? 13879480587007070347ul : (4291690622755564712L))}, .m0 = {0xffu, (unsigned)4398063288321UL,}}, p1279_tab41[0x2]((struct p1279_s0){.m0 = {0xe8c047bb790ea1e8, (p1279_g2[0])}}, v45.m2.m1[0], p1279_g2 + 2), p1279_g2 + 0));
        ck(fp47 != 0);
      }
    }
  case 0x0u:
  case 128ull:
    {
      {
        struct p1279_s1 *q48 = &v45;
        ck(-(0xb0aba5d9a0c7b3c2u - 0x6db6UL - (9007199523176448 & 65536LL)));
        ck(~(p1279_g2[2l]));
        {
          struct p1279_s0 *q49 = &v43;
          ck(q48->m3.m1[0x2] * ((0[v45.m1[1l].m0] ? 0x2u : q48->m0.m1[2UL]) / ('\0' | v43.m0[0u] | 1)));
          v44.m1[(short)v44.m3.m0[0l] & 1].m0[(p1279_g2[2L] & 0x9eu) % 0x2] += v43.m0[1LL] * (v44.m2.m1[1LL] | v44.m1[1].m1[1UL]);
          ck((q48->m2.m0[0x0L] ? q49->m0[1UL] : v45.m2.m1[0x2]) < (v43.m1[0] - q48->m3.m0[0]));
        }
      }
      switch (p1279_f16(v43, (struct p1279_s0){.m0 = {+((v45.m2.m1[2u] & 0xff) << 5)}})) {
      case 127u:
        v43.m1[0u] = v43.m1[2LL];
        v45.m1[-v44.m3.m1[2] & 0x1].m1[+4 & 1] = (unsigned char)(5603LL ^ v45.m2.m1[2u]);
        break;
      case 2147483647:
        v43 = (struct p1279_s0){.m0 = {0x0u[v45.m1].m0[0], (+(v45.m1[1u].m0[1ull] - v44.m1[0x0LL].m1[2u])),}, .m1 = {(unsigned)v45.m0.m1[0L] / ((-v43.m0[1UL] & 7) + 1), (0x2LL ? -0x1ull : 0x4bb41d7b25103789UL) + ((signed char)v43.m1[1L]), (v43.m1[0x1UL]) || v44.m0.m1[0LL]}};
        break;
      }
    }
    if ((short)(0x0 % (((v45.m0.m0[0]) & 7) + 3))) break;
  case 0x1u:
    {
      char v50 = p1279_g2[0x0LL];
      {
        p1279_sig22 *fp51 = ((v45.m1[0x1].m0[1] << (v44.m2.m0[0UL] & 3)) * v50) ? p1279_f23 : p1279_f30;
        ck(fp51(v43, v50, &p1279_g2[3]));
        ck(fp51 == p1279_f23);
      }
    }
    if (p1279_f23((struct p1279_s0){.m0 = {-0x7f,}, .m1 = {0x7fL, ~v44.m2.m1[0]}}, 0x6ull - 0x2, &p1279_g2[2])) break;
  }
  switch ((v45.m0.m1[1LL] ^ v44.m0.m0[0l]) >> (p1279_f30((struct p1279_s0){.m0 = {v44.m1[0UL].m0[0x0l],}}, v45.m0.m0[0x1UL], (p1279_g2 + 2)) & 0x1f) & (unsigned long)(v44.m1[0x0LL].m0[0u] * (v44.m2.m0[1LL]))) {
  case 16:
  default:
  case 18l:
    {
      switch (p1279_f35(v43, (unsigned long)(217) ? 0x800000001000001LL ^ 0x2L[v44.m0.m1] : v45.m1[0x1ull].m1[1LL] != 0x546b3991b01fd43du, p1279_g2 + 4) & 3) {
      case 0x1:
      case 0x0ull:
        ck(-0x77493da4l % ((v44.m2.m1[0u] & 0x7) + 2));
        v44.m1[0x1UL].m0[v43.m1[2L] & -(0xeade) & 1] = v45.m3.m0[1] / ((p1279_tab41[0x2]((struct p1279_s0){.m0 = {0x100000000010001}}, v43.m1[0x1], p1279_g2 + 2) & 0x7) + 1);
      case 3:
        {
          register signed char v52 = v45.m2.m1[0x0u] ^ 0x0LL[v44.m0.m0] || v45.m3.m0[0x1LL] == v44.m0.m0[0LL];
        }
        break;
      case 128:
        {
          struct p1279_s0 v53 = {{(v45.m3.m0[0x1]) >= 60471, v43.m1[0x2l]}};
          {
            p1279_sig22 *fp54 = !(v53.m1[0l]) ? p1279_f30 : p1279_f23;
            ck((fp54((struct p1279_s0){.m0 = {((v53.m1[0x0l]) / 0x7fff), (0x9a) + 6638182420062504806}, .m1 = {v53.m1[0] == 1[v43.m1],}}, (v53.m0[0x1UL]) == v45.m2.m0[1], &p1279_g2[4])));
            ck(fp54 == p1279_f30);
          }
        }
        break;
      }
      short v55 = p1279_tab21[0x1l]((v43), (struct p1279_s0){.m1 = {65535L}, .m0 = {v45.m3.m0[1LL], (-(1099511889920ull)),}}) == (v45.m2.m1[0ull]) + v45.m3.m0[0x1l];
    }
  case 14ull:
  case 4UL:
    {
      struct p1279_s0 *q56 = &v43;
      q56->m1[1L] = (p1279_g1 ? 0x6 : v43.m0[0x0ull]) + ((-4) + q56->m1[2ull]);
      *q56 = *q56;
      ck((long)(3u + v43.m0[0L]) & (p1279_f23(v43, 3LL, &p1279_g2[0])));
    }
    {
      unsigned long *q57 = p1279_g2 + 1;
      ck(q57[1]);
      ck(*(q57 + ((p1279_g2[3] - 0x0ull) % 5) - 1));
      ck(&p1279_g2[5] - q57);
      ck(q57 < p1279_g2 + 0);
    }
    break;
  case 1:
  case 0x14l:
    {
      for (unsigned long *q58 = &p1279_g2[5]; q58 != p1279_g2; ) {
        --q58;
        {
          struct p1279_s0 *q59 = &v43;
          v43 = *q59;
          v45 = (struct p1279_s1){.m3 = {{q59->m1[0ull] - q59->m0[0x0L] ^ ((v45.m1[1].m0[1l]) | 4u), 0x8}}, .m1 = {{{0x0[q59->m1] >> (q59->m0[0x1L] & 0x1f) & ((v44.m3.m0[1L]) & 0x8u), (long long)((v44.m2.m0[0x0]) | v45.m1[1ull].m0[1l]),}, {12619178165926774739ul ^ (3u + -111UL),}}}, .m2 = {{v44.m2.m1[1] ^ p1279_g2[0], ~-0x3 - (6 - -6u),}, {~v45.m1[0x0L].m0[1u] ? p1279_f30(v43, 4l, (&p1279_g2[3])) : -(0L[v44.m1].m1[0x1ull]), v45.m3.m1[1L] * v45.m2.m0[0x0] * (q59->m1[0x0] - v43.m0[0]), (q59->m0[0] ^ q59->m0[1]) - (v45.m0.m0[0] <= (0x6u)),}}};
          v43 = *q59;
        }
        ck(((127 - v44.m3.m1[0x2] == v43.m0[0L] > 2[v44.m3.m1]) + (-189l & p1279_g2[3ull] ? 255l % (v44.m3.m0[1UL] | 1) : *q58 ? v45.m2.m1[0x1u] : *q58)));
      }
    }
    break;
  case 127ull:
    switch ((-(140737488355345) & v45.m2.m0[1l] ^ -(100L) >> (v45.m3.m0[1L] & 0x3f)) % ((long long)(0[v43.m0] * v45.m0.m1[0]) | 1) & 0x7) {
    case 0xffL:
      {
        p1279_sig9 *fp60 = (v44.m2.m0[0x0ull] ^ 4294967295) > (v43.m0[1] ^ v44.m2.m1[0]) ? p1279_f16 : p1279_f16;
        ck((fp60((struct p1279_s0){.m0 = {0xf8l << (v43.m1[0x1ull] & 63 & 31), (0LL[v44.m0.m0]) / ((p1279_g2[4UL] & (7)) + 2),}, .m1 = {(v45.m1[0x1ull].m1[0x0L]) & v44.m1[0].m0[0x1], 2l % (v43.m1[1LL] | 1),}}, (struct p1279_s0){.m1 = {0x4LL}, .m0 = {(-0x9l & 255) << (v45.m2.m1[0UL] & 0x1), 0x0L[p1279_g2]}})));
        ck(fp60 != 0);
      }
      p1279_g2[3] = (int)(v44.m2.m1[2LL] != p1279_g2[0x0L]);
    case 1LL:
      {
        ck((1[0x1l[v45.m1].m1] & 255) << (v44.m0.m0[0LL] * p1279_g2[1l] & 0x1));
      }
      break;
    case 2:
    case 7l:
    default:
      {
        register int v61 = (v45.m2.m0[0x1] ^ v45.m1[0].m1[2]) & v45.m0.m0[1l];
        struct p1279_s0 v62[7] = {{{0x4aaebb594a75b44cLL, v45.m2.m0[0] | (v43.m1[2L])}}, {{p1279_g2[0x3ull] != -0xe345}}};
      }
    }
    switch ((signed char)(v45.m1[1l].m0[0LL] ^ -15450466214959328310u || p1279_g1 ^ 0x2L)) {
    case 0 ... 2:
      {
        {
          p1279_sig9 *fp63 = (short)-v43.m1[1] ? p1279_f16 : p1279_f10;
          ck(fp63((struct p1279_s0){.m0 = {v45.m3.m1[0x0L], 0u[v44.m1[0u].m0] << (64191l & 3)}, .m1 = {v44.m2.m1[1] ? v43.m1[0] : v44.m3.m0[0x0u], ~1[v44.m0.m0], 0x43ull << (1UL)}}, ((struct p1279_s0){.m0 = {18014407099416576, -v45.m3.m0[0x0u]}, .m1 = {v44.m0.m0[0UL] - 103ull, (7l - 92u), 32768UL}})));
          ck(fp63 == p1279_f16);
        }
        v44 = v44;
      }
      break;
    case 0x7fffffffL:
      1[v45.m1[p1279_f30(v43, 9u, p1279_g2 + 4) & 0x1].m0] >>= 4294967295u & (31);
    case 255u:
      {
        p1279_sig22 *fp64 = ~v45.m1[0x1L].m1[0x1ull] ? p1279_f23 : p1279_f30;
        ck(fp64(v43, 2ull[v44.m1[0x0UL].m1] ^ 53299, p1279_g2));
        ck(fp64 == p1279_f23);
      }
      break;
    }
    break;
  case 19L:
  case 2147483647l:
    v44.m2.m1[(6032l) - (v45.m3.m0[1u]) & 0x1] = ~(v45.m2.m0[1ull] * v45.m0.m0[0x0u]);
    {
      p1279_sig9 *fp65 = p1279_f16(v43, v43) - (int)v45.m1[0u].m0[0] ? p1279_f16 : &p1279_f10;
      ck(fp65(v43, v43));
      ck(fp65 == p1279_f16);
    }
  case 5UL:
    {
      ck((p1279_tab41[0ull](v43, v45.m3.m1[0x1], p1279_g2 + 1)));
      switch (-52UL / 58 % (-6 % ((-32767ull & 7) + 3) | 1) % (1 % -8 * (v44.m1[0].m0[0x1] << ((3122761153013342622) & 0x1f & 15)) | 1) & 0x7) {
      case 3u:
        v45.m0.m0[2 >= 9997088828748373703UL] = (v44.m3.m1[0] >= v44.m3.m0[1LL]) - 0xc519 / 0x124c9aba6a908950;
        ck(35LL != (*p1279_tab21[1ull])(v43, v43));
      case 7L:
        {
          ck((*p1279_tab21[0LL])(((struct p1279_s0){.m1 = {v44.m2.m0[1l] * v44.m2.m0[1l] ? (13UL - 14054655906307302503ul) : 0x6dL + 1u, v45.m1[1].m1[0x1] < ((v45.m1[0x1l].m1[0x2]) == (v44.m1[0x1u].m0[0ull]))}}), (struct p1279_s0){.m0 = {((v45.m3.m1[1LL] ^ '0') & 255) << ((char)v43.m1[0] & 3),}}));
        }
        if (p1279_f30((struct p1279_s0){.m0 = {7 / 4L,}}, v44.m1[0x0LL].m0[0x0] * p1279_g2[3u], &p1279_g2[3])) break;
      case 1UL:
        ck(p1279_tab41[(v45.m0.m0[0x0l]) << (v43.m1[0x0LL] & (0x1)) & 0x1]((struct p1279_s0){.m0 = {(int)249l != -5 + (0x9L), (0x1LL[v45.m1[0x1ull].m1]) + (0x5ull) >> (-907ull > 6u)}, .m1 = {(v45.m0.m0[1L] == p1279_g2[0x1u]) / (v44.m2.m1[0LL] - (0L[v44.m0.m1]) | 1), (4611686018427912193L) - 16795091602421599903ul - 315148330, 0x3LL}}, v44.m2.m0[0LL] - p1279_g2[3LL] != v44.m3.m0[1], (p1279_g2 + 4)));
        break;
      case 2u:
      default:
        v44.m1[(v43.m0[1l]) & 0x1].m0[0x0LL] = v43.m0[0LL];
        v45 = v45;
        break;
      case 127UL:
        {
          {
            p1279_sig22 *fp66 = (v43.m0[1ull]) ? p1279_f30 : p1279_f35;
            ck(fp66((struct p1279_s0){.m1 = {8UL + v45.m3.m1[0UL], v43.m0[0] == v45.m1[1].m1[0x2LL]}}, v45.m3.m1[2LL] != -22, p1279_g2 + 1));
            ck(fp66 == p1279_f30);
          }
          ck((v45.m3.m0[0] & v45.m2.m0[0LL]) % ((p1279_tab21[2u](v43, (struct p1279_s0){.m0 = {v45.m3.m1[1], v44.m3.m1[0x2]}, .m1 = {v45.m3.m0[0x1ull],}})) | 1) ^ (0x9 / (0 | 1) ^ (5) + 1277460995));
        }
        break;
      }
    }
    break;
  case 6 ... 7:
    {
      unsigned long *q67 = &p1279_g2[p1279_f35((struct p1279_s0){.m0 = {v44.m0.m0[0x0], 38089829}, .m1 = {(p1279_g2[0x3ull])}}, v43.m0[0x1L], &p1279_g2[0]) & 3];
      ck(+((v45.m3.m1[0ull] ? v45.m0.m0[0x0L] : 0xe1UL) & p1279_g2[0]));
      {
        p1279_sig22 *fp68 = (117UL - 2ull[v45.m0.m1] - ((v45.m3.m1[1l]) ^ 0x1L[v43.m0])) ? p1279_f23 : p1279_f23;
        ck(fp68((struct p1279_s0){.m0 = {*q67 + v43.m0[0x1l]}, .m1 = {*q67 >> (*q67 & 0x3f), 0x1l[v45.m2.m0] == v44.m0.m0[0x1], *q67 ^ *q67,}}, (short)v45.m2.m0[1L], (&p1279_g2[0])));
        ck(fp68 != 0);
      }
      struct p1279_s1 v69 = {{{0x2[v44.m3.m1] - *q67, 256l,}}};
    }
    switch (p1279_f10((struct p1279_s0){}, (struct p1279_s0){.m1 = {v44.m2.m1[2L] ^ 0x0[v44.m3.m0], v45.m3.m0[0x1] << (1L[v45.m1].m0[0x1l] & 31 & 15)}}) - 0xecull * -0x10000020000 & (0x7)) {
    case 2L:
    case 0x3ull:
      v44 = (struct p1279_s1){.m2 = {{(v44.m1[0].m0[1LL] * 75ull - (v45.m3.m0[0u] - v45.m2.m1[0x2l]))}}};
      v43.m1[v43.m1[0u] >> (v44.m2.m1[1UL] & 0x1f) & 0x1] *= ((2[v45.m0.m1] >> (v43.m1[2] & 0x1f)) + 88u);
      break;
    default:
    case 0x80u:
      {
        unsigned long v70[2][4] = {{32768 + ('\xff'), v44.m3.m1[0ull] < (0x1UL[v45.m3.m0])}};
        p1279_g1++;
      }
      break;
    case 1L:
    case 255l:
      {
        ck((v44.m3.m1[1L] ? ((v45.m0.m1[1l]) & 255) << (v43.m0[0LL] & 3) : 0x12c364eUL % (v45.m1[0x1].m0[0L] | 1)) << (~v45.m3.m1[2ull] & v43.m0[1] != p1279_g2[4l]));
      }
    case 6 ... 8:
    case 0:
      {
        ck(+((135 | v44.m3.m1[1LL]) + (unsigned long)1LL[v45.m2.m0]));
        {
          struct p1279_s1 *q71 = &v44;
          ck(p1279_tab21[0x1l]((struct p1279_s0){.m0 = {(2[p1279_g2] == q71->m0.m1[0x1LL]) + (v43.m1[0] >= 0x0u), v43.m0[0x1l],}}, (struct p1279_s0){.m0 = {((0x4L) ^ 0x0[v43.m0]) + (v45.m0.m0[0x1] * v45.m0.m1[0x1UL]), 1564544872L / ((0x1L[v44.m0.m1] & 7) + 2) + (q71->m3.m1[0x1ull] <= v44.m3.m1[0])}}));
          v43.m1[41942 % ((0[v44.m3.m1] & (0x7)) + 2) & 1] = -v45.m2.m1[0l];
        }
      }
      break;
    }
    break;
  }
  return (struct p1279_s1){.m1 = {{{0x2dd3b4b8L,}}}, .m2 = {{v44.m2.m0[1] >> (v45.m3.m0[0] & 31),}, {v43.m1[0x0] - 0u}}, .m3 = {{v44.m0.m0[0ull] | v43.m1[0ull], p1279_g2[3] % (p1279_g1 | 1)}, {v44.m0.m1[0l] ^ p1279_g1, 0l[v44.m0.m0] >> 0u,}}};
}
static unsigned char p1279_f72(struct p1279_s0 *a73, short a74) {
  signed char v75 = (p1279_g2[1] | a73->m1[0x0ull]) < a73->m0[1ull] >> (a74 & 0x1f);
  *a73 = (struct p1279_s0){.m0 = {(0xad79 ^ 0x8000040000001UL) <= -1298579560u << ((0xffffffffL) & 0x0),}, .m1 = {7LL}};
  {
    struct p1279_s0 *q76 = a73;
    {
      struct p1279_s0 *q77 = a73;
      --q77->m1[0l];
      struct p1279_s0 v78[7] = {{{(a73->m0[0UL]), 31660 << (q77->m0[1] & (3)),}}, {{(long long)(q77->m1[0x0u]), 166L ^ v75}}, {{v75 + q76->m1[2],}, {(q76->m1[2]) % ((q76->m1[0x1L] & 0x7) + 2), a73->m1[0x0l] - q77->m1[0x2LL],}}, {{0xe747 + q77->m0[1LL]}}, {{(q77->m1[2])}, {0x7l, 0u[q76->m1]}}, {{-0x0L[q77->m1], a73->m0[0x0LL] & a73->m0[1]}}, {{(q77->m0[0]),}, {(0x7UL) - 17161241338865917178ull, q77->m0[0UL] ? a73->m1[2] : q76->m1[2u], +q76->m0[1]}}};
      ck((((v75 && (a74)) & (v78[6].m1[1UL] & v75)) % (p1279_f35((struct p1279_s0){.m0 = {v75, v78[1UL].m1[0LL],}, .m1 = {127l, 4[v78].m1[1LL], q76->m1[2]}}, 1l[q76->m0], p1279_g2 + 4) == 4002394226246824568l % ((p1279_g1 & 0x7) + 3) | 1)));
    }
    switch (((q76->m1[2] & 255) << ((a73->m1[2]) - q76->m1[0l] & 0x1f & 15)) % (32768) * ((~(q76->m1[2]) ^ (a74 | v75)) & 0x7fff) & (0x7)) {
    default:
    case 4:
      ck((*p1279_tab41[(char)v75 & 0x1])(*a73, (a73->m0[0LL] ^ q76->m0[0L]) % ((q76->m1[0x2] / (p1279_g2[1L] % 7 + 3)) | 1), p1279_g2));
      break;
    case 1l:
    case 7:
      {
        ck(~(p1279_f10((struct p1279_s0){}, (struct p1279_s0){.m0 = {(q76->m0[0])}, .m1 = {7L, 11UL,}}) + (1 - a74)));
        struct p1279_s1 v79 = {{{255u}, {('0' * 128u), q76->m1[0l] ? 3 : -194l}}, {{{q76->m0[1UL], p1279_g2[2] + v75}, {a73->m0[0UL] | v75, q76->m0[0x0l] - v75, p1279_g1}}, {{a73->m1[0x1], -(3ull) + (v75)}}}, {{((v75 & (0xff)) << (p1279_g2[2] & 0x3)), q76->m0[0x1L] >> (q76->m0[0ull] & 31)}, {a74 % ((q76->m0[1] & 7) + 2)}}};
      }
      break;
    }
    struct p1279_s1 v80[6] = {{{{3 % (a73->m0[0x1] | 1)}}, {{{(!a74), v75 < 1[a73->m1]}, {9 >> ((0x0ull[q76->m0]) & 0x1f), p1279_f23(*a73, 54070, (p1279_g2)), 8l}}, {{-21u << (0xffffull & 3),}, {0xafd875eba8188879l >> (a73->m1[0ull] & (63)),}}}}, {{{q76->m0[0] > -1UL, (65535u + p1279_g2[0x2]),}}, {{{1445498842}}}, {{q76->m0[0x1] << (q76->m0[0x1l] & 0x7), v75 * q76->m0[0x0]}}, {{((q76->m0[0UL]) - q76->m1[0x1])}, {1049710221UL ^ q76->m0[0x1], 0x2LL[a73->m1], q76->m0[1UL]}}}, {{{q76->m1[0UL] & (a74), p1279_f30((struct p1279_s0){.m1 = {v75}, .m0 = {v75, v75,}}, a73->m1[0x0l], &p1279_g2[4]),}, {1671949659, (v75 & 255) << (v75 & 3)}}, {{{~p1279_g1}, {a74 / ((a74 & 0x7) + 3), q76->m0[1u] == v75}}, {{~0xfLL}, {p1279_f23((struct p1279_s0){.m0 = {a73->m1[0x0], p1279_g1}, .m1 = {a73->m0[1],}}, a73->m1[1l], &p1279_g2[0])}},}, {{q76->m1[0x1] == v75, (q76->m1[0UL]) | (0x781e9ce8L),}, {~a73->m0[1ull], 0x4700ef5e722264c4}}}, {{{p1279_g1 && 0xa2L, (v75 - a74),}, {0x1[q76->m0] ^ 1918642748u, q76->m0[1ull] ^ 1[q76->m0], '\0' - 1330254085,}}}, {{{a74 ? a73->m1[0UL] : a74}}, {{{3792274541571066495u}, {0x0[q76->m1] ^ v75}}, {{77L - q76->m0[0], -12570244723541105554UL <= v75}},}}, {{{((0[q76->m0]) ? a74 : 1923083862UL), p1279_g2[3L],}, {(363967764) ? q76->m0[0u] : a74}}, {{{0, v75 >> (q76->m1[1] & 31),}}, {{q76->m0[1] << (a73->m1[0x1L] & 1),}}}, {{p1279_g2[0x0l] | p1279_g1}, {16442531617983818828u}}, {{0x1u[q76->m0] + a74}}}};
  }
  {
    struct p1279_s0 *q81 = a73;
    a73->m1[~q81->m0[0x1u] & 1] = 0x183993cdu;
  }
  return p1279_tab21[v75 >> ((a74) & 31) & 3]((*a73), *a73);
}
static void p1279_main(void) {
  ck(p1279_f23((struct p1279_s0){.m0 = {-1127063269ull << 8,}, .m1 = {2ull[p1279_g2], '\xff', p1279_g1 - p1279_g2[0u],}}, (p1279_g2[3L] + (-288230376151711872u)), p1279_g2 + 3));
  pt(1279, 1);
  ck(p1279_f23((struct p1279_s0){.m0 = {p1279_g2[1u] > (p1279_g1), 70368811286528 >> p1279_g2[0x2L] % 39}, .m1 = {(unsigned long long)p1279_g2[4]}}, p1279_g2[2LL] + 0x3UL[p1279_g2], p1279_g2));
  pt(1279, 2);
  ck(p1279_f23((struct p1279_s0){.m1 = {(p1279_g2[4]) ^ p1279_g2[4UL]}}, (p1279_g2[0x3l]) - p1279_g2[0x4u], p1279_g2 + 4));
  pt(1279, 3);
  struct p1279_s1 v82 = p1279_f42();
  pt(1279, 4);
  struct p1279_s1 v83 = p1279_f42();
  pt(1279, 5);
  ck(p1279_rec3(4, 72));
  ck(p1279_rec3(3, 23));
  pt(1279, 6);
  struct p1279_s1 v84 = {{{30 + '\0'}, {((int)v83.m2.m1[1LL])}}, {{{+v83.m0.m1[0l], 0x0u[v82.m1[0ull].m1] ^ v83.m1[0l].m0[0x1u],}},}, {{+0xdf01u}, {(0) ^ 0xaee6u, ('0' ^ (0x3)), p1279_g2[0x3]}}, {{(char)(v83.m2.m0[0L]), 0x3}}};
  pt(1279, 7);
  v83 = v82.m3.m1[2ull] ^ 7u ? v84 : v82;
  pt(1279, 8);
  {
    struct p1279_s1 *q85 = &v84;
    struct p1279_s0 v86 = {{p1279_g2[4LL] % ((p1279_g1 & 7) + 3), 0x2[v84.m3.m1] * q85->m2.m1[1UL]}};
    {
      p1279_sig22 *fp87 = ((unsigned char)10834 << ((36l & (0x1f)) & 0xf)) / (!q85->m3.m1[2ull] | 1) ? p1279_f23 : p1279_f30;
      ck(fp87(v86, (v86.m0[0]) - (0x8u), &p1279_g2[4]));
      ck(fp87 == p1279_f23);
    }
    signed char v88[3][5] = {{v86.m0[0x1L] > p1279_g2[3l], (v83.m3.m0[1UL] * q85->m3.m0[0x1L]), 0xffffffffu, v86.m0[0x0u] && v84.m0.m0[0x0l]}, {v86.m0[0u] - p1279_g1}, {2199023255554}};
  }
  pt(1279, 9);
  ck((v82.m1[1LL].m0[0x1] << (v83.m3.m1[0] & 0x3)) % (0x0UL > 127LL | 1) >> (0x1u[v84.m2.m0] >> (0u[v82.m0.m0] & 31) != (0x10000004000l ^ '\xff')));
  pt(1279, 10);
  ck(p1279_g1);
  for (int k0 = 0; k0 < 5; k0++) {
    ck(p1279_g2[k0]);
  }
  for (int k0 = 0; k0 < 2; k0++) {
    ck(v82.m0.m0[k0]);
  }
  for (int k0 = 0; k0 < 3; k0++) {
    ck(v82.m0.m1[k0]);
  }
  for (int k0 = 0; k0 < 2; k0++) {
    for (int k1 = 0; k1 < 2; k1++) {
      ck(v82.m1[k0].m0[k1]);
    }
    for (int k1 = 0; k1 < 3; k1++) {
      ck(v82.m1[k0].m1[k1]);
    }
  }
  for (int k0 = 0; k0 < 2; k0++) {
    ck(v82.m2.m0[k0]);
  }
  for (int k0 = 0; k0 < 3; k0++) {
    ck(v82.m2.m1[k0]);
  }
  for (int k0 = 0; k0 < 2; k0++) {
    ck(v82.m3.m0[k0]);
  }
  for (int k0 = 0; k0 < 3; k0++) {
    ck(v82.m3.m1[k0]);
  }
  for (int k0 = 0; k0 < 2; k0++) {
    ck(v83.m0.m0[k0]);
  }
  for (int k0 = 0; k0 < 3; k0++) {
    ck(v83.m0.m1[k0]);
  }
  for (int k0 = 0; k0 < 2; k0++) {
    for (int k1 = 0; k1 < 2; k1++) {
      ck(v83.m1[k0].m0[k1]);
    }
    for (int k1 = 0; k1 < 3; k1++) {
      ck(v83.m1[k0].m1[k1]);
    }
  }
  for (int k0 = 0; k0 < 2; k0++) {
    ck(v83.m2.m0[k0]);
  }
  for (int k0 = 0; k0 < 3; k0++) {
    ck(v83.m2.m1[k0]);
  }
  for (int k0 = 0; k0 < 2; k0++) {
    ck(v83.m3.m0[k0]);
  }
  for (int k0 = 0; k0 < 3; k0++) {
    ck(v83.m3.m1[k0]);
  }
  for (int k0 = 0; k0 < 2; k0++) {
    ck(v84.m0.m0[k0]);
  }
  for (int k0 = 0; k0 < 3; k0++) {
    ck(v84.m0.m1[k0]);
  }
  for (int k0 = 0; k0 < 2; k0++) {
    for (int k1 = 0; k1 < 2; k1++) {
      ck(v84.m1[k0].m0[k1]);
    }
    for (int k1 = 0; k1 < 3; k1++) {
      ck(v84.m1[k0].m1[k1]);
    }
  }
  for (int k0 = 0; k0 < 2; k0++) {
    ck(v84.m2.m0[k0]);
  }
  for (int k0 = 0; k0 < 3; k0++) {
    ck(v84.m2.m1[k0]);
  }
  for (int k0 = 0; k0 < 2; k0++) {
    ck(v84.m3.m0[k0]);
  }
  for (int k0 = 0; k0 < 3; k0++) {
    ck(v84.m3.m1[k0]);
  }
  pt(1279, 11);
}

/* seed 54259, family mix */
enum p54259_e0 : long { p54259_E0_0 = 362, p54259_E0_1, p54259_E0_2, p54259_E0_3 = 628, p54259_E0_4 };
enum p54259_e1 { p54259_E1_0 = 2, p54259_E1_1 = 12, p54259_E1_2 };
struct p54259_s0 { unsigned m0 : 30; signed char m1 : 2; unsigned long long m2; long long m3 : 5; };
struct __attribute__((packed)) p54259_s1 { unsigned long m0 : 8; int : 0; };
static struct p54259_s1 p54259_g1 = {.m0 = ('a' - (_Bool)0)};
struct p54259_s0 p54259_g2 = {250u - 2147483648L, p54259_E0_0};
static enum p54259_e0 p54259_g3[2] = {[0] = 0x17bd8da474e968, 2199027449856L};
static int p54259_va4(int n, ...) {
  va_list ap;
  int r = n;
  va_start(ap, n);
  for (int i = 0; i < n; i++) {
    switch (i % 2) {
    case 0: ck(va_arg(ap, long)); r ^= i; break;
    default: ck(va_arg(ap, int)); r ^= i; break;
    }
  }
  va_end(ap);
  return r;
}
static int p54259_va5(int n, ...) {
  va_list ap;
  int r = n;
  va_start(ap, n);
  for (int i = 0; i < n; i++) {
    switch (i % 4) {
    case 0: ck(va_arg(ap, unsigned)); r ^= i; break;
    case 1: ckd(va_arg(ap, double)); break;
    case 2: ck(va_arg(ap, long long)); r ^= i; break;
    default: ck(va_arg(ap, unsigned long)); r ^= i; break;
    }
  }
  va_end(ap);
  return r;
}
static unsigned p54259_rec6(int n, unsigned x) {
  struct p54259_s0 v7 = {.m3 = (x), .m1 = x != p54259_g3[1l]};
  x = n % ((n & (0x7)) + 3) ^ v7.m2;
  ck(p54259_va4(0));
  if (n <= 0) return p54259_g1.m0 & (0x7u | n);
  unsigned y = p54259_rec6(n - 1, ((-0xc2LL) ^ v7.m3) == (x ^ x));
  if (y & 1) y ^= p54259_rec6(n - 3, y);
  ck(y);
  return y ^ x;
}
long long p54259_f8(enum p54259_e1 a9, char a10) {
  struct p54259_s1 v11 = {.m0 = a9 << (a9 & 31)};
  _Bool v12 = 0x1cc5 - p54259_E1_0 ? -0x800000000000020L - (_Bool)1 : 0x66a9785568d6ebafUL >= 0x3;
  ck(p54259_va5(2, ((unsigned)(v12)), -(0.7 + p54259_E1_1)));
  for (unsigned short i13 = 0; i13 <= 1; ++i13) {
    p54259_g2.m0 = v11.m0 >= v12 + (33u);
    if ((13) * i13 - (9 & i13)) continue;
    ck(p54259_va5(4, (unsigned)v12, (float)0x400000400000001LL + (-0x7dd8 < -0xd4ull), (long long)((unsigned long)(0xc6feLL) >> v12), (unsigned long)((v11.m0 << i13) * ~a9)));
  }
  return 8ull * a9;
}
static unsigned char p54259_f14(enum p54259_e1 a15, enum p54259_e1 a16) {
  _Bool v17 = a15;
  if (p54259_f8(p54259_g1.m0, (p54259_g3[1UL] ? (_Bool)1 : a15) << (p54259_g2.m0 + (0x1[p54259_g3]) % 0x2000000000000001L & 0x1f))) {
    unsigned long v18 = (enum p54259_e1)-0xffffffff;
    v18 <<= a16 + p54259_g3[1] % 0x1a233207217e8ea5L + (p54259_g2.m3 - a16) & 0x3f;
  }
  p54259_g3[1l] ^= 239UL ^ 'a' ^ p54259_E1_1 - p54259_E1_1;
  ++a15;
  return (0xc > (0x100000000000004u) << v17) + (unsigned char)(p54259_E0_0 | v17);
}
static void p54259_main(void) {
  ck(p54259_f8((p54259_g3[0x0UL]) % 0x7c757c03 * (short)p54259_g3[0l], (p54259_E0_3 + p54259_g3[1] % 0x2000000000000001L)));
  pt(54259, 1);
  ck(p54259_f8(p54259_g1.m0 && 0x2708b9f5u, (unsigned)p54259_g3[0x0]));
  pt(54259, 2);
  ck(p54259_f8(1ull[p54259_g3] ? p54259_g3[0] : p54259_g2.m2, p54259_g2.m3 > (p54259_E1_2)));
  pt(54259, 3);
  ck(p54259_f14(p54259_g1.m0 + p54259_E0_3, p54259_g3[1]));
  pt(54259, 4);
  ck(p54259_f14(-(-65535L), 9379425400711666976ul + p54259_g2.m0));
  pt(54259, 5);
  ck(p54259_f14((p54259_g2.m0) - (p54259_g3[1LL] & 0x3fffffffffffffffL), p54259_g3[0x1] ^ 0x0[p54259_g3]));
  pt(54259, 6);
  ck(p54259_rec6(3, 7));
  ck(p54259_rec6(6, 99));
  pt(54259, 7);
  char v19 = ((p54259_g3[1LL] ^ 1L[p54259_g3]) & 2147483647) * p54259_E1_1;
  pt(54259, 8);
  struct p54259_s1 v20 = {.m0 = v19 >> (p54259_g1.m0 & (31))};
  pt(54259, 9);
  int v21 = ((v19 ^ 8UL) << (v19 != v19));
  pt(54259, 10);
  ck(p54259_g1.m0);
  ck(p54259_g2.m0);
  ck(p54259_g2.m1);
  ck(p54259_g2.m2);
  ck(p54259_g2.m3);
  for (int k0 = 0; k0 < 2; k0++) {
    ck(p54259_g3[k0]);
  }
  ck(v19);
  ck(v20.m0);
  ck(v21);
  pt(54259, 11);
}

int main(void) {
  h = 14695981039346656037ull; tr = 0; p559_main();
  h = 14695981039346656037ull; tr = 0; p1004_main();
  h = 14695981039346656037ull; tr = 0; p1035_main();
  h = 14695981039346656037ull; tr = 0; p1048_main();
  h = 14695981039346656037ull; tr = 0; p1107_main();
  h = 14695981039346656037ull; tr = 0; p1117_main();
  h = 14695981039346656037ull; tr = 0; p1201_main();
  h = 14695981039346656037ull; tr = 0; p1279_main();
  h = 14695981039346656037ull; tr = 0; p54259_main();
  return 0;
}
