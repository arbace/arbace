/* ci-run verdict: exit 0. The initializers of objects of static storage that gcc 15.2 takes as constant, at file scope and in a block:
   numbers, addresses and their sums and differences, a const object's value and its members', builtins' calls, compound literals, what an
   operator leaves of an object it does not read. Those it refuses: test/c/refused/static-init.c. The values are gcc's own run's, an
   address' the same expression's at run time (c-silent-4-1223). Checks itself. */
#include <stdarg.h>
#include <stddef.h>
#include <stdio.h>
#include <string.h>
static const char *const want[] = {
  "0: 2", "1: 3", "2: 5", "3: 3", "4: b", "5: 2", "6: 1", "7: 2", "8: 62", "9: 62", "10: 2", "11: 1", "12: 1", "13: 1", "14: 1", "15: 1", "16: 1",
  "17: 1", "18: 1", "19: 1", "20: bc", "21: 1", "22: 1", "23: abc", "24: c", "25: 1", "26: 1", "27: 1", "28: 1", "29: 1", "30: 1", "31: 2", "32: 3",
  "33: 4", "34: 0", "35: 1", "36: 0", "37: 1", "38: 0", "39: 1", "40: 1", "41: 1", "42: 1", "43: 0", "44: 1", "45: 3", "46: 2", "47: 1", "48: 0",
  "49: 0", "50: 1", "51: 4", "52: 4", "53: 4", "54: 3", "55: 0x1.cp+1", "56: 0x1.4p+1", "57: 0x1.4p+2", "58: 0x1p+0", "59: 0x1p+1", "60: 1", "61: 2",
  "62: 0x1.5555555555555p-2", "63: inf", "64: nan", "65: ffffffff80000000", "66: 0x1.6a09e667f3bcdp+0", "67: inf", "68: nan",
  "69: 0x1.aed548f090ceep-1", "70: 0x1p+0", "71: 0x1p+3", "72: 2", "73: 0", "74: 1", "75: 2", "76: 3", "77: 3", "78: ffffffffffffffff",
  "79: ffffffffffffffff", "80: 3", "81: 1000000", "82: 3", "83: 4", "84: 1c", "85: 8", "86: 0", "87: 0", "88: 1", "89: 0", "90: 1 2 3 0 0",
  "91: 2 0 0 0 1", "92: 2 0 0 0 0", "93: 1 2 0 0 1", "94: 1 2 0 0 1", "95: 3 0 0 0 1", "96: 3", "97: 1", "98: 1", "99: 1", "100: 1", "101: 1",
  "102: 12 1 2", "103: 8 1 2", "104: 4 97 98", "105: 4 97 98", "106: 24", "107: 3", "108: 3fc00000", "109: 1", "110: 1", "111: 1", "112: 1", "113: 1",
  "114: 1", "115: 1", "116: 1", "117: 1", "118: 1", "119: 1", "120: 1", "121: 0x1p+0 0x1p+1", "122: 0x1.4p+1 0x1p+0", "123: 0x1p+0", "124: 3",
  "125: fffffffffffffffe", "126: fffffffffffffffc", "127: 7", "128: 1", "129: 3", "130: 0x1.4p+1", "131: 1", "132: 1", "133: 2c", "134: 1", "135: 0",
  "136: 1", "137: 0", "138: 1", "139: 4", "140: 1", "141: 1", "142: 1", "143: 1", "144: 1", "145: 1", "146: 1", "147: c", "148: 4", "149: 2", "150: 2",
  "151: 1", "152: 63", "153: 61", "154: 0x1.8p+0", "155: 0x1.4p+1", "156: 0x1.8p+0", "157: 0x1.8p+1", "158: 1", "159: 1", "160: 6", "161: 1", "162: 1",
  "163: 1", "164: 4", "165: 3", "166: fffffffffffffffb", "167: 0", "168: 0", "169: ffffffffffffffff", "170: 1", "171: 0", "172: 0", "173: 1", "174: 1",
  "175: 1", "176: 0", "177: 0", "178: 1", "179: 0", "180: 1", "181: 0", "182: 0", "183: 2", "184: 0", "185: 0", "186: 1", "187: 0", "188: 0", "189: 1",
  "190: 3", "191: 3", "192: 0", "193: 1", "194: 0", "195: ffffffffffffffff", "196: 0", "197: 0", "198: 1", "199: 1", "200: 0", "201: 1", "202: 1",
  "203: 1", "204: 3", "205: 0", "206: 0", "207: 0", "208: 0", "209: 0", "210: 1", "211: 1", "212: 1", "213: 1", "214: 0", "215: 8", "216: 1", "217: 0",
  "218: 1", "219: 0", "220: 0", "221: 1", "222: 1", "223: 1", "224: 1", "225: 1", "226: 1", "227: 1", "228: 8", "229: 8", "230: 10", "231: 10",
  "232: 10", "233: 0", "234: 1", "235: 10", "236: c", "237: 10", "238: 1", "239: 1", "240: 1", "241: 1", "242: 1", "243: 1", "244: 1", "245: 1",
  "246: 1", "247: 1", "248: 1", "249: 1", "250: 1", "251: 1", "252: 1", "253: 1", "254: 1", "255: 1", "256: 1", "257: 1", "258: 1", "259: 1", "260: 1",
  "261: bc", "262: c", "263: a", "264: 0", "265: abc", "266: abc", "267: bc", "268: bc", "269: 1", "270: 5", "271: 3", "272: 1", "273: 1", "274: c9",
  "275: 0x1.8p+1", "276: 0x1p+0", "277: 0x1p+1", "278: 0x1p+0", "279: 0x1p+0 0x1p+1", "280: 0x1p+0 -0x1p+1", "281: 0x1p+1 0x1p+2",
  "282: -0x0p+0 -0x1p+0", "283: 0x1p+0 0x0p+0", "284: 0x1p+0 0x1p+1", "285: 16 1 2", "286: 16 1 2", "287: 16 1 2", "288: 16 -1 -2", "289: 16 2 3",
  "290: 1", "291: 4", "292: 18", "293: 4", "294: 1", "295: 4", "296: 7fffffff", "297: 0", "298: 1", "299: 2", "300: 3", "301: 1", "302: 0", "303: 2",
  "304: 2", "305: 3", "306: 2", "307: 3", "308: 1", "309: 0", "310: 0", "311: 0", "312: 0", "313: 2", "314: 2", "315: 2", "316: 1", "317: 1", "318: 1",
  "319: 1", "320: 1", "321: 1", "322: 1", "323: 1", "324: 1", "325: 1", "326: 1", "327: 1", "328: 1", "329: 1", "330: 1", "331: 1", "332: 1",
  "333: 0x1.6a09e667f3bcdp+0", "334: 0x1.aed548f090ceep-1", "335: 3", "336: 3", "337: 3", "338: ffffffffffffffff", "339: 1", "340: 1", "341: 0",
  "342: 0", "343: 4", "344: 1", "345: 20", "346: 1c", "347: 201", "348: 0", "349: 3", "350: 1", "351: 0", "352: 0", "353: 1", "354: inf", "355: nan",
  "356: 0x1p+1", "357: 0x1p+1", "358: 0x1.4p+2", "359: -0x1.4p+2", "360: 0x1p+3", "361: 0x1.5bf0a8b145769p+1", "362: 0x1.4p+2", "363: 0x1.8p+1",
  "364: 0x1.8p+1 -0x1p+2", "365: 0x1p+1 0x1p+0", "366: 0x1p+0 0x1p+1", "367: 3", "368: 3", "369: 3", "370: 0", "371: 2", "372: 0", "373: 1", "374: 3",
  "375: 3", "376: 1 2 3 4 0", "377: 1 0 0 0 1", "378: 1 2 0 0 1", "379: 1 2 0 0 1", "380: 1 2 0 0 1", "381: 2 0 0 0 1", "382: 1 0 0 0 1", "383: 1",
  "384: 5", "385: 1 1", "386: 1 2", "387: 48", "388: 16", "389: 16", "390: 16", "391: 2 97 98", "392: 4 97 98",
  "393: 1 3 1 1 1 1 0 0 2",
  "394: 25 4 50 5 1 1 1 7 33 50 50 1 25 1 1 0 1 1 16 16 50 3 2 1 20 1 1 1 4 1 0 1 1 0.25 0 2 3",
  "395: 1 0",
  "396: 1 1 1 1 1 1 1 1 1 1 1 1",
  "397: 1 4 4 1 1 0 1 2 1 1 9 1 2 1 1 1",
};
static int line, bad;
static void out(const char *f, ...) { char b[300]; va_list a; va_start(a, f); vsnprintf(b, sizeof b, f, a); va_end(a);
  const char *w = line < (int)(sizeof want / sizeof *want) ? want[line] : ""; line++;
  if (strcmp(b, w)) { bad++; printf("%d: %s, not %s\n", line, b, w); } }
typedef __UINTPTR_TYPE__ up; typedef __SIZE_TYPE__ st; static int f(int x) { return x; } static int sf(int x) { return x + 1; } static int ei = 9; int gi = 1; const int ci = 2; static const int sci = 3; const volatile int cvi = 4; constexpr int kx = 5; int ar[4]; const int car[3] = {1, 2, 3}; struct S { int a, b[3]; struct S *n; } gs; const struct S cs = {1, {2}, 0}; int *gp = &gi; int *const cp = &gi; struct S arr[4]; const char str[] = "abc"; double gd = 1.5; const double cd = 2.5; enum E { E1 = 7 }; const float cf = 1.f; static inline int inl(void) { return 3; } union U { int i; float f; }; _Complex double gz; char *const ccp = "xyz"; const int *cip = car; const int cn = 3; _Thread_local int tl; static int fv(int x, ...) { return x; }
const int tci; const int *const cpi = &ci; const struct S *const csp = &cs; typedef int v4 __attribute__((vector_size(16))); const v4 cv4 = {1,2,3,4}; const _Complex double ccd = 1.0 + 2.0i; const double cda[2] = {1.5}; const union U cu = {3}; const long cl = (long)&gi; const _Bool cb = 1; int ga2[3][4]; int *pa[3]; const struct S csa[2] = {{1}}; struct B { unsigned b : 3; }; const struct B cbf = {5}; static void vf(void) { } typedef int FT(int); const unsigned char uc = 200; double sqrt(double); st strlen(const char *); int abs(int); double sin(double); int memcmp(const void *, const void *, st); char *strchr(const char *, int); int isdigit(int); int toupper(int); int printf(const char *, ...); void *malloc(st);
static int x0 = ci;
static int x2 = kx;
static int x4 = sci * 2 + kx;
static int x6 = cs.a;
static int x8 = "abc"[1];
static int x10 = *&ci;
static int* x12 = ar + 1;
static int* x14 = &gs.b[1];
static struct S* x16 = &arr[3];
static int* x18 = cp;
static char* x20 = "abc" + 1;
static char* x22 = ccp;
static const char* x24 = &str[2];
static up x26 = (up)&gi;
static up x28 = (up)&gi - 4;
static up x30 = (up)&gi & 1;
static long x32 = &ar[3] - ar;
static int x34 = &ar[1] == &gi;
static int x36 = &ar[1] == &ar[2];
static int x38 = !&gi;
static int x41 = &gi ? 1 : 2;
static int x43 = 0 && f(1);
static int x45 = 0 ? f(1) : 3;
static int x47 = gi ? 1 : 1;
static int x49 = gi - gi;
static int x51 = sizeof(f(1));
static int x53 = _Alignof(int);
static double x55 = 1.5 + 2;
static double x57 = cd * 2;
static double x59 = (double)ci;
static int x61 = (int)cd;
static double x63 = 1.0 / 0;
static double x66 = __builtin_sqrt(2.0);
static double x68 = __builtin_nan("");
static double x70 = __builtin_fabs(-1.0);
static int x72 = __builtin_popcount(5);
static int x74 = __builtin_constant_p(3);
static int x76 = __builtin_strlen("abc");
static int x78 = __builtin_strcmp("a", "b");
static int x80 = __builtin_expect(3, 1);
static int x82 = __builtin_abs(-3);
static int x84 = __builtin_clz(8);
static int x86 = __builtin_types_compatible_p(int, long);
static int x88 = __builtin_signbit(-1.0);
static struct S x90 = {1, {2, 3}, &gs};
static struct S x92 = {.n = &gs, .a = 1 + 1};
static struct S x94 = (struct S){1, {2}, 0};
static int x96 = (int){3};
static int* x97 = &(int){3};
static int* x98 = (int[]){1, 2, 3};
static int* x99 = (int[3]){1, 2} + 1;
static int* x100 = &(int[]){1, 2, 3}[1];
static struct S* x101 = &(struct S){1};
static int x102[] = {1, 2, ci};
static char x104[] = "abc";
static const char* x106[] = {"a", str, &str[1]};
static union U x108 = {.f = 1.5};
static int(* x110)(int) = &sf;
static int(* x112)(int) = 1 ? f : sf;
static void* x114 = f;
static void* x116 = (void *)1;
static void* x118 = &ei;
static void* x120 = (void *)((up)&gi + 8);
static _Complex double x122 = cd + 1.0i;
static int x126 = ~sci;
static long long x128 = (long long)&gi;
static float x130 = cd;
static _Bool x132 = cd;
static int x134 = &gs == &gs;
static int x136 = "a" == "a";
static int x138 = &ar[1] - ar;
static up x140 = (up)(ar + 1);
static int* x142 = ar - 1;
static int* x144 = &1[ar];
static int* x146 = ci + ar;
static unsigned long x148 = sizeof ar / sizeof ar[0];
static int x150 = cs.a + 1;
static int x152 = "abc"[ci];
static _Decimal64 x154 = 1.5dd;
static _Float16 x156 = 1.5;
static int x158 = 1.5 > 1;
static int x160 = kx + cs.a;
static int* x162 = nullptr;
static int x164 = cn == 3 ? 4 : gi;
static unsigned _BitInt(70) x166 = (unsigned _BitInt(70))~0ull * 5;
static int x168 = gi ^ gi;
static int x170 = gi == gi;
static int x172 = gi < gi;
static int x174 = gi <= gi;
static int x176 = gi % 1;
static int x178 = gi || 1;
static int x180 = 1 || gi;
static int x182 = 0 / gi;
static int x184 = (gi & 1) >> 1;
static unsigned x186 = (unsigned)gi >= 0u;
static int x188 = (unsigned char)gi < 0;
static int x190 = gi - gi + 3;
static int x192 = (gi, 0) * 0;
static int x194 = gi + gi - 2 * gi;
static int x196 = gi == gi + 1;
static int x198 = &ar[0] == ar;
static int x200 = &gi && 0;
static int x202 = gi || &gi;
static int x204 = &gi ? 3 : gi;
static int x206 = f == sf;
static up x208 = (up)&gi & 3;
static up x210 = (up)&gi / 1;
static up x212 = (up)&gi | 0;
static up x214 = (up)&gi - (up)&gi;
static up x216 = (up)&gi + ci;
static up x218 = (up)&gi != 0;
static up x220 = ((up)&gi) * 0;
static long x222 = (long)(char *)&gi + 1;
static long x224 = (long)(int *)(up)&gi;
static int x226 = (int)(long)(void *)3;
static long x228 = (char *)&ar[3] - (char *)&ar[1];
static long x230 = (long)&gs.n - (long)&gs;
static int x232 = (int)((char *)&gs.n - (char *)&gs);
static _Bool x234 = (void *)4;
static int x236 = (int)(long)&((struct S *)0)->b[2];
static int* x238 = &((struct S *)0)->b[1];
static int* x240 = &((struct S *)&ar)[1].a;
static int* x242 = &csp->b[1];
static const int* x244 = csp->b;
static const int* x246 = cpi + 1;
static const int* x248 = &*cpi;
static int* x250 = &(&gs)->b[1];
static int* x252 = ga2[1];
static int* x254 = *(ga2 + 1);
static int** x256 = &pa[1];
static int(* x258)[4] = ga2;
static int(* x260)[4] = ga2 + 1;
static const char* x262 = "abc" + ci;
static const char* x264 = 0 ? "a" : 0;
static const char* x265 = (char[]){"abc"};
static const char* x267 = strchr("abc", 'b');
static int x269 = cb;
static int x271 = cu.i;
static int x273 = (&csa[0])->a;
static double x275 = cda[0] * 2;
static double x277 = __imag__ ccd;
static _Complex double x279 = ccd;
static _Complex double x281 = ccd * 2.0;
static _Complex double x283 = 1;
static v4 x285 = {1, 2, 3, 4};
static v4 x287 = cv4;
static v4 x289 = cv4 + 1;
static int x291 = sizeof(gi++);
static int x293 = _Alignof(gi);
static int x295 = (int)(1.5 + cd);
static unsigned x297 = (unsigned)-1.5;
static int x300 = 0 ? gi++ : 3;
static int x302 = 0 && (gi = 3);
static int x304 = (int)(1 ? 2 : f(1));
static int x306 = +ci;
static int x308 = !0;
static int x310 = !cd;
static int x312 = !"abc";
static int x314 = cd ? 2 : gi;
static FT* x316 = f;
static FT* x318 = **f;
static FT* x320 = (FT *)&gi;
static void* x322 = vf;
static void* x324 = (void *)-1;
static void* x326 = gi ? (void *)0 : (void *)0;
static void* x328 = &*(int *)16;
static void* x329 = &(int){1};
static void* x330 = &gs.n;
static void* x332 = gs.b;
static double x334 = sin(1.0);
static int x336 = strlen(str);
static int x338 = memcmp("ab", "ac", 2);
static int x340 = __builtin_isdigit('3');
static int x342 = __builtin_isgreater(1.0, 2.0);
static int x344 = __builtin_parity(7);
static int x346 = __builtin_clzg(8u);
static int x349 = __builtin_expect_with_probability(3, 1, .5);
static int x351 = __builtin_constant_p(&gi);
static int x353 = __builtin_constant_p(1 ? 2 : gi);
static double x355 = __builtin_nans("");
static double x357 = __builtin_fmod(5.0, 3.0);
static double x359 = __builtin_copysign(5.0, -3.0);
static double x361 = __builtin_exp(1.0);
static double x362 = __builtin_cabs(3.0 + 4.0i);
static _Complex double x364 = __builtin_conj(3.0 + 4.0i);
static _Complex double x366 = __builtin_complex(1.0, 2.0);
static long x368 = __builtin_labs(-3l);
static int x370 = __builtin_strncmp("ab", "ac", 1);
static int x372 = __builtin_strcmp(str, "abc");
static int x374 = {3};
static struct S x376 = {1, 2, 3, 4, &gs};
static struct S x378 = *&cs;
static struct S x380 = gi ? cs : cs;
static struct S x381 = (struct S){.a = ci};
static struct S x382 = (const struct S){1};
static struct B x384 = cbf;
static struct S x386[] = {(struct S){1}, {2}};
static int* x388[] = {(int[]){1, 2}, &gi};
static long x390[] = {&ar[2] - ar, sizeof gs};
static char x392[] = (char[]){"abc"};
int main(void) {
 out("0: %llx", (unsigned long long)x0);
 { static int x1 = sci; out("1: %llx", (unsigned long long)x1); }
 out("2: %llx", (unsigned long long)x2);
 { static int x3 = ci + 1; out("3: %llx", (unsigned long long)x3); }
 out("4: %llx", (unsigned long long)x4);
 { static int x5 = car[1]; out("5: %llx", (unsigned long long)x5); }
 out("6: %llx", (unsigned long long)x6);
 { static int x7 = cs.b[0]; out("7: %llx", (unsigned long long)x7); }
 out("8: %llx", (unsigned long long)x8);
 { static int x9 = str[1]; out("9: %llx", (unsigned long long)x9); }
 out("10: %llx", (unsigned long long)x10);
 { static int* x11 = &ar[2]; out("11: %d", ({ int* w = &ar[2]; x11 == w; })); }
 out("12: %d", ({ int* w = ar + 1; x12 == w; }));
 { static int* x13 = &ar[ci]; out("13: %d", ({ int* w = &ar[ci]; x13 == w; })); }
 out("14: %d", ({ int* w = &gs.b[1]; x14 == w; }));
 { static int* x15 = gs.b + 1; out("15: %d", ({ int* w = gs.b + 1; x15 == w; })); }
 out("16: %d", ({ struct S* w = &arr[3]; x16 == w; }));
 { static int* x17 = &arr[3].b[2]; out("17: %d", ({ int* w = &arr[3].b[2]; x17 == w; })); }
 out("18: %d", ({ int* w = cp; x18 == w; }));
 { static int* x19 = cp + 1; out("19: %d", ({ int* w = cp + 1; x19 == w; })); }
 out("20: %.3s", x20);
 { static char* x21 = (char *)&gi + 1; out("21: %d", x21 != 0); }
 out("22: %d", x22 != 0);
 { static const char* x23 = str; out("23: %.3s", x23); }
 out("24: %.3s", x24);
 { static long x25 = (long)&gi; out("25: %d", ({ long w = (long)&gi; x25 == w; })); }
 out("26: %d", ({ up w = (up)&gi; x26 == w; }));
 { static up x27 = (up)&gi + 4; out("27: %d", ({ up w = (up)&gi + 4; x27 == w; })); }
 out("28: %d", ({ up w = (up)&gi - 4; x28 == w; }));
 { static up x29 = 4 + (up)&gi; out("29: %d", ({ up w = 4 + (up)&gi; x29 == w; })); }
 out("30: %d", ({ up w = (up)&gi & 1; x30 == w; }));
 { static long x31 = &ar[3] - &ar[1]; out("31: %llx", (unsigned long long)x31); }
 out("32: %llx", (unsigned long long)x32);
 { static long x33 = (char *)&gs.b - (char *)&gs; out("33: %llx", (unsigned long long)x33); }
 out("34: %llx", (unsigned long long)x34);
 { static int x35 = &ar[1] != 0; out("35: %llx", (unsigned long long)x35); }
 out("36: %llx", (unsigned long long)x36);
 { static int x37 = &ar[1] < &ar[2]; out("37: %llx", (unsigned long long)x37); }
 out("38: %llx", (unsigned long long)x38);
 { static int x39 = !!ar; out("39: %llx", (unsigned long long)x39); }
 { static int x40 = (_Bool)&gi; out("40: %llx", (unsigned long long)x40); }
 out("41: %llx", (unsigned long long)x41);
 { static int x42 = &gi && 1; out("42: %llx", (unsigned long long)x42); }
 out("43: %llx", (unsigned long long)x43);
 { static int x44 = 1 || f(1); out("44: %llx", (unsigned long long)x44); }
 out("45: %llx", (unsigned long long)x45);
 { static int x46 = 1 ? 2 : f(1); out("46: %llx", (unsigned long long)x46); }
 out("47: %llx", (unsigned long long)x47);
 { static int x48 = gi * 0; out("48: %llx", (unsigned long long)x48); }
 out("49: %llx", (unsigned long long)x49);
 { static int x50 = 0 * gi + 1; out("50: %llx", (unsigned long long)x50); }
 out("51: %llx", (unsigned long long)x51);
 { static int x52 = sizeof gi; out("52: %llx", (unsigned long long)x52); }
 out("53: %llx", (unsigned long long)x53);
 { static int x54 = _Generic(gi, int: 3); out("54: %llx", (unsigned long long)x54); }
 out("55: %a", (double)x55);
 { static double x56 = cd; out("56: %a", (double)x56); }
 out("57: %a", (double)x57);
 { static double x58 = cf; out("58: %a", (double)x58); }
 out("59: %a", (double)x59);
 { static int x60 = (int)1.5; out("60: %llx", (unsigned long long)x60); }
 out("61: %llx", (unsigned long long)x61);
 { static double x62 = 1.0 / 3; out("62: %a", (double)x62); }
 out("63: %a", (double)x63);
 { static double x64 = 0.0 / 0; out("64: %a", (double)x64); }
 { static int x65 = 2147483647 + 1; out("65: %llx", (unsigned long long)x65); }
 out("66: %a", (double)x66);
 { static double x67 = __builtin_inf(); out("67: %a", (double)x67); }
 out("68: %a", (double)x68);
 { static double x69 = __builtin_sin(1.0); out("69: %a", (double)x69); }
 out("70: %a", (double)x70);
 { static double x71 = __builtin_pow(2.0, 3.0); out("71: %a", (double)x71); }
 out("72: %llx", (unsigned long long)x72);
 { static int x73 = __builtin_constant_p(gi); out("73: %llx", (unsigned long long)x73); }
 out("74: %llx", (unsigned long long)x74);
 { static int x75 = __builtin_choose_expr(1, 2, gi); out("75: %llx", (unsigned long long)x75); }
 out("76: %llx", (unsigned long long)x76);
 { static int x77 = __builtin_strlen(str); out("77: %llx", (unsigned long long)x77); }
 out("78: %llx", (unsigned long long)x78);
 { static int x79 = __builtin_memcmp("a", "b", 1); out("79: %llx", (unsigned long long)x79); }
 out("80: %llx", (unsigned long long)x80);
 { static int x81 = __builtin_bswap32(1); out("81: %llx", (unsigned long long)x81); }
 out("82: %llx", (unsigned long long)x82);
 { static int x83 = __builtin_ffs(8); out("83: %llx", (unsigned long long)x83); }
 out("84: %llx", (unsigned long long)x84);
 { static int x85 = __builtin_offsetof(struct S, b[1]); out("85: %llx", (unsigned long long)x85); }
 out("86: %llx", (unsigned long long)x86);
 { static int x87 = __builtin_isnan(1.0); out("87: %llx", (unsigned long long)x87); }
 out("88: %llx", (unsigned long long)x88);
 { static int x89 = __builtin_add_overflow_p(1, 2, 0); out("89: %llx", (unsigned long long)x89); }
 out("90: %d %d %d %d %d", x90.a, x90.b[0], x90.b[1], x90.b[2], !x90.n);
 { static struct S x91 = {ci}; out("91: %d %d %d %d %d", x91.a, x91.b[0], x91.b[1], x91.b[2], !x91.n); }
 out("92: %d %d %d %d %d", x92.a, x92.b[0], x92.b[1], x92.b[2], !x92.n);
 { static struct S x93 = cs; out("93: %d %d %d %d %d", x93.a, x93.b[0], x93.b[1], x93.b[2], !x93.n); }
 out("94: %d %d %d %d %d", x94.a, x94.b[0], x94.b[1], x94.b[2], !x94.n);
 { static struct S x95 = {.a = (int){3}}; out("95: %d %d %d %d %d", x95.a, x95.b[0], x95.b[1], x95.b[2], !x95.n); }
 out("96: %llx", (unsigned long long)x96);
 out("97: %d", x97 != 0);
 out("98: %d", x98 != 0);
 out("99: %d", x99 != 0);
 out("100: %d", x100 != 0);
 out("101: %d", x101 != 0);
 out("102: %d %d %d", (int)sizeof x102, x102[0], x102[1]);
 { static int x103[] = (int[]){1, 2}; out("103: %d %d %d", (int)sizeof x103, x103[0], x103[1]); }
 out("104: %d %d %d", (int)sizeof x104, x104[0], x104[1]);
 { static char x105[] = {"abc"}; out("105: %d %d %d", (int)sizeof x105, x105[0], x105[1]); }
 out("106: %d", (int)sizeof x106);
 { static union U x107 = {3}; out("107: %x", x107.i); }
 out("108: %x", x108.i);
 { static int(* x109)(int) = f; out("109: %d", ({ int(* w)(int) = f; x109 == w; })); }
 out("110: %d", ({ int(* w)(int) = &sf; x110 == w; }));
 { static int(* x111)(int) = *f; out("111: %d", ({ int(* w)(int) = *f; x111 == w; })); }
 out("112: %d", ({ int(* w)(int) = 1 ? f : sf; x112 == w; }));
 { static int(* x113)(int) = 0; out("113: %d", ({ int(* w)(int) = 0; x113 == w; })); }
 out("114: %d", ({ void* w = f; x114 == w; }));
 { static void* x115 = (void *)0; out("115: %d", ({ void* w = (void *)0; x115 == w; })); }
 out("116: %d", ({ void* w = (void *)1; x116 == w; }));
 { static void* x117 = &gp; out("117: %d", ({ void* w = &gp; x117 == w; })); }
 out("118: %d", ({ void* w = &ei; x118 == w; }));
 { static void* x119 = (void *)(up)&gi; out("119: %d", ({ void* w = (void *)(up)&gi; x119 == w; })); }
 out("120: %d", ({ void* w = (void *)((up)&gi + 8); x120 == w; }));
 { static _Complex double x121 = 1.0 + 2.0i; out("121: %a %a", (double)__real__ x121, (double)__imag__ x121); }
 out("122: %a %a", (double)__real__ x122, (double)__imag__ x122);
 { static double x123 = __real__ (1.0 + 2.0i); out("123: %a", (double)x123); }
 { static int x124 = ({ 3; }); out("124: %llx", (unsigned long long)x124); }
 { static int x125 = -ci; out("125: %llx", (unsigned long long)x125); }
 out("126: %llx", (unsigned long long)x126);
 { static int x127 = E1; out("127: %llx", (unsigned long long)x127); }
 out("128: %d", ({ long long w = (long long)&gi; x128 == w; }));
 { static __int128 x129 = 3; out("129: %llx", (unsigned long long)x129); }
 out("130: %a", (double)x130);
 { static _Bool x131 = 2; out("131: %llx", (unsigned long long)x131); }
 out("132: %llx", (unsigned long long)x132);
 { static char x133 = 300; out("133: %llx", (unsigned long long)x133); }
 out("134: %llx", (unsigned long long)x134);
 { static int x135 = &gs == 0; out("135: %llx", (unsigned long long)x135); }
 out("136: %llx", (unsigned long long)x136);
 { static int x137 = "a" == 0; out("137: %llx", (unsigned long long)x137); }
 out("138: %llx", (unsigned long long)x138);
 { static long x139 = (long)&ar[1] - (long)ar; out("139: %llx", (unsigned long long)x139); }
 out("140: %d", ({ up w = (up)(ar + 1); x140 == w; }));
 { static int* x141 = (int *)((char *)ar + 4); out("141: %d", ({ int* w = (int *)((char *)ar + 4); x141 == w; })); }
 out("142: %d", ({ int* w = ar - 1; x142 == w; }));
 { static int* x143 = 1 + ar; out("143: %d", ({ int* w = 1 + ar; x143 == w; })); }
 out("144: %d", ({ int* w = &1[ar]; x144 == w; }));
 { static int* x145 = &car[2] - 1; out("145: %d", ({ int* w = &car[2] - 1; x145 == w; })); }
 out("146: %d", ({ int* w = ci + ar; x146 == w; }));
 { static int x147 = sizeof(struct { int a[3]; }); out("147: %llx", (unsigned long long)x147); }
 out("148: %llx", (unsigned long long)x148);
 { static int x149 = car[0] + 1; out("149: %llx", (unsigned long long)x149); }
 out("150: %llx", (unsigned long long)x150);
 { static int x151 = (&cs)->a; out("151: %llx", (unsigned long long)x151); }
 out("152: %llx", (unsigned long long)x152);
 { static int x153 = L'a'; out("153: %llx", (unsigned long long)x153); }
 out("154: %a", (double)x154);
 { static _Decimal64 x155 = 1.5dd + 1; out("155: %a", (double)x155); }
 out("156: %a", (double)x156);
 { static long double x157 = 1.5L * 2; out("157: %a", (double)x157); }
 out("158: %llx", (unsigned long long)x158);
 { static int x159 = cd > 1; out("159: %llx", (unsigned long long)x159); }
 out("160: %llx", (unsigned long long)x160);
 { static int x161 = nullptr == 0; out("161: %llx", (unsigned long long)x161); }
 out("162: %d", ({ int* w = nullptr; x162 == w; }));
 { static int* x163 = 1 ? &gi : gp; out("163: %d", ({ int* w = 1 ? &gi : gp; x163 == w; })); }
 out("164: %llx", (unsigned long long)x164);
 { static _BitInt(40) x165 = 3wb; out("165: %llx", (unsigned long long)x165); }
 out("166: %llx", (unsigned long long)x166);
 { static int x167 = gi & 0; out("167: %llx", (unsigned long long)x167); }
 out("168: %llx", (unsigned long long)x168);
 { static int x169 = gi | -1; out("169: %llx", (unsigned long long)x169); }
 out("170: %llx", (unsigned long long)x170);
 { static int x171 = gi != gi; out("171: %llx", (unsigned long long)x171); }
 out("172: %llx", (unsigned long long)x172);
 { static int x173 = gi >= gi; out("173: %llx", (unsigned long long)x173); }
 out("174: %llx", (unsigned long long)x174);
 { static int x175 = gi / gi; out("175: %llx", (unsigned long long)x175); }
 out("176: %llx", (unsigned long long)x176);
 { static int x177 = gi % gi; out("177: %llx", (unsigned long long)x177); }
 out("178: %llx", (unsigned long long)x178);
 { static int x179 = gi && 0; out("179: %llx", (unsigned long long)x179); }
 out("180: %llx", (unsigned long long)x180);
 { static int x181 = 0 && gi; out("181: %llx", (unsigned long long)x181); }
 out("182: %llx", (unsigned long long)x182);
 { static int x183 = gi ? 2 : 2; out("183: %llx", (unsigned long long)x183); }
 out("184: %llx", (unsigned long long)x184);
 { static int x185 = (gi & 1) == 2; out("185: %llx", (unsigned long long)x185); }
 out("186: %llx", (unsigned long long)x186);
 { static int x187 = (unsigned char)gi > 300; out("187: %llx", (unsigned long long)x187); }
 out("188: %llx", (unsigned long long)x188);
 { static int x189 = (gi & 7) < 8; out("189: %llx", (unsigned long long)x189); }
 out("190: %llx", (unsigned long long)x190);
 { static int x191 = (gi * 0) + 3; out("191: %llx", (unsigned long long)x191); }
 out("192: %llx", (unsigned long long)x192);
 { static int x193 = gi + 1 - gi; out("193: %llx", (unsigned long long)x193); }
 out("194: %llx", (unsigned long long)x194);
 { static int x195 = gi - (gi + 1); out("195: %llx", (unsigned long long)x195); }
 out("196: %llx", (unsigned long long)x196);
 { static int x197 = &gi == &gs.a; out("197: %llx", (unsigned long long)x197); }
 out("198: %llx", (unsigned long long)x198);
 { static int x199 = &gi > 0; out("199: %llx", (unsigned long long)x199); }
 out("200: %llx", (unsigned long long)x200);
 { static int x201 = &gi || gi; out("201: %llx", (unsigned long long)x201); }
 out("202: %llx", (unsigned long long)x202);
 { static int x203 = !!&gi; out("203: %llx", (unsigned long long)x203); }
 out("204: %llx", (unsigned long long)x204);
 { static int x205 = f == 0; out("205: %llx", (unsigned long long)x205); }
 out("206: %llx", (unsigned long long)x206);
 { static int x207 = f != &f; out("207: %llx", (unsigned long long)x207); }
 out("208: %llx", (unsigned long long)x208);
 { static up x209 = (up)&gi % 4; out("209: %llx", (unsigned long long)x209); }
 out("210: %d", ({ up w = (up)&gi / 1; x210 == w; }));
 { static up x211 = (up)&gi * 1; out("211: %d", ({ up w = (up)&gi * 1; x211 == w; })); }
 out("212: %d", ({ up w = (up)&gi | 0; x212 == w; }));
 { static up x213 = (up)&gi + 0; out("213: %d", ({ up w = (up)&gi + 0; x213 == w; })); }
 out("214: %llx", (unsigned long long)x214);
 { static up x215 = (up)&ar[3] - (up)&ar[1]; out("215: %llx", (unsigned long long)x215); }
 out("216: %d", ({ up w = (up)&gi + ci; x216 == w; }));
 { static up x217 = (up)&gi == 0; out("217: %llx", (unsigned long long)x217); }
 out("218: %llx", (unsigned long long)x218);
 { static up x219 = ((up)&gi + 4) & 3; out("219: %llx", (unsigned long long)x219); }
 out("220: %llx", (unsigned long long)x220);
 { static up x221 = (up)f + 1; out("221: %d", ({ up w = (up)f + 1; x221 == w; })); }
 out("222: %d", ({ long w = (long)(char *)&gi + 1; x222 == w; }));
 { static unsigned long long x223 = (up)&gi; out("223: %d", ({ unsigned long long w = (up)&gi; x223 == w; })); }
 out("224: %d", ({ long w = (long)(int *)(up)&gi; x224 == w; }));
 { static long x225 = (long)(void *)3; out("225: %d", ({ long w = (long)(void *)3; x225 == w; })); }
 out("226: %d", ({ int w = (int)(long)(void *)3; x226 == w; }));
 { static int x227 = (long)(void *)3; out("227: %d", ({ int w = (long)(void *)3; x227 == w; })); }
 out("228: %llx", (unsigned long long)x228);
 { static long x229 = (long)&ar[3] - (long)&ar[1]; out("229: %llx", (unsigned long long)x229); }
 out("230: %llx", (unsigned long long)x230);
 { static int x231 = (int)((long)&gs.n - (long)&gs); out("231: %llx", (unsigned long long)x231); }
 out("232: %llx", (unsigned long long)x232);
 { static _Bool x233 = (void *)0; out("233: %llx", (unsigned long long)x233); }
 out("234: %llx", (unsigned long long)x234);
 { static int x235 = (up)&((struct S *)0)->n; out("235: %llx", (unsigned long long)x235); }
 out("236: %llx", (unsigned long long)x236);
 { static int x237 = (char *)&((struct S *)0)->n - (char *)0; out("237: %llx", (unsigned long long)x237); }
 out("238: %d", ({ int* w = &((struct S *)0)->b[1]; x238 == w; }));
 { static int* x239 = &((struct S *)&gs)->b[1]; out("239: %d", ({ int* w = &((struct S *)&gs)->b[1]; x239 == w; })); }
 out("240: %d", ({ int* w = &((struct S *)&ar)[1].a; x240 == w; }));
 { static int* x241 = &(*&gs).a; out("241: %d", ({ int* w = &(*&gs).a; x241 == w; })); }
 out("242: %d", ({ int* w = &csp->b[1]; x242 == w; }));
 { static const int* x243 = &csp->b[1]; out("243: %d", ({ const int* w = &csp->b[1]; x243 == w; })); }
 out("244: %d", ({ const int* w = csp->b; x244 == w; }));
 { static const int* x245 = cpi; out("245: %d", ({ const int* w = cpi; x245 == w; })); }
 out("246: %d", ({ const int* w = cpi + 1; x246 == w; }));
 { static const int* x247 = &cpi[1]; out("247: %d", ({ const int* w = &cpi[1]; x247 == w; })); }
 out("248: %d", ({ const int* w = &*cpi; x248 == w; }));
 { static int* x249 = (&gs)->b; out("249: %d", ({ int* w = (&gs)->b; x249 == w; })); }
 out("250: %d", ({ int* w = &(&gs)->b[1]; x250 == w; }));
 { static int* x251 = *ga2; out("251: %d", ({ int* w = *ga2; x251 == w; })); }
 out("252: %d", ({ int* w = ga2[1]; x252 == w; }));
 { static int* x253 = &ga2[1][2]; out("253: %d", ({ int* w = &ga2[1][2]; x253 == w; })); }
 out("254: %d", ({ int* w = *(ga2 + 1); x254 == w; }));
 { static int* x255 = *ga2 + 1; out("255: %d", ({ int* w = *ga2 + 1; x255 == w; })); }
 out("256: %d", ({ int** w = &pa[1]; x256 == w; }));
 { static int** x257 = pa; out("257: %d", ({ int** w = pa; x257 == w; })); }
 out("258: %d", ({ int(* w)[4] = ga2; x258 == w; }));
 { static int(* x259)[4] = &ga2[1]; out("259: %d", ({ int(* w)[4] = &ga2[1]; x259 == w; })); }
 out("260: %d", ({ int(* w)[4] = ga2 + 1; x260 == w; }));
 { static const char* x261 = &"abc"[1]; out("261: %.3s", x261); }
 out("262: %.3s", x262);
 { static const char* x263 = 1 ? "a" : "b"; out("263: %.3s", x263); }
 out("264: %d", x264 != 0);
 out("265: %.3s", x265);
 { static const char* x266 = &*"abc"; out("266: %.3s", x266); }
 out("267: %.3s", x267);
 { static const char* x268 = __builtin_strchr("abc", 'b'); out("268: %.3s", x268); }
 out("269: %llx", (unsigned long long)x269);
 { static int x270 = cbf.b; out("270: %llx", (unsigned long long)x270); }
 out("271: %llx", (unsigned long long)x271);
 { static int x272 = csa[0].a; out("272: %llx", (unsigned long long)x272); }
 out("273: %llx", (unsigned long long)x273);
 { static int x274 = uc + 1; out("274: %llx", (unsigned long long)x274); }
 out("275: %a", (double)x275);
 { static double x276 = __real__ ccd; out("276: %a", (double)x276); }
 out("277: %a", (double)x277);
 { static double x278 = ~(1.0 + 2.0i); out("278: %a", (double)x278); }
 out("279: %a %a", (double)__real__ x279, (double)__imag__ x279);
 { static _Complex double x280 = ~ccd; out("280: %a %a", (double)__real__ x280, (double)__imag__ x280); }
 out("281: %a %a", (double)__real__ x281, (double)__imag__ x281);
 { static _Complex double x282 = -1.0i; out("282: %a %a", (double)__real__ x282, (double)__imag__ x282); }
 out("283: %a %a", (double)__real__ x283, (double)__imag__ x283);
 { static _Complex int x284 = 1 + 2i; out("284: %a %a", (double)__real__ x284, (double)__imag__ x284); }
 out("285: %d %d %d", (int)sizeof x285, x285[0], x285[1]);
 { static v4 x286 = (v4){1, 2, 3, 4}; out("286: %d %d %d", (int)sizeof x286, x286[0], x286[1]); }
 out("287: %d %d %d", (int)sizeof x287, x287[0], x287[1]);
 { static v4 x288 = -cv4; out("288: %d %d %d", (int)sizeof x288, x288[0], x288[1]); }
 out("289: %d %d %d", (int)sizeof x289, x289[0], x289[1]);
 { static int x290 = sizeof(vf()); out("290: %llx", (unsigned long long)x290); }
 out("291: %llx", (unsigned long long)x291);
 { static int x292 = sizeof(struct S); out("292: %llx", (unsigned long long)x292); }
 out("293: %llx", (unsigned long long)x293);
 { static int x294 = (void *)0 == 0; out("294: %llx", (unsigned long long)x294); }
 out("295: %llx", (unsigned long long)x295);
 { static int x296 = (int)1e30; out("296: %llx", (unsigned long long)x296); }
 out("297: %llx", (unsigned long long)x297);
 { static int x298 = __builtin_classify_type(gi); out("298: %llx", (unsigned long long)x298); }
 { static int x299 = 1 ? 2 : (gi, 3); out("299: %llx", (unsigned long long)x299); }
 out("300: %llx", (unsigned long long)x300);
 { static int x301 = 1 || gi++; out("301: %llx", (unsigned long long)x301); }
 out("302: %llx", (unsigned long long)x302);
 { static int x303 = 1 ? 2 : (gi = 3); out("303: %llx", (unsigned long long)x303); }
 out("304: %llx", (unsigned long long)x304);
 { static int x305 = ((((3)))); out("305: %llx", (unsigned long long)x305); }
 out("306: %llx", (unsigned long long)x306);
 { static int x307 = -(-3); out("307: %llx", (unsigned long long)x307); }
 out("308: %llx", (unsigned long long)x308);
 { static int x309 = !1.5; out("309: %llx", (unsigned long long)x309); }
 out("310: %llx", (unsigned long long)x310);
 { static int x311 = "abc" == 0; out("311: %llx", (unsigned long long)x311); }
 out("312: %llx", (unsigned long long)x312);
 { static int x313 = 1.5 ? 2 : 3; out("313: %llx", (unsigned long long)x313); }
 out("314: %llx", (unsigned long long)x314);
 { static int x315 = gd ? 2 : 2; out("315: %llx", (unsigned long long)x315); }
 out("316: %d", ({ FT* w = f; x316 == w; }));
 { static FT* x317 = &f; out("317: %d", ({ FT* w = &f; x317 == w; })); }
 out("318: %d", ({ FT* w = **f; x318 == w; }));
 { static FT* x319 = (FT *)vf; out("319: %d", ({ FT* w = (FT *)vf; x319 == w; })); }
 out("320: %d", ({ FT* w = (FT *)&gi; x320 == w; }));
 { static FT* x321 = (FT *)(up)4096; out("321: %d", ({ FT* w = (FT *)(up)4096; x321 == w; })); }
 out("322: %d", ({ void* w = vf; x322 == w; }));
 { static void* x323 = (char *)vf + 1; out("323: %d", ({ void* w = (char *)vf + 1; x323 == w; })); }
 out("324: %d", ({ void* w = (void *)-1; x324 == w; }));
 { static void* x325 = (void *)ci; out("325: %d", ({ void* w = (void *)ci; x325 == w; })); }
 out("326: %d", ({ void* w = gi ? (void *)0 : (void *)0; x326 == w; }));
 { static void* x327 = &*(int *)0; out("327: %d", ({ void* w = &*(int *)0; x327 == w; })); }
 out("328: %d", ({ void* w = &*(int *)16; x328 == w; }));
 out("329: %d", x329 != 0);
 out("330: %d", ({ void* w = &gs.n; x330 == w; }));
 { static void* x331 = &gs; out("331: %d", ({ void* w = &gs; x331 == w; })); }
 out("332: %d", ({ void* w = gs.b; x332 == w; }));
 { static double x333 = sqrt(2.0); out("333: %a", (double)x333); }
 out("334: %a", (double)x334);
 { static int x335 = strlen("abc"); out("335: %llx", (unsigned long long)x335); }
 out("336: %llx", (unsigned long long)x336);
 { static int x337 = abs(-3); out("337: %llx", (unsigned long long)x337); }
 out("338: %llx", (unsigned long long)x338);
 { static int x339 = isdigit('3'); out("339: %llx", (unsigned long long)x339); }
 out("340: %llx", (unsigned long long)x340);
 { static int x341 = __builtin_isinf(1.0); out("341: %llx", (unsigned long long)x341); }
 out("342: %llx", (unsigned long long)x342);
 { static int x343 = __builtin_fpclassify(0, 1, 4, 3, 2, 1.0); out("343: %llx", (unsigned long long)x343); }
 out("344: %llx", (unsigned long long)x344);
 { static int x345 = __builtin_ctz(0); out("345: %llx", (unsigned long long)x345); }
 out("346: %llx", (unsigned long long)x346);
 { static int x347 = __builtin_bswap16(258); out("347: %llx", (unsigned long long)x347); }
 { static int x348 = __builtin_mul_overflow_p(1, 2, 0); out("348: %llx", (unsigned long long)x348); }
 out("349: %llx", (unsigned long long)x349);
 { static int x350 = __builtin_constant_p("abc"); out("350: %llx", (unsigned long long)x350); }
 out("351: %llx", (unsigned long long)x351);
 { static int x352 = __builtin_constant_p(f(1)); out("352: %llx", (unsigned long long)x352); }
 out("353: %llx", (unsigned long long)x353);
 { static double x354 = __builtin_huge_val(); out("354: %a", (double)x354); }
 out("355: %a", (double)x355);
 { static double x356 = __builtin_floor(2.5); out("356: %a", (double)x356); }
 out("357: %a", (double)x357);
 { static double x358 = __builtin_fmax(5.0, 3.0); out("358: %a", (double)x358); }
 out("359: %a", (double)x359);
 { static double x360 = __builtin_ldexp(1.0, 3); out("360: %a", (double)x360); }
 out("361: %a", (double)x361);
 out("362: %a", (double)x362);
 { static double x363 = __builtin_creal(3.0 + 4.0i); out("363: %a", (double)x363); }
 out("364: %a %a", (double)__real__ x364, (double)__imag__ x364);
 { static _Complex double x365 = __builtin_csqrt(3.0 + 4.0i); out("365: %a %a", (double)__real__ x365, (double)__imag__ x365); }
 out("366: %a %a", (double)__real__ x366, (double)__imag__ x366);
 { static long x367 = __builtin_lround(2.5); out("367: %llx", (unsigned long long)x367); }
 out("368: %llx", (unsigned long long)x368);
 { static int x369 = __builtin_ilogb(8.0); out("369: %llx", (unsigned long long)x369); }
 out("370: %llx", (unsigned long long)x370);
 { static int x371 = __builtin_strcspn("abc", "c"); out("371: %llx", (unsigned long long)x371); }
 out("372: %llx", (unsigned long long)x372);
 { static int x373 = __atomic_always_lock_free(4, 0); out("373: %llx", (unsigned long long)x373); }
 out("374: %llx", (unsigned long long)x374);
 { static int x375 = {{3}}; out("375: %llx", (unsigned long long)x375); }
 out("376: %d %d %d %d %d", x376.a, x376.b[0], x376.b[1], x376.b[2], !x376.n);
 { static struct S x377 = csa[0]; out("377: %d %d %d %d %d", x377.a, x377.b[0], x377.b[1], x377.b[2], !x377.n); }
 out("378: %d %d %d %d %d", x378.a, x378.b[0], x378.b[1], x378.b[2], !x378.n);
 { static struct S x379 = 1 ? cs : cs; out("379: %d %d %d %d %d", x379.a, x379.b[0], x379.b[1], x379.b[2], !x379.n); }
 out("380: %d %d %d %d %d", x380.a, x380.b[0], x380.b[1], x380.b[2], !x380.n);
 out("381: %d %d %d %d %d", x381.a, x381.b[0], x381.b[1], x381.b[2], !x381.n);
 out("382: %d %d %d %d %d", x382.a, x382.b[0], x382.b[1], x382.b[2], !x382.n);
 { static struct B x383 = {9}; out("383: %d", x383.b); }
 out("384: %d", x384.b);
 { static struct S x385[] = {cs, cs}; out("385: %d %d", x385[0].a, x385[1].a); }
 out("386: %d %d", x386[0].a, x386[1].a);
 { static int* x387[] = {&gi, &ar[1], ar, 0, (void *)0, gs.b}; out("387: %d", (int)sizeof x387); }
 out("388: %d", (int)sizeof x388);
 { static long x389[] = {(long)&gi, (up)&ar[1]}; out("389: %d", (int)sizeof x389); }
 out("390: %d", (int)sizeof x390);
 { static char x391[] = {"abc"[0], str[1]}; out("391: %d %d %d", (int)sizeof x391, x391[0], x391[1]); }
 out("392: %d %d %d", (int)sizeof x392, x392[0], x392[1]);
 { static int a = &"Foobar"[1] - &"Foobar"[0], b = "Foobar" + 3 - "Foobar", c = &L"ab"[1] - &L"ab"[0], d = "ab" == "ab", e = "ab" != "cd", f = "ab" < "ab" + 1,
   g = u8"ab" - (const unsigned char *)"ab", h = "ab" "c" - "abc", i = __func__ + 2 - __func__; out("393: %d %d %d %d %d %d %d %d %d", a, b, c, d, e, f, g, h, i); }
 { struct S { int a; int v[2]; long w : 40; }; static const struct S cs = {4, {5, 6}, 9}; static int gi = 3; static const int ca[2] = {8, 2}; static int arr[4];
   static int a1 = 100 / cs.a; static int a2 = 100 % cs.v[1]; static int a3 = 100 / ca[1]; static int a4 = cs.a ? 5 : gi;
   static int a5 = __builtin_popcount(7) || 1; static int a6 = "abc"[1] || 0; static int a7 = "abc"[1] || 1; static int a8 = __builtin_strlen("abc") ? 7 : f(1);
   static int a9 = 100 / __builtin_strlen("abc"); static int b1 = 100 / (int)__builtin_fabs(-2.0); static int b2 = 100 / (&arr[3] - &arr[1]); static int b3 = (int)__builtin_sqrt(16.0) % 3;
   static int b4 = 100 / (int)(sizeof(arr) / sizeof(arr[0])); static int b5 = 1.5 || __builtin_inf(); static int b6 = __builtin_inf() && 1.5; static int b7 = (__builtin_clz(8) - 28) && sizeof(int);
   static int b8 = &gi && 1; static int b9 = ((char *)&((struct S *)0)->v - (char *)0) || 1; static int c1 = 64 / __builtin_offsetof(struct S, v); static int c2 = 64 / ((unsigned long)&((struct S *)0)->v);
   static int c3 = 100 / (int)2.5; static int c4 = 2.5 ? 3 : gi; static int c5 = (double)cs.a / 2; static int c6 = 100 / (int)'a';
   static int c7 = 100 / (__builtin_ffs(8) + 1); static int c9 = 3 && &gi && &arr[1] && "abc"; static int d1 = __builtin_nan("") || 0; static int d2 = !__builtin_strlen("");
   static int d3 = __builtin_strlen("") ? gi : 4; static int d4 = 7 / (3 > 2 ? cs.a : 1); static int d5 = 7 / cs.w; static int d6 = (cs.a == 4) ? 1 : f(2);
   static int d7 = (cs.a == 4 && ca[0] == 8) || f(2); static double d8 = 1.0 / cs.a; static double d9 = 1.0 / __builtin_inf(); static int e1[2] = { [0] = 10 / cs.a, 7 / ca[1] };
   out("394: %d %d %d %d %d %d %d %d %d %d %d %d %d %d %d %d %d %d %d %d %d %d %d %d %d %d %d %d %d %d %d %d %d %g %g %d %d", a1, a2, a3, a4, a5, a6, a7, a8, a9, b1, b2, b3, b4, b5, b6, b7, b8, b9, c1, c2, c3, c4, c5, c6, c7, c9, d1, d2, d3, d4, d5, d6, d7, d8, d9, e1[0], e1[1]); }
 { static int x395 = __builtin_strlen("abc") || f(1), y395 = __builtin_popcount(0) && f(1); out("395: %d %d", x395, y395); }
 { struct F { int k; _Bool b; }; static int o0[2], o1, o2, o3[2], o4[2], o5, o6[2], o7[2], o8[2]; /* gcc takes an object's address so once, the next time not */
   static struct F a = {1, o0}, b[2] = {{2, &o1}, {.b = main}}; static _Bool c = &o2, d = o3 + 0, e = (_Bool)"a", g = (_Bool)(o4 + 1), h = __func__, i = (void *)&o5, j[2] = {&*o6, &o7},
   k = !!(o8 + 1); out("396: %d %d %d %d %d %d %d %d %d %d %d %d", a.b, b[0].b, b[1].b, c, d, e, g, h, i, j[0], j[1], k); }
 { static const int late = -3; static const struct { short days; float fee; } loan = {14, 2.5f}; static const _Complex double pair = 2.0; /* a number read under a comparison or a condition in a builtin's argument */
   static int a = __builtin_abs(late < 0), b = __builtin_abs(late < 0 ? -4 : late), c = __builtin_abs((late == -3) - 5), d = __builtin_popcount(loan.days > 7), e = __builtin_ffs(late + 4 == 1),
   f = __builtin_abs(!late), g = __builtin_abs(late && 1), h = __builtin_abs((late || 0) + (loan.fee > 2.f)), i = __builtin_abs((char)(car[2] == 3)), j = __builtin_abs(pair == 2.0),
   k = 9 * __builtin_abs(__builtin_abs(late < 0) == 1), l = __builtin_expect(late < 0, 1), m = __builtin_strlen(late < 0 ? "no" : "yes"), n = __builtin_abs(ar == ar ? late < ci : 0);
   static double o = __builtin_fabs(late < 0); static struct { int p; } q[2] = {[1] = {__builtin_clz(loan.days == 14) - 30}};
   out("397: %d %d %d %d %d %d %d %d %d %d %d %d %d %d %g %d", a, b, c, d, e, f, g, h, i, j, k, l, m, n, o, q[1].p); }
 return bad ? 1 : 0; }
