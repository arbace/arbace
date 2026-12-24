/* A parameter of each scalar type that stands in memory, since the function takes its address: its type stands in core.code's
   :params, and the names' table must know each (engine-silent-1224; aa3f's reading: _Float16 was refused, "f16" is no param).
   flat-sample: on ci and on the evaluator. gcc 15.2 -O0 and -O2: 0. Status 0, or the number of the function that differs. */
#define P(n, t, v, w) __attribute__((noinline)) static int f##n(int k, t a, double d, t b) { t *p = &a, *q = &b; *p = *p + *q; return k != n || d != 2.5 || a != (t)(w) || b != (t)(v); }
P(1, _Float16, 1.5f16, 3) P(2, float, 1.25f, 2.5) P(3, double, 1e300, 2e300) P(4, long double, 1e4000L, 2e4000L) P(5, _Float128, 0.5f128, 1)
P(6, _Decimal32, 1.1df, 2.2df) P(7, _Decimal64, 1.1dd, 2.2dd) P(8, _Decimal128, 1.1dl, 2.2dl)
P(9, signed char, -100, 56) P(10, unsigned char, 200, 144) P(11, short, -30000, 5536) P(12, unsigned short, 60000, 54464)
P(13, int, -7, -14) P(14, unsigned, 3000000000u, 1705032704) P(15, long, 1L << 40, 1L << 41) P(16, unsigned long, 1UL << 63, 0)
P(17, _Bool, 1, 1) P(18, __int128, (__int128)1 << 100, (__int128)1 << 101) P(19, _BitInt(7), -20, -40) P(20, unsigned _BitInt(23), 5000000, 1611392)
P(21, _BitInt(64), 1LL << 61, 1LL << 62) P(22, _BitInt(65), 5, 10) P(23, unsigned _BitInt(300), 7, 14) P(24, _Complex float, 1, 2) P(25, _Complex double, 1, 2)
__attribute__((noinline)) static int f26(int k, char *a, const int *b) { char **p = &a; const int **q = &b; ++*p; ++*q; return k != 26 || *a != 'b' || *b != 6; }
struct s { short x; double y; }; struct l { long a[4]; };
__attribute__((noinline)) static int f27(int k, struct s a, struct l b) { struct s *p = &a; struct l *q = &b; p->x++; q->a[3]++; return k != 27 || a.x != 2 || a.y != 0.5 || b.a[3] != 5 || b.a[0] != 1; }
#define C(n, v) if (f##n(n, v, 2.5, v)) return n;
int main(void) {
  static const int i[2] = {5, 6};
  C(1, 1.5f16) C(2, 1.25f) C(3, 1e300) C(4, 1e4000L) C(5, 0.5f128) C(6, 1.1df) C(7, 1.1dd) C(8, 1.1dl) C(9, -100) C(10, 200) C(11, -30000) C(12, 60000)
  C(13, -7) C(14, 3000000000u) C(15, 1L << 40) C(16, 1UL << 63) C(17, 1) C(18, (__int128)1 << 100) C(19, -20) C(20, 5000000) C(21, 1LL << 61) C(22, 5) C(23, 7)
  C(24, 1) C(25, 1) if (f26(26, "ab", i)) return 26;
  struct s s = {1, 0.5}; struct l l = {{1, 2, 3, 4}}; if (f27(27, s, l)) return 27;
  return 0;
}
