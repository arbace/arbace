/* In how many bits a bit-field wider than int is compared and reckoned with, by gcc's rule, and what c2r makes of it: each row of TESTS is one expression of such fields. One file:
     -DPROGRAM       the program round the functions; it prints what each row gives for each of the numbers in `rows`
     -DASK=0         the functions, each row's number itself
     -DASK=1, 2      a call that gcc only warns of, made where the row holds, or where it does not (c2r with C2R_LEAVE=1: a row it does not decide stays in C)
     -DASK=4, 5      the same with `s->s != 77 &&`, which always holds, before the row, by which c2r reads it as a condition
     -DASK=3         the size of a block whose length hangs on the row, as the running program knows it (gcc at -O2)
   Written from C's rules and gcc's documents of bit-fields alone. Arbace's own. */
struct wide { unsigned long u : 40; long l : 40; unsigned long v : 33; long m : 50; unsigned long f : 63; unsigned s : 12; };
#define TESTS(T) \
  /* an int, an unsigned int beside the field: in the field's own bits */ \
  T(1, s->u == -1) T(2, s->u > -2) T(3, s->l == -1) T(4, s->l < -5) T(5, s->u == 5) T(6, -1 < s->u) T(7, s->u == -1u) T(8, s->l == -1u) T(9, s->v == -1) T(10, s->f == -1) T(11, s->m == -1) T(12, s->l < 5u) \
  /* a long, an unsigned long: in these 64 */ \
  T(13, s->u == -1L) T(14, s->l == -1L) T(15, s->u < 0x10000000001) T(16, -0x8000000001 < s->l) T(17, s->u == -1UL) T(18, s->l == -1UL) T(19, s->u > -1L) T(20, s->l < 0x8000000000) T(21, s->u != 0x1000000000005) T(22, s->l == q) T(23, s->u == q) T(24, s->u == (unsigned long)q) T(25, s->f == -1L) \
  /* two fields: the wider one's; of one width the unsigned one's */ \
  T(26, s->u == s->v) T(27, s->u < s->l) T(28, s->m < s->u) T(29, s->l == s->u) T(30, s->m == s->l) T(31, s->u > s->f) T(32, s->u == s->s) T(33, s->l < s->v) \
  /* arithmetic, in the bits of its own operands */ \
  T(34, s->u + 1 == 0) T(35, s->u + 1L == 0) T(36, s->u + 1L == 0x10000000000) T(37, s->u - 1 == -1) T(38, s->u - 6 > 0) T(39, s->u - s->v) T(40, s->u + s->l) T(41, s->u + s->u > s->u) T(42, s->v + s->v) T(43, s->v + s->u) T(44, s->u * s->u) T(45, s->u * 3) T(46, s->u / -1) T(47, s->u % -3) T(48, s->l / 2) T(49, s->l % 4) T(50, s->u - q) T(51, s->u + 1u) T(52, s->u - 1 > s->u) \
  T(53, -s->u) T(54, -s->u == 1) T(55, ~s->u == 0) T(56, ~s->u) T(57, -s->l) T(58, ~s->l) T(59, +s->u == -1) T(60, !s->u) T(61, -s->v < s->v) \
  T(62, s->u << 8) T(63, s->u << 8 >> 32) T(64, s->u << 8 >> 8 == s->u) T(65, s->l >> 39) T(66, s->u >> 4 << 4) T(67, s->u >> 39) T(68, 1L << (s->u & 7)) T(69, (s->u << 1) + 1) T(70, s->u + 0UL << 8) \
  T(71, s->u & -2) T(72, s->u | -1) T(73, s->u ^ -1) T(74, (s->u ^ -1) == 0) T(75, s->u & 0xff) T(76, s->l & s->u) T(77, (s->l | s->v) == -1) \
  /* the arms of ?:, and what passes a number on */ \
  T(78, (q ? -1 : s->u) == -1) T(79, (q ? s->u : -1) == 0xffffffffff) T(80, (q ? s->u : -1L) == -1L) T(81, (q ? s->l : 5u)) T(82, (q ? s->l : s->u) == -1) T(83, (q ? s->v : s->u) == -1) T(84, (1 ? -1 : s->u) == 0xffffffffff) T(85, (q ?: s->u) == -1) \
  T(86, (0, s->u) == -1) T(87, ({ s->u; }) == -1) T(88, (long)s->u == -1) T(89, (int)s->u == -1) T(90, (long)(s->u + 1)) T(91, (unsigned long)(s->l - 1)) T(92, handed(s->u + 1)) T(93, handed(s->l)) T(94, s->u && s->l) T(95, (s->u == -1) + (s->l == -1) * 2) T(96, __builtin_expect(s->u == -1, 0)) \
  /* what an assignment gives: the field's number, in its own bits */ \
  T(97, (s->u = q) == -1) T(98, (s->u = q)) T(99, (s->l = q)) T(100, (s->l = q) < 0) T(101, (s->u += 1) == 0) T(102, (s->u -= 1) == -1) T(103, (s->u += q)) T(104, (s->u *= 3)) T(105, (s->u /= -2)) T(106, (s->u %= -3)) T(107, (s->u <<= 8) >> 32) T(108, (s->u >>= 1)) T(109, (s->u |= -2) == -1) T(110, (s->u ^= -1)) \
  T(111, ++s->u) T(112, ++s->u == 0) T(113, s->u++) T(114, --s->u == -1) T(115, s->u-- == 0) T(116, (s->v = s->u)) T(117, (s->v = s->u) == s->u) T(118, (s->u = s->v = q)) T(119, (s->u = q) + 1 == 0) T(120, (s->l = s->u) == s->u) T(121, (s->u -= s->v) > s->v) \
  /* a switch's number */ \
  T(122, ({ long r = 0; switch (s->u) { case -1: r = 1; break; case 0xfffffffffe: r = 2; break; case 5: r = 3; } r; })) T(123, ({ long r = 0; switch (s->l) { case -1: r = 1; break; case 0 ... 5: r = 2; } r; })) T(124, ({ long r = 0; switch (s->u + 1) { case 0: r = 1; break; case 6: r = 2; } r; })) \
  /* through a local of the wider type */ \
  T(125, ({ unsigned long n = s->u; n == -1; })) T(126, ({ unsigned long n = s->u - 1; n == -1; })) T(127, ({ long n = s->l; n == -1; })) T(128, ({ unsigned long n = s->u; n + 1 == 0; })) T(129, ({ int n = s->u; n == -1; })) \
  /* 128 bits */ \
  T(130, s->u == (__int128)-1) T(131, s->l == (__int128)-1) T(132, s->l == (unsigned __int128)-1) T(133, s->u < (__int128)0x10000000001) T(134, -(__int128)0x8000000001 < s->l) T(135, s->u + (__int128)1 == 0) T(136, s->u + (__int128)1 == 0x10000000000) \
  /* what a field holds once a number is put into it that has more bits, in an object of the function's own, a constant one, one behind a pointer; the last with a field no wider than int */ \
  T(137, ({ struct wide w = { .u = 0x10000000005 }; w.u == 5; })) T(138, ({ struct wide w = { .u = 0x10000000005 }; w.u; })) T(139, ({ struct wide w; w.u = -1; w.u == -1; })) T(140, ({ struct wide w; w.u = -1; w.u; })) \
  T(141, ({ struct wide w; w.l = 0x8000000000; w.l < 0; })) T(142, ({ struct wide w; w.l = 0xffffffffff; w.l; })) T(143, ({ struct wide w = { .u = -1 }; w.u++; w.u; })) T(144, ({ struct wide w = { .u = -1 }; w.u += 6; w.u == 5; })) T(145, ({ struct wide w = { .l = 0x7fffffffff }; w.l = w.l + 1L; w.l < 0; })) \
  T(146, big.u == -1) T(147, big.u) T(148, big.l) T(149, big.l == -1) T(150, big.v == 5) T(151, big.m < 0) T(152, big.f + 1 == 0) T(153, held(&big)) T(154, held(&(struct wide){ .u = 0x20000000005 })) \
  T(155, (s->u = 0x10000000005, s->u == 5)) T(156, (s->u = 0x10000000005, s->u)) T(157, (s->l = 0x8000000005, s->l < 0)) T(158, big.s) T(159, big.s == 5) T(160, ({ struct wide w; w.s = -1; w.s; })) T(161, ({ struct wide w; w.s = 0x1005; w.s == 5; })) T(162, ({ struct wide w = { .s = 0xfff }; w.s++; w.s == 0; })) \
  T(163, ({ struct wide w = { .u = q }; w.u == q; })) T(164, ({ struct wide w = big; w.u + 1 == 0; })) T(165, (big.u == -1 ? s->u : s->l)) T(166, ({ long r = 0; switch (big.u) { case -1: r = 1; break; case 5: r = 2; } r; }))
extern void told(int) __attribute__((__warning__("told")));
extern char *take(unsigned long) __attribute__((__alloc_size__(1), __malloc__));
extern long handed(long);
#define CP(e) __builtin_constant_p(e)
#ifndef PROGRAM
static const struct wide big = { .u = -1, .l = 0xffffffffff, .v = 0x200000005, .m = 0x2000000000000, .f = -1, .s = 0x1005 };
static inline int held(const struct wide *w) { return w->u == 5 ? 1 : w->u == -1 ? 2 : 3; }
#if ASK == 0
#define T(n, e) long f##n(struct wide *s, long q) { return e; }
#elif ASK == 1
#define T(n, e) long f##n(struct wide *s, long q) { int t = !!(e); if ((CP(q) | 1) && t) told(n); return t; }
#elif ASK == 2
#define T(n, e) long f##n(struct wide *s, long q) { int t = !!(e); if ((CP(q) | 1) && !t) told(n); return t; }
#elif ASK == 4
#define T(n, e) long f##n(struct wide *s, long q) { int t = s->s != 77 && (e); if ((CP(q) | 1) && t) told(n); return t; }
#elif ASK == 5
#define T(n, e) long f##n(struct wide *s, long q) { int t = s->s != 77 && !(e); if ((CP(q) | 1) && t) told(n); return t; }
#else
#define T(n, e) long f##n(struct wide *s, long q) { char *p = take((e) ? 16 : 32); return (long)__builtin_dynamic_object_size(p, 0); }
#endif
TESTS(T)
#else
int printf(const char *, ...);
void *malloc(unsigned long);
static long told_;
void told(int n) { told_ += n; }
char *take(unsigned long n) { return malloc(n); }
long handed(long n) { return n ^ 1; }
#define T(n, e) long f##n(struct wide *, long);
TESTS(T)
#undef T
#define T(n, e) { n, f##n },
static const struct { int n; long (*f)(struct wide *, long); } tests[] = { TESTS(T) };
static const struct { unsigned long u; long l; unsigned long v; long m; unsigned long f; unsigned s; long q; } rows[] = {
  { 0, 0, 0, 0, 0, 0, 0 }, { 5, 5, 5, 5, 5, 5, 5 }, { 0xffffffffff, -1, 0x1ffffffff, -1, 0x7fffffffffffffff, 0xfff, -1 }, { 0xfffffffffe, -5, 0x1fffffffe, -6, 1, 1, 0xffffffffff },
  { 0x8000000000, 0x3fffffffff, 0x100000000, 0xffffffffff, 0x4000000000000000, 5, 0x10000000005 }, { 1, -0x3fffffffff, 0xffffffff, -0xffffffffff, 0xffffffffff, 0, 1 }, { 0xffffffff, 0xffffffff, 0xffffffff, 0xffffffff, 0xffffffff, 9, -0x7fffffffffffffff } };
int main(void) {
  for (int i = 0; i < sizeof tests / sizeof *tests; i++) {
    printf("%d:", tests[i].n);
    for (int k = 0; k < sizeof rows / sizeof *rows; k++) {
      struct wide s = { rows[k].u, rows[k].l, rows[k].v, rows[k].m, rows[k].f, rows[k].s };
      told_ = 0; long r = tests[i].f(&s, rows[k].q);
      printf(" %ld%s", r, told_ ? "!" : ""); if ((unsigned long)s.u != rows[k].u || s.l != rows[k].l || (unsigned long)s.v != rows[k].v) printf("/%lx,%lx,%lx", (unsigned long)s.u, (long)s.l, (unsigned long)s.v);
    }
    printf("\n");
  }
  return 0;
}
#endif
