/* Our own writing: a static float or double from a whole number or a wider floating value is rounded once, to its own format.
 * nobj-with: --hosted
 * nobj-mutant: rounded-twice
 * nobj-mutant: double-cut
 * nobj-mutant-arm64: rounded-twice
 * nobj-mutant-arm64: double-cut
 */
typedef long double L;
float f1 = 0x1.0000010000000002p0L, f2 = 0x1000001000000001L, f3 = 9007199791611905L, f4 = 0xffffff8000000001UL, f5 = -0x1000001000000001L; const float f6 = (__int128) 0x1000001000000001L << 20;
struct { float a, b; } st = { 9007199791611905L, 1 }; float list[3] = { 0x1000001000000001L, 0x1.000001p0, 0x1.000003p0 };
double d1 = 0x1.00000000000008001p0L, d2 = 0x20000000000001L, d3 = 0xfffffffffffff801UL, d4 = 0x1.00000000000018p0L; double d5 = (float) 0x1000001000000001L; double d6 = ((__int128) 1 << 100) + ((__int128) 1 << 47) + 1; double d7 = (unsigned __int128) -1;
float g1 = (double) 0x1000001000000001L, g2 = 1e-45L, g3 = 0x1.000001000000001p-126L, g4 = 0x1.8p-149L, g5 = 0x1.fffffefffffffffffffffp127L, g6 = -0x1.0000010000000002p0L; double h1 = 0x1.8p-1074L, h2 = 0x1.0000000000000801p-1022L;
_Bool b1 = 1; int i1 = 3.99999999999999999999L; unsigned long u1 = 18446744073709551615.0L; long n1 = -9223372036854775807.0L; L l1 = 0x1000001000000001L, l2 = 0.1f, l3 = 0.1, l4 = -0.0f, l5 = 0xffffffffffffffffUL; _Complex float cf = 0x1000001000000001L; _Complex double cd = 0x1.00000000000008001p0L;
double run1(void) { static float x = 0x1000001000000001L; return x; } float run2(void) { return 0x1000001000000001L; } float run3(void) { float z = 0x1.0000010000000002p0L; return z; }
double e1 = 16777217, e2 = 0x20000000000003L, e3 = 0x7ffffffffffffc01L;
/* the edges: past the largest, half the least, just above it */
float a1 = ~(unsigned __int128) 0, a2 = 0x1.0000000000000002p-150L, a3 = 0x1p-150L, a4 = -0x1.ffffffp127L, a5 = 0x1.fffffefffffffffffffffffp127L, a6 = -0x1.0000000000000000000001p-150L;
double c1 = 0x1.fffffffffffff8p1023L, c2 = 0x1.fffffffffffff7ffffffp1023L, c3 = 0x1p-1075L, c4 = 0x1.0000000000000001p-1075L, c5 = -0x1p-1080L, c6 = 0x1p1024L, c7 = 0x1.8p-1074L, c8 = 0x1.ffffffffffffffp-1023L;
float a7 = ((unsigned __int128) 0xffffff7fffffffffUL << 64) | 0xffffffffffffffffUL, a8 = (unsigned __int128) 0xffffff8000000000UL << 64;
/* constants of 128 bits, whole and floating */
L w1 = ((__int128) 1 << 100) + ((__int128) 1 << 36) + 1, w2 = -(((__int128) 1 << 120) + ((__int128) 3 << 6) + 1), w3 = ~(unsigned __int128) 0, w4 = ((__int128) 1 << 113) + 1, w5 = ((__int128) 1 << 113) + 3, w6 = (__int128) 0, w7 = (__int128) -7;
__int128 b_1 = 0x1.8p100, b_2 = -0x1.0000000000000002p90L, b_3 = -3.99L, b_4 = 0x1.23456789abcdef0123456789abcdp126L; unsigned __int128 b_5 = 0x1.8p127f, b_6 = 0x1.fffffffffffffffep127L;
L run4(void) { return ((__int128) 1 << 113) + 3; } __int128 run5(void) { return -0x1.0000000000000002p90L; }
struct { char c; float f; double d; } both = { 1, -0x1000001000000001L, 0x20000000000003L }; float m1 = -0x1.000000fffffffffep0L, m2 = 33554435u, m3 = 0x1000001000000000L; double m4 = -((__int128) 1 << 100) - ((__int128) 1 << 47);
