/* asm2-1226 (doc/core/SPEC.md §15.55): a condition of one answer that writes: __builtin_add_overflow, _sub_ and _mul_ of two known numbers have one,
   and what they store stays, whichever arm runs. Arbace's own, EPL-1.0. */
/* c2r-mutant: settle-does */
typedef unsigned long ul; typedef unsigned char u8;
extern int note(int);
extern void out(int);
extern void never(void) __attribute__((__error__("never")));
struct pair { int a : 3; int b; };
int room(int k) { int n; if (__builtin_mul_overflow(6, 7, &n)) return -1; return n + k; }
int cut(int k) { u8 n = 9; if (__builtin_mul_overflow(30, 50, &n)) return n + k; return -n; }
int turned(int k) { int v = 1; if (!__builtin_sub_overflow(3, 9, &v)) k++; return v * 10 + k; }
int before(int k) { u8 v = 1; if (__builtin_add_overflow(300, 9, &v) || k) return -v; return v; }
int behind(int k) { int v = 1; if (k > 1 && __builtin_add_overflow(3, 9, &v)) return -2; if (k || __builtin_add_overflow(4, 9, &v)) out(v); return v; }
int pick(int k) { u8 v = 1; int r = __builtin_sub_overflow(3, 9, &v) ? v + k : k; return r * 1000 + v; }
int hint(int k) { int v = 1, w = 2; if (__builtin_expect(__builtin_add_overflow(3, 9, &v), 0)) return 5; if (__builtin_expect(!!__builtin_add_overflow(5, 9, &w), 0)) return 6; return v * 100 + w * 10 + k; }
int cell(int k) { int v[2] = { 1, 2 }; if (__builtin_add_overflow(3, 9, &v[k & 1])) return 0; return v[0] * 100 + v[1]; }
int member(int k) { struct pair s = { 1, 2 }; if (__builtin_add_overflow(3, 9, &s.b)) return 0; return s.a * 100 + s.b + k; }
int sums(int k) { int v = 1, w = 1, x = 1; if (0 * __builtin_sub_overflow(3, 9, &v)) return 4; if (__builtin_sub_overflow(4, 9, &w) == 1) return 5; if (__builtin_sub_overflow(5, 9, &x) & 0) return 6; return v + 10 * w + 100 * x + k; }
int turns(int k) { int v = 1, w = 1; while (__builtin_sub_overflow(3, 9, &v)) k += 50; for (; __builtin_sub_overflow(3, 8, &w);) k += 50; do k++; while (__builtin_sub_overflow(k, k, &w)); return v * 10 + w + k; }
int cases(int k) { int v = 1; switch (__builtin_sub_overflow(3, 9, &v)) { case 0: return v + k; case 1: return v - k; } return 77; }
int chosen(int k) { int v = 1; if (__builtin_constant_p(k) ? 1 : __builtin_add_overflow(3, 9, &v)) return 4; return v + k; }
int judged(int k) { int v = 1; if (__builtin_add_overflow(3, 9, &v)) never(); return v + k; }
int said(int k) { int v = 1; k += !__builtin_sub_overflow(3, 9, &v) && note(v); return v + k; }
/* a clock hand: so many turns of 60 less a start, each step told when it leaves the hand's type */
static inline __attribute__((__always_inline__)) int hand(int turns, int start) { signed char at = 7; int late = 0; if (__builtin_mul_overflow(turns, 60, &at)) late += 1000; if (__builtin_sub_overflow(at, start, &at)) late += 2000; return late + at; }
int clocks(int k) { return hand(2, 5) + 3 * hand(4, 100) + 5 * hand(-2, 20) + k; }
/* those that only answer: the arm that never runs may go */
int bits(int k) { int n = 1; if (__builtin_popcount(0x30000003) != 4) never(); if (__builtin_popcount(n++ ? 3 : 3) != 2) return -1; if (__builtin_add_overflow_p(3, 4, (u8)0)) return -2; return n * 10 + k; }
